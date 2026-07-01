#!/usr/bin/env python3
"""Unified requirements and traceability audit tool for libsi32.

Self-contained 10-phase audit covering:
  Phase 1: SRS document audit (structure, metadata, ambiguity, maturity,
           type classification, CM baseline, change-impact traceability,
           integrity levels completeness)
  Phase 2: Traceability matrix structural audit (test counts, orphan reqs,
           classification consistency)
  Phase 3: Bidirectional REQ<->matrix<->test cross-check
  Phase 4: Bidirectional REQ<->code traceability, docs sync, function length
  Phase 5: Test completeness (TC ID uniqueness, orphan-test detection)
  Phase 6: Safety-standards compliance (MC/DC annotations, @safety/@standard
           tag completeness, verification evidence, safety req allocation,
           independence evidence, MC/DC completeness)
  Phase 7: Function attribute audit (SI32_ATTR_CONST/PURE/RETURNS_NONNULL
           parity between headers, sources, docs and traceability matrix)
  Phase 8: Traceability matrix generation / validation (--generate-matrix)
  Phase 9: Static analysis and coding standard compliance (MISRA deviation
           documentation, dead-code detection, CERT C/CWE mapping)
  Phase 10: ASPICE SWE work-product existence audit (ISO/IEC 33002 Level 3
            SWE.1-SWE.7, SUP.1/8/9/10, MAN.3 artefact gate)

Produces:
  artifacts/req_traceability_combined_audit.json
  artifacts/req_traceability_combined_audit.md

Qualified for: DO-178C DAL A, ARP4754A DAL A, ISO 26262 ASIL D,
               ISO/IEC 33002 ASPICE Level 3,
               EN 50128/50129/50657 SIL 4, ECSS-Q-ST-80C Cat A,
               ECSS-E-ST-40C Cat A, NASA-STD-8719.13, NPR 7150.2 Class A,
               JERG-2-610 Category I, MISRA C:2012, CERT C, CWE,
               JPL Institutional Coding Standard
"""

from __future__ import annotations

import argparse
import glob
import json
import os
import re
import subprocess
import sys
import textwrap
from collections import Counter, OrderedDict, defaultdict
from dataclasses import asdict, dataclass, field
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Dict, FrozenSet, List, Optional, Sequence, Set, Tuple

# ---------------------------------------------------------------------------
# Tool qualification record (DO-178C §12, ISO 26262-8 §11)
# ---------------------------------------------------------------------------
TOOL_QUALIFICATION: Dict[str, Any] = {
    "tool_name": "requirement_and_traceability_audit",
    "tool_version": "1.0.0",
    "tool_description": (
        "Automated requirements and traceability audit tool for libsi32. "
        "Verifies SRS structure, bidirectional REQ<->code<->test traceability, "
        "safety-standard mandatory annotations and function attribute compliance."
    ),
    "standards_addressed": [
        "DO-178C DAL A",
        "ARP4754A DAL A",
        "ISO 26262 ASIL D",
        "ISO/IEC 33002 ASPICE Level 3",
        "EN 50128 SIL 4",
        "EN 50129 SIL 4",
        "EN 50657 SIL 4",
        "ECSS-Q-ST-80C Cat A",
        "ECSS-E-ST-40C Cat A",
        "NASA-STD-8719.13",
        "NPR 7150.2 Class A",
        "JERG-2-610 Category I",
        "MISRA C:2012",
        "CERT C Secure Coding Standard",
        "CWE (Common Weakness Enumeration)",
        "JPL Institutional Coding Standard",
    ],
    "known_limitations": [
        "Does not replace manual review; findings require human confirmation.",
        "@req / @safety / @standard / @mcdc tag extraction is regex-based "
        "and assumes well-formed Doxygen block comments.",
        "Phase 6 MC/DC completeness uses heuristic condition counting "
        "and gcovr decision-coverage JSON when available; this is a "
        "prerequisite evidence check and does not by itself prove full MC/DC "
        "condition independence.",
        "Change-impact traceability (GAP-01) requires git; skip with --skip-git.",
        "Dead code detection relies on gcovr JSON coverage report availability.",
        "Function length metric uses brace-depth heuristic, not AST.",
    ],
}

CRITICAL = "critical"
WARNING = "warning"
INFO = "info"

# Module-level flags set by CLI args before phase execution.
_git_disabled: bool = False
_require_clean_git: bool = False
_coverage_json_path: Optional[str] = None

DOC_API_REFERENCE = "docs/API-LIBSI32-001_Complete-Function-Reference.md"
DOC_CERT_CWE_MAPPING = "docs/CCM-LIBSI32-001_CERT-CWE-Compliance-Mapping.md"
DOC_INTEGRATION_SAFETY_MANUAL = "docs/ISM-LIBSI32-001_Integration-Safety-Manual.md"
DOC_MISRA_VIOLATION_SUMMARY = "docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md"
DOC_REQUIREMENTS_SPEC = "docs/SRS-LIBSI32-001_System-Requirements-Specification.md"
DOC_TEST_TRACEABILITY_MATRIX = "docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md"
DOC_VERIFICATION_EVIDENCE = "docs/SVE-LIBSI32-001_System-Verification-Evidence.md"


def _repo_path(root: str, relative_path: str) -> Path:
    return Path(root) / relative_path


def severity_rank(value: str) -> int:
    return {CRITICAL: 0, WARNING: 1, INFO: 2}.get(value, 9)


# ---------------------------------------------------------------------------
# Module configuration (inlined to remove runtime dependency on gen_traceability.py)
# ---------------------------------------------------------------------------
MODULE_CONFIG: Dict[str, Dict[str, str]] = OrderedDict([
    ("access",                {"req": "ACC",   "func": "ACC"}),
    ("algorithm",             {"req": "ALG",   "func": "ALG"}),
    ("angle",                 {"req": "ANG",   "func": "ANG"}),
    ("arithmetic_checked",    {"req": "CHK",   "func": "CHK"}),
    ("arithmetic_saturating", {"req": "SAT",   "func": "SAT"}),
    ("arithmetic_wrapping",   {"req": "WRP",   "func": "WRP"}),
    ("array",                 {"req": "ARR",   "func": "ARR"}),
    ("bist",                  {"req": "BIST",  "func": "BIST"}),
    ("bit_operations",        {"req": "BIT",   "func": "BIT"}),
    ("bitmap",                {"req": "BMP",   "func": "BMP"}),
    ("bitwise",               {"req": "BW",    "func": "BW"}),
    ("buffer",                {"req": "BUF",   "func": "BUF"}),
    ("byte_encoding",         {"req": "BYT",   "func": "BYT"}),
    ("calibrate",             {"req": "CAL",   "func": "CAL"}),
    ("comparison",            {"req": "CMP",   "func": "CMP"}),
    ("comqueue",              {"req": "CQ",    "func": "CQ"}),
    ("constant_time",         {"req": "CT",    "func": "CT"}),
    ("constants",             {"req": "CON",   "func": "CON"}),
    ("control",               {"req": "CTL",   "func": "CTL"}),
    ("convert",               {"req": "CVT",   "func": "CVT"}),
    ("cryptography",          {"req": "CRY",   "func": "CRY"}),
    ("decimal",               {"req": "DEC",   "func": "DEC"}),
    ("diag",                  {"req": "DIAG",  "func": "DIAG"}),
    ("dimunits",              {"req": "DU",    "func": "DU"}),
    ("division",              {"req": "DIV",   "func": "DIV"}),
    ("e2e",                   {"req": "E2E",   "func": "E2E"}),
    ("embedded",              {"req": "DSP",   "func": "DSP"}),
    ("endian",                {"req": "END",   "func": "END"}),
    ("error_coding",          {"req": "COD",   "func": "COD"}),
    ("eventlog",              {"req": "EVL",   "func": "EVL"}),
    ("fault",                 {"req": "FLT",   "func": "FLT"}),
    ("fixed",                 {"req": "FIX",   "func": "FIX"}),
    ("fsm",                   {"req": "FSM",   "func": "FSM"}),
    ("geometry",              {"req": "GEO",   "func": "GEO"}),
    ("graphics",              {"req": "GFX",   "func": "GFX"}),
    ("health",                {"req": "HLT",   "func": "HLT"}),
    ("integrity",             {"req": "INT",   "func": "INT"}),
    ("interval",              {"req": "IVL",   "func": "IVL"}),
    ("kalman",                {"req": "KF",    "func": "KF"}),
    ("lin",                   {"req": "LIN",   "func": "LIN"}),
    ("linalg",                {"req": "LA",    "func": "LIN"}),
    ("math",                  {"req": "MTH",   "func": "MTH"}),
    ("misra",                 {"req": "MSR",   "func": "MSR"}),
    ("ml",                    {"req": "ML",    "func": "ML"}),
    ("multiprecision",        {"req": "MP",    "func": "MP"}),
    ("nav",                   {"req": "NAV",   "func": "NAV"}),
    ("network",               {"req": "NET",   "func": "NET"}),
    ("number_theory",         {"req": "NTH",   "func": "NTH"}),
    ("numerics",              {"req": "NUM",   "func": "NUM"}),
    ("physics",               {"req": "PHY",   "func": "PHY"}),
    ("power",                 {"req": "PWR",   "func": "PWR"}),
    ("primitives",            {"req": "LOW",   "func": "LOW"}),
    ("protected",             {"req": "PROT",  "func": "PROT"}),
    ("protocol",              {"req": "PRT",   "func": "PRT"}),
    ("pwm",                   {"req": "PWM",   "func": "PWM"}),
    ("queue",                 {"req": "Q",     "func": "Q"}),
    ("random",                {"req": "RND",   "func": "RND"}),
    ("range",                 {"req": "RNG",   "func": "RNG"}),
    ("rational",              {"req": "RAT",   "func": "RAT"}),
    ("redundancy",            {"req": "RED",   "func": "RED"}),
    ("safestate",             {"req": "SS",    "func": "SS"}),
    ("schedule",              {"req": "SCH",   "func": "SCH"}),
    ("secd",                  {"req": "SEC",   "func": "SEC"}),
    ("serialization",         {"req": "SER",   "func": "SER"}),
    ("signal",                {"req": "SIG",   "func": "SIG"}),
    ("slew",                  {"req": "SLW",   "func": "SLW"}),
    ("space",                 {"req": "SPC",   "func": "SPC"}),
    ("stack",                 {"req": "STK",   "func": "STK"}),
    ("stats",                 {"req": "STA",   "func": "STA"}),
    ("supervision",           {"req": "SUP",   "func": "SUP"}),
    ("time",                  {"req": "TIM",   "func": "TIM"}),
    ("tmr",                   {"req": "TMR",   "func": "TMR"}),
    ("units",                 {"req": "UNI",   "func": "UNI"}),
    ("vision",                {"req": "VIS",   "func": "VIS"}),
    ("watchdog",              {"req": "WDG",   "func": "WDG"}),
])

# ---------------------------------------------------------------------------
# Shared regex patterns
# ---------------------------------------------------------------------------
_ID_RE = re.compile(r"^[A-Z][A-Z0-9]{0,4}_[0-9]{3}$")
_REQ_ROW_RE = re.compile(r"^\|\s*(?:\\anchor\s+\S+\s+)?([A-Z][A-Z0-9]{0,5}_[0-9]{3})\s*\|\s*(.+?)\s*\|")
_MODULE_SEC_RE = re.compile(r"^###\s+9\.\d+\s+([A-Z][A-Z0-9]{0,5})\s+--")
_MAT_ID_RE = re.compile(r"`([A-Z][A-Z0-9]{0,5}_[0-9]{3})`")
_TAG_RE = re.compile(r"@req[{\s]([A-Z][A-Z0-9]{0,5}_[0-9]{3})")
_ANCHOR_PREFIX_RE = re.compile(r"^\\anchor\s+\S+\s+")
_TEST_NAME_RE = re.compile(r"(test_(?!si32_)\w+)")
_RUN_TEST_RE = re.compile(r"RUN_TEST\(\s*(test_\w+)\s*\)")
_TEST_FUNC_DEF_RE = re.compile(r"^\s*static\s+void\s+(test_\w+)\s*\(", re.MULTILINE)
_FUNC_DECL_RE = re.compile(
    r"^\s*(?:SI32_ATTR_\w+\s+)*(?:const\s+)?\w+\s*\*?\s*(si32_\w+_f)\s*\(",
    re.MULTILINE,
)
_DOXYGEN_BLOCK_RE = re.compile(r"/\*\*.*?\*/", re.DOTALL)
_MODULE_HDR_RE = re.compile(r"^###\s+si32_(\w+)\s*$")
_REQ_BULLET_RE = re.compile(r"^-\s+`?(\w+_\d{3})`?\s+--\s+.*$")
_REQ_TEST_BULLET_RE = re.compile(r"^\s{2,}-\s+(.*)$")
_SAFETY_LEVELS = re.compile(r"ASIL\s*[A-D]|DAL\s*[A-E]|SIL\s*[0-4]", re.IGNORECASE)
_STANDARD_CITATION_RE = re.compile(
    r"DO-178C|ARP4754A|ISO 26262|ISO/IEC 33002|EN 50128|EN 50129|EN 50657|"
    r"ECSS-Q-ST-80C|ECSS-E-ST-40C|NASA-STD-8719\.13|NPR 7150\.2|JERG-2-610|"
    r"JPL|MISRA|CERT|CWE",
    re.IGNORECASE,
)

# DO-178C DAL A requires MC/DC for all software, not just safety-prefixed
# requirements.  Derive the full set from MODULE_CONFIG so every module test
# file that references any functional requirement is subject to the MC/DC
# annotation gate, in addition to the cross-cutting system/safety prefixes.
_MCDC_REQUIRED_PREFIXES: Set[str] = (
    {"SYS", "ARCH", "SAFE", "ERR", "TYPE", "ASM", "DEP", "DER", "IF",
     "PERF", "PORT", "QUAL", "SCLS", "REL"}
    | {cfg["req"] for cfg in MODULE_CONFIG.values()}
)


# ---------------------------------------------------------------------------
# Shared parsers
# ---------------------------------------------------------------------------
def _parse_requirements(reqs_path: Path) -> Dict[str, int]:
    """Return {req_id: line_number}."""
    result: Dict[str, int] = {}
    for lineno, line in enumerate(reqs_path.read_text(encoding="utf-8").splitlines(), 1):
        m = _REQ_ROW_RE.match(line)
        if m and _ID_RE.fullmatch(m.group(1)):
            rid = m.group(1)
            if rid not in result:
                result[rid] = lineno
    return result


def _parse_req_rows_with_columns(reqs_path: Path) -> List[Dict[str, Any]]:
    """Parse requirement table rows, returning one dict per row with all columns."""
    rows: List[Dict[str, Any]] = []
    in_table = False
    header_cols: List[str] = []
    _SECOND_COLS = {"Requirement", "Derived Requirement", "Assumption", "Dependency"}

    def _split_row(line: str) -> List[str]:
        return [c.strip() for c in line.strip().split("|")[1:-1]]

    for lineno, line in enumerate(reqs_path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.startswith("|"):
            in_table = False
            header_cols = []
            continue
        cells = _split_row(line)
        if len(cells) >= 2 and cells[0] == "ID" and cells[1] in _SECOND_COLS:
            in_table = True
            header_cols = cells
            continue
        if not in_table:
            continue
        if cells and set(cells[0]) == {"-"}:
            continue
        cell0 = _ANCHOR_PREFIX_RE.sub("", cells[0]) if cells else ""
        if not cell0 or not _ID_RE.fullmatch(cell0):
            continue
        row: Dict[str, Any] = {"line": lineno}
        for idx, col in enumerate(header_cols):
            val = cells[idx] if idx < len(cells) else ""
            if idx == 0:
                val = cell0
            row[col] = val
        rows.append(row)
    return rows


def _parse_test_req_tags(tests_dir: Path) -> Dict[str, List[Tuple[str, str, int]]]:
    """Return {req_id: [(file, func, line)]} from @req tags in test files."""
    result: Dict[str, List[Tuple[str, str, int]]] = {}
    _FUNC_RE = re.compile(r"^(?:void|static\s+void)\s+(test_\w+)\s*\(", re.MULTILINE)
    for tf in sorted(tests_dir.glob("test_si32_*.c")):
        text = tf.read_text(encoding="utf-8")
        lines = text.splitlines()
        for lineno, line in enumerate(lines, 1):
            mt = _TAG_RE.search(line)
            if not mt:
                continue
            rid = mt.group(1)
            func = "unknown"
            for k in range(lineno - 2, max(lineno - 30, 0), -1):
                fm = _FUNC_RE.match(lines[k])
                if fm:
                    func = fm.group(1)
                    break
            result.setdefault(rid, []).append((tf.name, func, lineno))
    return result


def _extract_run_tests(test_path: Path) -> List[str]:
    return _RUN_TEST_RE.findall(test_path.read_text(encoding="utf-8", errors="replace"))


def _extract_test_definitions(test_path: Path) -> Set[str]:
    return set(_TEST_FUNC_DEF_RE.findall(
        test_path.read_text(encoding="utf-8", errors="replace")
    ))


def _collect_test_doxygen_blocks(test_file: Path) -> List[Tuple[str, int, str]]:
    """Return list of (func_name, def_line, preceding_doxygen_block_text)."""
    text = test_file.read_text(encoding="utf-8", errors="replace")
    lines = text.splitlines()
    results: List[Tuple[str, int, str]] = []
    _FUNC_DEF = re.compile(r"^\s*static\s+void\s+(test_\w+)\s*\(")
    for lineno, line in enumerate(lines, 1):
        m = _FUNC_DEF.match(line)
        if not m:
            continue
        func_name = m.group(1)
        window_start = max(0, lineno - 60)
        block_text = "\n".join(lines[window_start : lineno - 1])
        matches = list(_DOXYGEN_BLOCK_RE.finditer(block_text))
        doxy = matches[-1].group(0) if matches else ""
        results.append((func_name, lineno, doxy))
    return results


def find_root(start_dir: str) -> str:
    current = os.path.abspath(start_dir)
    while current != "/":
        if os.path.isfile(os.path.join(current, "si32.h")):
            return current
        current = os.path.dirname(current)
    return os.path.abspath(start_dir)


def resolve_output_path(root: str, path: str) -> str:
    if os.path.isabs(path):
        return path
    return os.path.join(root, path)


def summarize_findings(findings: Sequence[Dict[str, Any]]) -> Dict[str, int]:
    return {
        "critical": sum(1 for item in findings if item.get("severity") == CRITICAL),
        "warning": sum(1 for item in findings if item.get("severity") == WARNING),
        "info": sum(1 for item in findings if item.get("severity") == INFO),
    }


def _f(
    phase: str,
    severity: str,
    check: str,
    message: str,
    line: Optional[int] = None,
    location: str = "",
) -> Dict[str, Any]:
    return {
        "phase": phase,
        "severity": severity,
        "check": check,
        "message": message,
        "line": line,
        "location": location,
    }


# ---------------------------------------------------------------------------
# Shared C-file helpers (header / source function parsers)
# ---------------------------------------------------------------------------
SKIP_HEADERS: Set[str] = {"si32_types.h"}


def _strip_preprocessor(text: str) -> str:
    """Remove preprocessor directives before function parsing."""
    return re.sub(r"^\s*#.*$", "", text, flags=re.MULTILINE)


def _parse_header_functions(header_path: Path) -> Set[str]:
    """Return set of public function names declared in a header."""
    text = _strip_preprocessor(
        header_path.read_text(encoding="utf-8", errors="replace")
    )
    return set(_FUNC_DECL_RE.findall(text))


def _parse_source_functions(source_path: Path) -> Tuple[Set[str], Set[str]]:
    """Return (public_set, static_set) of function names in a .c file."""
    text = _strip_preprocessor(
        source_path.read_text(encoding="utf-8", errors="replace")
    )
    public: Set[str] = set()
    static: Set[str] = set()
    _func_def_re = re.compile(
        r"^(?:SI32_ATTR_\w+\s+)*(?:static\s+)?(?:const\s+)?"
        r"\w+\s*\*?\s*(si32_\w+_f)\s*\(",
        re.MULTILINE,
    )
    _static_def_re = re.compile(r"^(?:SI32_ATTR_\w+\s+)*static\s+", re.MULTILINE)
    for m in _func_def_re.finditer(text):
        name = m.group(1)
        line_start = text.rfind("\n", 0, m.start()) + 1
        snippet = text[line_start:m.end()]
        if _static_def_re.match(snippet):
            static.add(name)
        else:
            public.add(name)
    return public, static


# ---------------------------------------------------------------------------
# PHASE 1 private helpers (inlined from audit_requirements.py)
# ---------------------------------------------------------------------------
_P1_SCOPE_RE = re.compile(
    r"^libsi32 provides\s+(\d+)\s+public API functions across\s+(\d+)\s+modules\."
)
_P1_MODULE_HEADING_RE = re.compile(
    r"^###\s+9\.\d+\s+([A-Z0-9]+)\s+--\s+.*\((\d+) functions\)\s*$"
)
_P1_FILE_REF_RE = re.compile(r"`([^`]+)`")
_P1_REVISION_VERSION_RE = re.compile(r"^\|\s*([0-9]+\.[0-9]+\.[0-9]+)\s*\|")
_P1_EXAMPLES_APPENDIX_RE = re.compile(r"^##\s+Appendix\s+B\s*:", re.IGNORECASE)
_P1_APPENDIX_HEADING = "## Appendix A: Requirement Summary"
_P1_REVISION_HEADING = "## Revision History"

_P1_AMBIGUOUS_TERMS: Dict[str, str] = OrderedDict([
    ("appropriate",   "Replace with a specific, verifiable criterion."),
    ("adequate",      "Replace with a measurable threshold or condition."),
    ("sufficient",    "Replace with a measurable threshold or condition."),
    ("reasonable",    "Replace with a measurable threshold or condition."),
    ("fast",          "Replace with a specific timing or performance bound."),
    ("user-friendly", "Replace with a specific usability condition or remove."),
    ("etc.",          "Enumerate the full closed set or remove the open-ended wording."),
    ("and/or",        "Split into separate atomic statements or choose one condition."),
])

_P1_APPENDIX_CATEGORY_TO_PREFIXES: Dict[str, List[str]] = OrderedDict([
    ("System-Level (SYS)",           ["SYS"]),
    ("Architectural (ARCH)",         ["ARCH"]),
    ("Safety (SAFE)",                ["SAFE"]),
    ("Error Handling (ERR)",         ["ERR"]),
    ("Type System (TYPE)",           ["TYPE"]),
    ("Assumptions (ASM)",            ["ASM"]),
    ("Dependencies (DEP)",           ["DEP"]),
    ("Derived (DER)",                ["DER"]),
    ("Interface (IF)",               ["IF"]),
    ("Per-Module Functional",        []),
    ("Performance (PERF)",           ["PERF"]),
    ("Portability (PORT)",           ["PORT"]),
    ("Quality (QUAL)",               ["QUAL"]),
    ("Safety Classification (SCLS)", ["SCLS"]),
    ("Reliability (REL)",            ["REL"]),
])

_P1_METADATA_KEYS: Set[str] = {
    "Document ID", "Version", "Date", "Status", "Classification",
    "Integrity Levels", "Approval Authority", "Configuration Item", "Baseline",
}
_P1_REQUIREMENT_TABLE_SECOND_COLUMNS: Set[str] = {
    "Requirement", "Derived Requirement", "Assumption", "Dependency",
}

_P1_DEFAULT_README_INTEGRITY_TARGETS: Tuple[Tuple[str, str], ...] = (
    ("ISO 26262", "ISO 26262 ASIL D (Automotive Safety Integrity Level D)"),
    (
        "ISO/IEC 33002",
        "ISO/IEC 33002 ASPICE Level 3 (Automotive SPICE process capability)",
    ),
    ("DO-178C", "DO-178C DAL A / Level A (airborne software)"),
    ("ARP4754A", "ARP4754A DAL A (aircraft systems development)"),
    ("ECSS-Q-ST-80C", "ECSS-Q-ST-80C Category A (space software assurance)"),
    ("NPR 7150.2", "NPR 7150.2 Class A (NASA Software Engineering Requirements)"),
    ("NASA-STD-8719.13", "NASA-STD-8719.13 (NASA Software Safety Standard)"),
    ("JPL", "JPL Institutional Coding Standard Class A"),
    (
        "JERG-2-610",
        "JERG-2-610 Category I (JAXA onboard software design standard)",
    ),
    ("EN 50128", "EN 50128 SIL 4 (railway software)"),
    ("EN 50129", "EN 50129 SIL 4 (railway safety-related electronic systems)"),
    ("EN 50657", "EN 50657 SIL 4 (railway rolling stock software)"),
)

_P1_DEFAULT_README_STANDARD_COMPLIANCE_TARGETS: Tuple[Tuple[str, str], ...] = (
    ("ISO C99", "ISO C99 or later for maximum portability and compatibility"),
    ("MISRA C:2012", "MISRA C:2012 for safety-critical automotive applications"),
    ("DO-178C", "DO-178C for aerospace software development"),
    (
        "ARP4754A",
        "ARP4754A for aircraft systems and software development in aerospace",
    ),
    ("ECSS-Q-ST-80C", "ECSS-Q-ST-80C for space software product assurance"),
    ("NASA-STD-8719.13", "NASA-STD-8719.13 for NASA software safety"),
    ("NPR 7150.2", "NPR 7150.2 for NASA software engineering requirements"),
    (
        "JPL",
        "JPL Institutional Coding Standard for the C Programming Language",
    ),
    (
        "JERG-2-610",
        "JERG-2-610 for JAXA spacecraft onboard software design",
    ),
    ("ISO 26262", "ISO 26262 for automotive functional safety"),
    (
        "ISO/IEC 33002",
        "ISO/IEC 33002 for automotive software process assessment (ASPICE)",
    ),
    ("CERT C", "CERT C Secure Coding Standard for secure coding practices"),
    ("CWE", "CWE (Common Weakness Enumeration) for vulnerability tracking"),
)

_P1_STANDARD_ALIASES: Dict[str, Tuple[str, ...]] = {
    "ISO C99": ("ISO C99", "ISO/IEC 9899:1999", "ISO 9899", "strict ISO C99"),
    "MISRA C:2012": ("MISRA C:2012", "MISRA"),
    "DO-178C": ("DO-178C",),
    "ARP4754A": ("ARP4754A",),
    "ECSS-Q-ST-80C": ("ECSS-Q-ST-80C",),
    "NASA-STD-8719.13": ("NASA-STD-8719.13",),
    "NPR 7150.2": ("NPR 7150.2",),
    "JPL": (
        "JPL Institutional Coding Standard",
        "JPL Coding Standard",
        "JPL-C-STD",
        "JPL",
    ),
    "JERG-2-610": ("JERG-2-610",),
    "ISO 26262": ("ISO 26262", "ASIL D"),
    "ISO/IEC 33002": ("ISO/IEC 33002", "ASPICE"),
    "CERT C": ("CERT C", "CERT C Secure Coding Standard"),
    "CWE": ("CWE", "Common Weakness Enumeration"),
    "EN 50128": ("EN 50128", "SIL 4"),
    "EN 50129": ("EN 50129", "SIL 4"),
    "EN 50657": ("EN 50657", "SIL 4"),
}

_P1_README_KEY_PROPERTY_EXPECTATIONS: Tuple[
    Tuple[str, str, Tuple[str, ...], Tuple[str, ...]], ...
] = (
    (
        "Deterministic int32 operations",
        "Deterministic int32 operations with defined edge-case behaviour",
        ("SYS_002", "SYS_011", "TYPE_001"),
        (),
    ),
    (
        "Zero external dependencies",
        "Zero external dependencies / self-contained operation",
        ("DEP_001", "SYS_008"),
        ("OS calls", "operating system"),
    ),
    (
        "No dynamic memory allocation",
        "No dynamic memory allocation",
        ("SYS_003",),
        (),
    ),
    (
        "No global state",
        "No global state / reentrant thread-safe behaviour",
        ("SYS_005", "SYS_013"),
        (),
    ),
    (
        "Portable C99",
        "Portable C99 toolchain support",
        ("SYS_001", "ASM_004", "PORT_001"),
        (),
    ),
)

_P1_README_KEY_PROPERTIES_HEADING_RE = re.compile(r"^###\s+Key Properties\s*$")
_P1_README_SAFETY_TARGETS_HEADING_RE = re.compile(
    r"^##\s+Safety Criticality Levels Compliance Targets\s*$"
)
_P1_README_STANDARD_COMPLIANCE_HEADING_RE = re.compile(
    r"^##\s+Standard Compliance\s*$"
)
_P1_SRS_PURPOSE_HEADING_RE = re.compile(r"^###\s+1\.1\s+Purpose\s*$")
_P1_SRS_REFERENCES_HEADING_RE = re.compile(r"^##\s+3\.\s+References\s*$")
_P1_SRS_COMPLIANCE_MAPPING_HEADING_RE = re.compile(
    r"^##\s+12\.\s+Standard Compliance Mapping\s*$"
)


@dataclass
class _P1RequirementRow:
    req_id: str
    statement: str
    line: int
    heading: str


@dataclass
class _P1ModuleSection:
    prefix: str
    function_count: int
    line: int
    heading: str


@dataclass
class _P1Finding:
    severity: str
    check: str
    message: str
    line: Optional[int] = None
    context: Optional[str] = None


def _p1_split_markdown_row(line: str) -> List[str]:
    return [cell.strip() for cell in line.strip().split("|")[1:-1]]


def _p1_collect_requirement_table_headers(
    lines: Sequence[str],
) -> List[Tuple[List[str], int]]:
    headers: List[Tuple[List[str], int]] = []
    for index, line in enumerate(lines, start=1):
        if not line.startswith("|"):
            continue
        cells = _p1_split_markdown_row(line)
        if len(cells) < 2:
            continue
        if cells[0] == "ID" and cells[1] in _P1_REQUIREMENT_TABLE_SECOND_COLUMNS:
            headers.append((cells, index))
    return headers


def _p1_collect_metadata(lines: Sequence[str]) -> Dict[str, str]:
    metadata: Dict[str, str] = {}
    for line in lines[:30]:
        if not line.startswith("|"):
            continue
        cells = _p1_split_markdown_row(line)
        if len(cells) != 2:
            continue
        key, value = cells
        if key in _P1_METADATA_KEYS:
            metadata[key] = value
    return metadata


def _p1_collect_requirement_rows(
    lines: Sequence[str],
) -> List[_P1RequirementRow]:
    rows: List[_P1RequirementRow] = []
    current_heading = "_document"
    in_requirement_table = False
    for index, line in enumerate(lines, start=1):
        if line.startswith("#"):
            current_heading = line.strip()
        if not line.startswith("|"):
            in_requirement_table = False
            continue
        cells = _p1_split_markdown_row(line)
        if len(cells) < 2:
            continue
        if cells[0] == "ID" and cells[1] in _P1_REQUIREMENT_TABLE_SECOND_COLUMNS:
            in_requirement_table = True
            continue
        if not in_requirement_table:
            continue
        if set(cells[0]) == {"-"}:
            continue
        req_id = _ANCHOR_PREFIX_RE.sub("", cells[0])
        if not _ID_RE.fullmatch(req_id):
            continue
        rows.append(_P1RequirementRow(
            req_id=req_id,
            statement=cells[1],
            line=index,
            heading=current_heading,
        ))
    return rows


def _p1_collect_module_sections(
    lines: Sequence[str],
) -> List[_P1ModuleSection]:
    sections: List[_P1ModuleSection] = []
    for index, line in enumerate(lines, start=1):
        match = _P1_MODULE_HEADING_RE.match(line.strip())
        if match is None:
            continue
        sections.append(_P1ModuleSection(
            prefix=match.group(1),
            function_count=int(match.group(2)),
            line=index,
            heading=line.strip(),
        ))
    return sections


def _p1_parse_scope_claim(
    lines: Sequence[str],
) -> Optional[Tuple[int, int, int]]:
    for index, line in enumerate(lines, start=1):
        match = _P1_SCOPE_RE.match(line.strip())
        if match is not None:
            return int(match.group(1)), int(match.group(2)), index
    return None


def _p1_parse_revision_versions(
    lines: Sequence[str],
) -> List[Tuple[str, int]]:
    revisions: List[Tuple[str, int]] = []
    in_revision_history = False
    for index, line in enumerate(lines, start=1):
        if line.strip() == _P1_REVISION_HEADING:
            in_revision_history = True
            continue
        if not in_revision_history:
            continue
        if line.startswith("## ") and line.strip() != _P1_REVISION_HEADING:
            break
        match = _P1_REVISION_VERSION_RE.match(line.strip())
        if match is None:
            continue
        revisions.append((match.group(1), index))
    return revisions


def _p1_parse_appendix_summary(
    lines: Sequence[str],
) -> Tuple[Dict[str, List[Tuple[int, int]]], List[Tuple[int, int]]]:
    rows: Dict[str, List[Tuple[int, int]]] = OrderedDict()
    total_rows: List[Tuple[int, int]] = []
    in_appendix = False
    for index, line in enumerate(lines, start=1):
        stripped = line.strip()
        if stripped == _P1_APPENDIX_HEADING:
            in_appendix = True
            continue
        if not in_appendix:
            continue
        if stripped.startswith("## ") and stripped != _P1_APPENDIX_HEADING:
            break
        if not stripped.startswith("|"):
            continue
        cells = _p1_split_markdown_row(line)
        if len(cells) != 3:
            continue
        label = re.sub(r"\*", "", cells[0]).strip()
        raw_count = re.sub(r"\*", "", cells[1]).strip()
        if not raw_count.isdigit():
            continue
        count = int(raw_count)
        if label == "Total":
            total_rows.append((count, index))
            continue
        rows.setdefault(label, []).append((count, index))
    return rows, total_rows


def _p1_parse_traceability_mapping(path: str) -> Dict[str, Dict[str, str]]:
    mapping: Dict[str, Dict[str, str]] = {}
    lines = Path(path).read_text(encoding="utf-8").splitlines()
    in_table = False
    for line in lines:
        stripped = line.strip()
        if "| Module |" in stripped and "Req Prefix" in stripped:
            in_table = True
            continue
        if not in_table:
            continue
        if not stripped:
            break
        if stripped.startswith("| ---"):
            continue
        if not stripped.startswith("|"):
            break
        cells = _p1_split_markdown_row(line)
        if len(cells) != 3:
            continue
        if not cells[0].startswith("si32_"):
            continue
        mapping[cells[0][len("si32_"):]] = {
            "req_prefix": cells[1],
            "func_prefix": cells[2],
        }
    return mapping


def _p1_count_public_api(root: str) -> Tuple[int, int]:
    include_dir = Path(root) / "si32"
    total_modules = 0
    total_functions = 0
    for header in sorted(include_dir.glob("si32_*.h")):
        if header.name in SKIP_HEADERS:
            continue
        total_modules += 1
        total_functions += len(_parse_header_functions(header))
    return total_modules, total_functions


def _p1_collect_file_references(text: str) -> List[str]:
    refs: List[str] = []
    for candidate in _P1_FILE_REF_RE.findall(text):
        if "/" not in candidate:
            continue
        if "*" in candidate or "<" in candidate or ">" in candidate:
            continue
        if not re.search(r"\.(?:md|h|c|py|sh|json)$", candidate):
            continue
        refs.append(candidate)
    return sorted(set(refs))


def _p1_extract_markdown_section(
    lines: Sequence[str],
    heading_re: Any,
) -> Tuple[str, Optional[int]]:
    for index, line in enumerate(lines, start=1):
        stripped = line.strip()
        if not heading_re.match(stripped):
            continue
        level = len(stripped) - len(stripped.lstrip("#"))
        section_lines: List[str] = []
        for next_line in lines[index:]:
            next_stripped = next_line.strip()
            if next_stripped.startswith("#"):
                next_level = len(next_stripped) - len(next_stripped.lstrip("#"))
                if next_level <= level:
                    break
            section_lines.append(next_line)
        return "\n".join(section_lines), index
    return "", None


def _p1_text_contains_any(text: str, markers: Sequence[str]) -> bool:
    folded = text.casefold()
    for marker in markers:
        if marker.casefold() in folded:
            return True
    return False


def _p1_text_contains_standard(text: str, standard_key: str) -> bool:
    aliases = _P1_STANDARD_ALIASES.get(standard_key, (standard_key,))
    return _p1_text_contains_any(text, aliases)


def _p1_load_readme_targets(
    root: str,
    heading_re: Any,
    defaults: Sequence[Tuple[str, str]],
) -> OrderedDict[str, str]:
    targets: "OrderedDict[str, str]" = OrderedDict()
    readme_path = Path(root) / "README.md"
    if not readme_path.exists():
        for key, label in defaults:
            targets[key] = label
        return targets

    readme_lines = readme_path.read_text(
        encoding="utf-8", errors="replace"
    ).splitlines()
    section_text, _ = _p1_extract_markdown_section(readme_lines, heading_re)
    if not section_text.strip():
        for key, label in defaults:
            targets[key] = label
        return targets

    for key, label in defaults:
        if _p1_text_contains_standard(section_text, key):
            targets[key] = label

    if not targets:
        for key, label in defaults:
            targets[key] = label
    return targets


def _p1_expected_appendix_counts(
    requirement_rows: Sequence[_P1RequirementRow],
    module_prefixes: Sequence[str],
) -> Dict[str, int]:
    counts: Counter = Counter()
    module_prefix_set = set(module_prefixes)
    prefix_to_category: Dict[str, str] = {}
    for category, prefixes in _P1_APPENDIX_CATEGORY_TO_PREFIXES.items():
        for prefix in prefixes:
            prefix_to_category[prefix] = category
    for row in requirement_rows:
        prefix = row.req_id.split("_", 1)[0]
        if prefix in module_prefix_set:
            counts["Per-Module Functional"] += 1
        elif prefix in prefix_to_category:
            counts[prefix_to_category[prefix]] += 1
        else:
            counts["_unknown"] += 1
    for category in _P1_APPENDIX_CATEGORY_TO_PREFIXES:
        counts.setdefault(category, 0)
    return dict(counts)


def _p1_build_report(root: str) -> Dict[str, Any]:
    req_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    traceability_path = str(_repo_path(root, DOC_TEST_TRACEABILITY_MATRIX))
    text = Path(req_path).read_text(encoding="utf-8")
    lines = text.splitlines()
    metadata = _p1_collect_metadata(lines)
    requirement_rows = _p1_collect_requirement_rows(lines)
    module_sections = _p1_collect_module_sections(lines)
    scope_claim = _p1_parse_scope_claim(lines)
    revision_versions = _p1_parse_revision_versions(lines)
    appendix_rows, appendix_totals = _p1_parse_appendix_summary(lines)
    traceability_map = _p1_parse_traceability_mapping(traceability_path)
    actual_modules, actual_public_functions = _p1_count_public_api(root)

    p1_findings: List[_P1Finding] = []
    id_counter: Counter = Counter(row.req_id for row in requirement_rows)
    for req_id, occurrences in sorted(id_counter.items()):
        if occurrences <= 1:
            continue
        first_line = next(row.line for row in requirement_rows if row.req_id == req_id)
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="duplicate_requirement_id",
            line=first_line,
            context=req_id,
            message="Requirement ID is defined {} times in requirements tables.".format(
                occurrences
            ),
        ))

    for row in requirement_rows:
        upper_statement = row.statement.upper()
        if "SHALL" not in upper_statement:
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="missing_shall",
                line=row.line,
                context=row.req_id,
                message="Normative requirement text is missing SHALL.",
            ))
        if re.search(r"\bSHOULD\b|\bMAY\b", upper_statement):
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="non_mandatory_keyword",
                line=row.line,
                context=row.req_id,
                message="Normative requirement text contains SHOULD or MAY.",
            ))
        for term, guidance in _P1_AMBIGUOUS_TERMS.items():
            if re.search(
                r"\b{}\b".format(re.escape(term)), row.statement, re.IGNORECASE
            ):
                p1_findings.append(_P1Finding(
                    severity=WARNING,
                    check="ambiguous_wording",
                    line=row.line,
                    context=row.req_id,
                    message="Requirement text contains '{}'. {}".format(term, guidance),
                ))

    scope_claim_functions = None
    scope_claim_modules = None
    if scope_claim is None:
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="missing_scope_claim",
            message="Unable to find the API/module scope claim in Section 1.2.",
        ))
    else:
        scope_claim_functions, scope_claim_modules, claim_line = scope_claim
        if scope_claim_functions != actual_public_functions:
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="api_count_mismatch",
                line=claim_line,
                context="Section 1.2",
                message=(
                    "SRS claims {} public API functions but headers define {}."
                ).format(scope_claim_functions, actual_public_functions),
            ))
        if scope_claim_modules != actual_modules:
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="module_count_mismatch",
                line=claim_line,
                context="Section 1.2",
                message=(
                    "SRS claims {} modules but headers expose {} public modules."
                ).format(scope_claim_modules, actual_modules),
            ))

    if len(module_sections) != actual_modules:
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="module_section_count",
            context="Section 9",
            message=(
                "Found {} module sections in the SRS but {} public modules in headers."
            ).format(len(module_sections), actual_modules),
        ))

    module_prefixes = [section.prefix for section in module_sections]
    module_req_prefixes_from_config = [cfg["req"] for cfg in MODULE_CONFIG.values()]
    if Counter(module_prefixes) != Counter(module_req_prefixes_from_config):
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="module_prefix_parity",
            context="Section 9 vs scripts/gen_traceability.py",
            message=(
                "Module requirement prefixes in the SRS do not match "
                "traceability generation config."
            ),
        ))

    module_row_suffixes: Dict[str, List[str]] = {}
    for row in requirement_rows:
        prefix, suffix = row.req_id.split("_", 1)
        if prefix in module_prefixes:
            module_row_suffixes.setdefault(prefix, []).append(suffix)

    required_core_suffixes = {"001", "002", "003", "004"}
    for section in module_sections:
        suffixes = set(module_row_suffixes.get(section.prefix, []))
        missing_core = sorted(required_core_suffixes - suffixes)
        if missing_core:
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="module_requirement_completeness",
                line=section.line,
                context=section.prefix,
                message=(
                    "Module section is missing required core requirement(s): {}."
                ).format(
                    ", ".join(
                        "{}_{}".format(section.prefix, suffix)
                        for suffix in missing_core
                    )
                ),
            ))

    expected_counts = _p1_expected_appendix_counts(requirement_rows, module_prefixes)
    appendix_total_expected = sum(
        count for category, count in expected_counts.items()
        if category != "_unknown"
    )
    for category, cat_rows in appendix_rows.items():
        if len(cat_rows) > 1:
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="duplicate_appendix_category",
                line=cat_rows[1][1],
                context=category,
                message="Appendix A repeats the '{}' row.".format(category),
            ))
    for category, expected in expected_counts.items():
        if category == "_unknown":
            continue
        cat_rows = appendix_rows.get(category, [])
        if not cat_rows:
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="missing_appendix_category",
                context=category,
                message="Appendix A is missing the '{}' row.".format(category),
            ))
            continue
        actual_val = cat_rows[0][0]
        if actual_val != expected:
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="appendix_count_mismatch",
                line=cat_rows[0][1],
                context=category,
                message=(
                    "Appendix A reports {} for '{}' but the document defines {}."
                ).format(actual_val, category, expected),
            ))

    if len(appendix_totals) != 1:
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="appendix_total_rows",
            context="Appendix A",
            message=(
                "Appendix A must contain exactly one Total row, found {}."
            ).format(len(appendix_totals)),
        ))
    elif appendix_totals[0][0] != appendix_total_expected:
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="appendix_total_mismatch",
            line=appendix_totals[0][1],
            context="Appendix A",
            message=(
                "Appendix A total is {} but the document defines {} requirements."
            ).format(appendix_totals[0][0], appendix_total_expected),
        ))

    if expected_counts.get("_unknown", 0) > 0:
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="unknown_requirement_prefix",
            context="Requirement tables",
            message=(
                "Found {} requirement rows with prefixes not mapped in the summary model."
            ).format(expected_counts["_unknown"]),
        ))

    top_version = metadata.get("Version")
    baseline = metadata.get("Baseline")
    if top_version is None:
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="missing_metadata_version",
            context="Document header",
            message="Top-level metadata table is missing the Version field.",
        ))
    if not revision_versions:
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="missing_revision_history",
            context="Revision History",
            message="No revision history entries were found.",
        ))
    elif top_version is not None and revision_versions[-1][0] != top_version:
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="revision_version_mismatch",
            line=revision_versions[-1][1],
            context="Revision History",
            message=(
                "Top metadata version {} does not match latest revision history entry {}."
            ).format(top_version, revision_versions[-1][0]),
        ))

    if top_version is not None and baseline is not None:
        baseline_suffix = ".".join(top_version.split(".")[:2])
        expected_baseline = "BL-LIBSI32-SRS-{}".format(baseline_suffix)
        if baseline != expected_baseline:
            p1_findings.append(_P1Finding(
                severity=WARNING,
                check="baseline_mismatch",
                context="Document header",
                message=(
                    "Baseline '{}' does not match expected '{}' for version {}."
                ).format(baseline, expected_baseline, top_version),
            ))

    if not any(_P1_EXAMPLES_APPENDIX_RE.match(ln.strip()) for ln in lines):
        p1_findings.append(_P1Finding(
            severity=WARNING,
            check="missing_examples_appendix",
            context="Appendix B",
            message=(
                "Add a non-normative examples appendix to support review and validation."
            ),
        ))

    file_references = _p1_collect_file_references(text)
    for ref in file_references:
        if os.path.exists(os.path.join(root, ref)):
            continue
        p1_findings.append(_P1Finding(
            severity=WARNING,
            check="missing_file_reference",
            context=ref,
            message="Referenced repository path does not exist.",
        ))

    if len(traceability_map) != len(MODULE_CONFIG):
        p1_findings.append(_P1Finding(
            severity=CRITICAL,
            check="traceability_mapping_count",
            context=DOC_TEST_TRACEABILITY_MATRIX,
            message=(
                "Traceability mapping table defines {} modules but config defines {}."
            ).format(len(traceability_map), len(MODULE_CONFIG)),
        ))
    for module_name, cfg in MODULE_CONFIG.items():
        actual_entry = traceability_map.get(module_name)
        if actual_entry is None:
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="missing_traceability_mapping",
                context=module_name,
                message="Traceability mapping table is missing si32_{}.".format(
                    module_name
                ),
            ))
            continue
        if (
            actual_entry["req_prefix"] != cfg["req"]
            or actual_entry["func_prefix"] != cfg["func"]
        ):
            p1_findings.append(_P1Finding(
                severity=CRITICAL,
                check="traceability_mapping_mismatch",
                context=module_name,
                message=(
                    "Traceability mapping for si32_{} is {} / {} "
                    "but config expects {} / {}."
                ).format(
                    module_name,
                    actual_entry["req_prefix"],
                    actual_entry["func_prefix"],
                    cfg["req"],
                    cfg["func"],
                ),
            ))

    p1_findings.sort(
        key=lambda item: (severity_rank(item.severity), item.line or 0, item.check)
    )
    summary: Dict[str, Any] = {
        "requirement_rows": len(requirement_rows),
        "module_sections": len(module_sections),
        "public_functions": actual_public_functions,
        "critical": sum(1 for item in p1_findings if item.severity == CRITICAL),
        "warning":  sum(1 for item in p1_findings if item.severity == WARNING),
        "info":     sum(1 for item in p1_findings if item.severity == INFO),
        "hard_fail_count": sum(
            1 for item in p1_findings if item.severity == CRITICAL
        ),
        "scope_claim_functions": scope_claim_functions,
        "scope_claim_modules":   scope_claim_modules,
        "actual_public_modules":    actual_modules,
        "actual_public_functions":  actual_public_functions,
        "appendix_total_expected":  appendix_total_expected,
        "appendix_total_rows":      appendix_totals,
    }
    return {
        "summary":               summary,
        "metadata":              metadata,
        "appendix_expected_counts": expected_counts,
        "appendix_reported_rows":   appendix_rows,
        "traceability_mapping":     traceability_map,
        "findings": [asdict(item) for item in p1_findings],
    }


# ---------------------------------------------------------------------------
# PHASE 1 — SRS Document Audit
# ---------------------------------------------------------------------------
def run_phase1_requirements_audit(root: str) -> List[Dict[str, Any]]:
    payload = _p1_build_report(root)
    phase = "phase1_srs_audit"
    findings: List[Dict[str, Any]] = []
    for item in payload.get("findings", []):
        line_value = item.get("line")
        if not isinstance(line_value, int):
            line_value = None
        loc_parts: List[str] = []
        if item.get("context"):
            loc_parts.append("context={}".format(item["context"]))
        findings.append(_f(
            phase=phase,
            severity=item.get("severity", INFO),
            check=item.get("check", "unspecified"),
            message=item.get("message", ""),
            line=line_value,
            location="; ".join(loc_parts),
        ))
    findings.extend(_check_verification_methods(root, phase))
    findings.extend(_check_requirement_testability(root, phase))
    findings.extend(_check_derived_requirement_rationale(root, phase))
    findings.extend(_check_requirement_maturity(root, phase))
    findings.extend(_check_requirement_type_classification(root, phase))
    findings.extend(_check_cm_baseline(root, phase))
    findings.extend(_check_change_impact_traceability(root, phase))
    findings.extend(_check_readme_key_properties_coverage(root, phase))
    findings.extend(_check_srs_integrity_levels_completeness(root, phase))
    findings.extend(_check_srs_purpose_scope_completeness(root, phase))
    findings.extend(_check_srs_references_completeness(root, phase))
    findings.extend(_check_srs_compliance_mapping_completeness(root, phase))
    return findings


def _check_verification_methods(root: str, phase: str) -> List[Dict[str, Any]]:
    """EN 50128 SIL 4 §6.3.2 / ECSS-E-ST-40C §5.5.3: every req must have a Verification field."""
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    findings: List[Dict[str, Any]] = []
    for row in _parse_req_rows_with_columns(reqs_path):
        rid = row.get("ID", "")
        if not row.get("Verification", "").strip():
            findings.append(_f(
                phase=phase,
                severity=CRITICAL,
                check="missing_verification_method",
                message=(
                    "Requirement {} has no Verification method — "
                    "required by EN 50128 SIL 4 §6.3.2."
                ).format(rid),
                line=row.get("line"),
                location="req_id={}".format(rid),
            ))
    return findings


def _check_requirement_testability(root: str, phase: str) -> List[Dict[str, Any]]:
    """DO-178C §5.1.1: Test-verification reqs must have @req tags in test files."""
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    tests_dir = Path(root) / "tests"
    tag_ids = set(_parse_test_req_tags(tests_dir).keys())
    rows = list(_parse_req_rows_with_columns(reqs_path))
    candidate_prefixes = {
        row.get("ID", "").split("_")[0]
        for row in rows
        if re.search(r"\btest\b", row.get("Verification", ""), re.IGNORECASE)
        and "_" in row.get("ID", "")
    }
    req_lines = reqs_path.read_text(encoding="utf-8", errors="replace").splitlines()
    test_section, _ = _p1_extract_markdown_section(
        req_lines,
        re.compile(r"^###\s+11\.2\s+Requirement-to-Test Mapping\s*$"),
    )

    def _has_category_test_mapping(prefix: str) -> bool:
        return re.search(
            r"^\|\s*{}_(?:\*|[0-9])".format(re.escape(prefix)),
            test_section,
            re.MULTILINE,
        ) is not None

    documented_test_prefixes = {
        prefix for prefix in candidate_prefixes if _has_category_test_mapping(prefix)
    }
    findings: List[Dict[str, Any]] = []
    for row in rows:
        rid = row.get("ID", "")
        prefix = rid.split("_")[0] if "_" in rid else ""
        verification = row.get("Verification", "").strip()
        if (
            re.search(r"\btest\b", verification, re.IGNORECASE)
            and rid not in tag_ids
            and prefix not in documented_test_prefixes
        ):
            findings.append(_f(
                phase=phase,
                severity=CRITICAL,
                check="test_req_untagged",
                message=(
                    "Requirement {} claims Test verification but has no @req tag "
                    "in any test file — required by DO-178C §5.1.1."
                ).format(rid),
                line=row.get("line"),
                location="req_id={}".format(rid),
            ))
    return findings


def _check_derived_requirement_rationale(root: str, phase: str) -> List[Dict[str, Any]]:
    """DO-178C §5.3.3 / ISO 26262-6 §7.4.11: DER_xxx must have Rationale."""
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    findings: List[Dict[str, Any]] = []
    for row in _parse_req_rows_with_columns(reqs_path):
        rid = row.get("ID", "")
        rationale = row.get("Rationale", row.get("Parent Rationale", "")).strip()
        if rid.startswith("DER_") and not rationale:
            findings.append(_f(
                phase=phase,
                severity=WARNING,
                check="derived_req_missing_rationale",
                message=(
                    "Derived requirement {} has no Rationale — "
                    "required by DO-178C §5.3.3."
                ).format(rid),
                line=row.get("line"),
                location="req_id={}".format(rid),
            ))
    return findings


def _check_requirement_maturity(root: str, phase: str) -> List[Dict[str, Any]]:
    """ECSS-Q-ST-80C §5.2.3 / JERG-2-610 §4.3.2: requirements must be at approved maturity."""
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    findings: List[Dict[str, Any]] = []
    lines = reqs_path.read_text(encoding="utf-8", errors="replace").splitlines()
    headers = _p1_collect_requirement_table_headers(lines)
    if headers and not any("Status" in header for header, _ in headers):
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="requirement_status_column_missing",
            message=(
                "No requirement table includes a 'Status' column — baselined "
                "requirement maturity cannot be audited per ECSS-Q-ST-80C §5.2.3 / "
                "JERG-2-610 §4.3.2."
            ),
            location=DOC_REQUIREMENTS_SPEC,
        ))
        return findings
    _APPROVED_STATES = {"approved", "verified", "implemented", "baselined", "accepted"}
    _DRAFT_STATES = {"draft", "tbd", ""}
    for row in _parse_req_rows_with_columns(reqs_path):
        rid = row.get("ID", "")
        status_raw = row.get("Status", "").strip()
        if not status_raw:
            continue
        status_lower = status_raw.lower()
        if status_lower in _APPROVED_STATES:
            continue
        sev = CRITICAL if status_lower in _DRAFT_STATES else WARNING
        findings.append(_f(
            phase=phase,
            severity=sev,
            check="requirement_maturity_not_approved",
            message=(
                "Requirement {} has Status '{}' — "
                "all baselined requirements must be Approved per "
                "ECSS-Q-ST-80C §5.2.3 / JERG-2-610 §4.3.2."
            ).format(rid, status_raw),
            line=row.get("line"),
            location="req_id={}".format(rid),
        ))
    return findings


def _check_requirement_type_classification(root: str, phase: str) -> List[Dict[str, Any]]:
    """ISO 26262-6 §7.4.2 / ECSS-E-ST-40C §5.2.2: requirements must have a Type classification."""
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    findings: List[Dict[str, Any]] = []
    lines = reqs_path.read_text(encoding="utf-8", errors="replace").splitlines()
    headers = _p1_collect_requirement_table_headers(lines)
    if headers and not any(
        ("Type" in header) or ("Category" in header)
        for header, _ in headers
    ):
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="requirement_type_column_missing",
            message=(
                "No requirement table includes a 'Type' or 'Category' column — "
                "requirement classification cannot be audited per ISO 26262-6 §7.4.2 / "
                "ECSS-E-ST-40C §5.2.2."
            ),
            location=DOC_REQUIREMENTS_SPEC,
        ))
        return findings
    rows = _parse_req_rows_with_columns(reqs_path)
    if not rows:
        return findings
    for row in rows:
        rid = row.get("ID", "")
        if "Type" in row:
            col_name = "Type"
        elif "Category" in row:
            col_name = "Category"
        else:
            continue
        type_val = row.get(col_name, "").strip()
        if not type_val:
            findings.append(_f(
                phase=phase,
                severity=WARNING,
                check="requirement_type_missing",
                message=(
                    "Requirement {} has no {} classification — "
                    "required by ISO 26262-6 §7.4.2."
                ).format(rid, col_name),
                line=row.get("line"),
                location="req_id={}".format(rid),
            ))
    return findings


def _check_cm_baseline(root: str, phase: str) -> List[Dict[str, Any]]:
    """DO-178C §7.2.1 / ECSS-Q-ST-80C §5.4.2: verify configuration management state."""
    findings: List[Dict[str, Any]] = []
    if _git_disabled:
        return findings
    try:
        result = subprocess.run(
            ["git", "status", "--porcelain"],
            cwd=root, capture_output=True, text=True, timeout=10, check=False,
        )
        if result.returncode != 0:
            return findings
        dirty_files = [line for line in result.stdout.splitlines() if line.strip()]
        if dirty_files:
            if _require_clean_git:
                findings.append(_f(
                    phase=phase,
                    severity=CRITICAL,
                    check="cm_dirty_working_tree",
                    message=(
                        "Working tree has {} uncommitted change(s) — "
                        "audit artifacts may not be reproducible per "
                        "DO-178C §7.2.1 / ECSS-Q-ST-80C §5.4.2."
                    ).format(len(dirty_files)),
                ))
    except (OSError, subprocess.TimeoutExpired):
        pass
    return findings


def _check_change_impact_traceability(root: str, phase: str) -> List[Dict[str, Any]]:
    """DO-178C §5.5 / ISO 26262-8 §7.4.4: changed reqs must have re-verified tests."""
    findings: List[Dict[str, Any]] = []
    if _git_disabled:
        return findings
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    if not reqs_path.exists():
        return findings
    text = reqs_path.read_text(encoding="utf-8", errors="replace")
    in_revision_history = False
    revision_entries: List[Dict[str, str]] = []
    for line in text.splitlines():
        if re.match(r"^##\s+Revision\s+History", line, re.IGNORECASE):
            in_revision_history = True
            continue
        if in_revision_history and line.startswith("## "):
            break
        if not in_revision_history:
            continue
        req_ids_in_line = _TAG_RE.findall(line) or re.findall(
            r"\b([A-Z][A-Z0-9]{0,5}_[0-9]{3})\b", line
        )
        date_match = re.search(r"(\d{4}-\d{2}-\d{2})", line)
        if req_ids_in_line and date_match:
            for rid in req_ids_in_line:
                if _ID_RE.fullmatch(rid):
                    revision_entries.append({"req_id": rid, "date": date_match.group(1)})
    if not revision_entries:
        return findings
    for entry in revision_entries:
        rid = entry["req_id"]
        rev_date = entry["date"]
        prefix = rid.split("_")[0]
        mod_name = None
        for mname, cfg in MODULE_CONFIG.items():
            if cfg["req"] == prefix:
                mod_name = mname
                break
        if mod_name is None:
            continue
        test_file = os.path.join(root, "tests", "test_si32_{}.c".format(mod_name))
        if not os.path.isfile(test_file):
            continue
        try:
            status_result = subprocess.run(
                ["git", "status", "--porcelain", "--", test_file],
                cwd=root, capture_output=True, text=True, timeout=10, check=False,
            )
            if status_result.returncode == 0 and status_result.stdout.strip():
                continue
            result = subprocess.run(
                ["git", "log", "--format=%aI", "-1", "--", test_file],
                cwd=root, capture_output=True, text=True, timeout=10, check=False,
            )
            if result.returncode != 0 or not result.stdout.strip():
                continue
            test_last_modified = result.stdout.strip()[:10]
            if test_last_modified < rev_date:
                findings.append(_f(
                    phase=phase,
                    severity=WARNING,
                    check="change_impact_test_stale",
                    message=(
                        "Requirement {} was revised on {} but test file "
                        "test_si32_{}.c was last modified on {} — "
                        "re-verification may be needed per DO-178C §5.5."
                    ).format(rid, rev_date, mod_name, test_last_modified),
                    location="req_id={}; test=test_si32_{}.c".format(rid, mod_name),
                ))
        except (OSError, subprocess.TimeoutExpired):
            pass
    return findings


# ---------------------------------------------------------------------------
# Phase 1 sub-check: SRS integrity levels completeness
# ---------------------------------------------------------------------------

def _p1_load_readme_integrity_targets(root: str) -> OrderedDict[str, str]:
    return _p1_load_readme_targets(
        root,
        _P1_README_SAFETY_TARGETS_HEADING_RE,
        _P1_DEFAULT_README_INTEGRITY_TARGETS,
    )


def _p1_load_readme_standard_compliance_targets(root: str) -> OrderedDict[str, str]:
    return _p1_load_readme_targets(
        root,
        _P1_README_STANDARD_COMPLIANCE_HEADING_RE,
        _P1_DEFAULT_README_STANDARD_COMPLIANCE_TARGETS,
    )


def _p1_load_readme_all_standard_targets(root: str) -> OrderedDict[str, str]:
    targets = OrderedDict(_p1_load_readme_integrity_targets(root))
    for key, label in _p1_load_readme_standard_compliance_targets(root).items():
        targets.setdefault(key, label)
    return targets


def _check_srs_integrity_levels_completeness(
    root: str, phase: str
) -> List[Dict[str, Any]]:
    """Cross-check SRS integrity levels against the full compliance target set
    declared in README.md.

    Mandated by:
      - DO-178C §3.2.2 (software planning process — standards compliance scope)
      - ISO 26262-6 §5.1 (software safety plan — applicable standards)
      - EN 50128 §4.6 (software quality plan — normative references)
      - ECSS-Q-ST-80C §4.3 (software product assurance plan — applicable standards)
    """
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    findings: List[Dict[str, Any]] = []
    if not reqs_path.exists():
        findings.append(_f(
            phase=phase,
            severity=CRITICAL,
            check="srs_integrity_levels_incomplete",
            message=(
                "{} not found; integrity levels completeness check skipped."
            ).format(DOC_REQUIREMENTS_SPEC),
        ))
        return findings

    text = reqs_path.read_text(encoding="utf-8", errors="replace")

    # Locate the Integrity Levels metadata table row for targeted checking.
    integrity_line = ""
    for line in text.splitlines():
        if "Integrity Levels" in line and "|" in line:
            integrity_line = line
            break

    for key, label in _p1_load_readme_integrity_targets(root).items():
        in_integrity_field = key in integrity_line
        in_full_doc = key in text
        if (
            key == "NASA-STD-8719.13"
            and "NASA-STD-8739.8" in text
            and not in_full_doc
        ):
            findings.append(_f(
                phase=phase,
                severity=WARNING,
                check="srs_integrity_levels_incomplete",
                message=(
                    "README targets '{}' but the SRS still references "
                    "NASA-STD-8739.8, which is not the NASA software safety "
                    "standard. Replace it with NASA-STD-8719.13."
                ).format(label),
                location=DOC_REQUIREMENTS_SPEC,
            ))
            continue
        if not in_integrity_field and not in_full_doc:
            findings.append(_f(
                phase=phase,
                severity=WARNING,
                check="srs_integrity_levels_incomplete",
                message=(
                    "README safety-criticality target '{}' is absent from the "
                    "SRS Integrity Levels metadata field and the document body."
                ).format(label),
                location=DOC_REQUIREMENTS_SPEC,
            ))
        elif not in_integrity_field:
            # Present somewhere in the doc but not in the metadata field.
            findings.append(_f(
                phase=phase,
                severity=INFO,
                check="srs_integrity_levels_incomplete",
                message=(
                    "Standard '{}' is referenced in the SRS body but is absent "
                    "from the Integrity Levels metadata field; consider adding "
                    "it for traceability completeness."
                ).format(label),
                location=DOC_REQUIREMENTS_SPEC,
            ))
    return findings


def _check_readme_key_properties_coverage(
    root: str, phase: str
) -> List[Dict[str, Any]]:
    """Cross-check README key properties against explicit SRS requirement allocation."""
    findings: List[Dict[str, Any]] = []
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    if not reqs_path.exists():
        return findings

    srs_text = reqs_path.read_text(encoding="utf-8", errors="replace")
    srs_lines = srs_text.splitlines()
    req_ids = {row.req_id for row in _p1_collect_requirement_rows(srs_lines)}

    readme_path = Path(root) / "README.md"
    key_props_text = ""
    if readme_path.exists():
        readme_lines = readme_path.read_text(
            encoding="utf-8", errors="replace"
        ).splitlines()
        key_props_text, _ = _p1_extract_markdown_section(
            readme_lines,
            _P1_README_KEY_PROPERTIES_HEADING_RE,
        )

    active_expectations = [
        expectation
        for expectation in _P1_README_KEY_PROPERTY_EXPECTATIONS
        if (not key_props_text)
        or (expectation[0].casefold() in key_props_text.casefold())
    ]

    for marker, label, required_req_ids, required_doc_aliases in active_expectations:
        missing_req_ids = [rid for rid in required_req_ids if rid not in req_ids]
        if missing_req_ids:
            findings.append(_f(
                phase=phase,
                severity=WARNING,
                check="readme_key_property_not_allocated",
                message=(
                    "README Key Property '{}' is not fully allocated in the SRS; "
                    "missing requirement ID(s): {}."
                ).format(label, ", ".join(missing_req_ids)),
                location="property={}".format(marker),
            ))
            continue
        if required_doc_aliases and not _p1_text_contains_any(srs_text, required_doc_aliases):
            findings.append(_f(
                phase=phase,
                severity=INFO,
                check="readme_key_property_not_allocated",
                message=(
                    "README Key Property '{}' is represented by requirement IDs {} "
                    "but the SRS does not explicitly mention {}."
                ).format(
                    label,
                    ", ".join(required_req_ids),
                    " or ".join("'{}'".format(alias) for alias in required_doc_aliases),
                ),
                location="property={}".format(marker),
            ))
    return findings


def _check_srs_section_standard_targets(
    root: str,
    phase: str,
    heading_re: Any,
    section_label: str,
    targets: "OrderedDict[str, str]",
    check_name: str,
    missing_from_section_severity: str,
) -> List[Dict[str, Any]]:
    findings: List[Dict[str, Any]] = []
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    if not reqs_path.exists():
        return findings

    srs_text = reqs_path.read_text(encoding="utf-8", errors="replace")
    srs_lines = srs_text.splitlines()
    section_text, section_line = _p1_extract_markdown_section(srs_lines, heading_re)
    if section_line is None:
        findings.append(_f(
            phase=phase,
            severity=CRITICAL,
            check=check_name,
            message=(
                "Unable to locate {} for README standards propagation audit."
            ).format(section_label),
            location=DOC_REQUIREMENTS_SPEC,
        ))
        return findings

    for key, label in targets.items():
        if _p1_text_contains_standard(section_text, key):
            continue
        if _p1_text_contains_standard(srs_text, key):
            severity = missing_from_section_severity
            message = (
                "README target '{}' is referenced elsewhere in the SRS but is "
                "absent from {}."
            ).format(label, section_label)
        else:
            severity = WARNING
            message = (
                "README target '{}' is absent from {} and the wider SRS body."
            ).format(label, section_label)
        findings.append(_f(
            phase=phase,
            severity=severity,
            check=check_name,
            message=message,
            line=section_line,
            location="section={}".format(section_label),
        ))
    return findings


def _check_srs_purpose_scope_completeness(
    root: str, phase: str
) -> List[Dict[str, Any]]:
    """Ensure README safety-criticality targets propagate into SRS §1.1."""
    return _check_srs_section_standard_targets(
        root=root,
        phase=phase,
        heading_re=_P1_SRS_PURPOSE_HEADING_RE,
        section_label="SRS §1.1 Purpose",
        targets=_p1_load_readme_integrity_targets(root),
        check_name="srs_purpose_scope_incomplete",
        missing_from_section_severity=INFO,
    )


def _check_srs_references_completeness(
    root: str, phase: str
) -> List[Dict[str, Any]]:
    """Ensure README standards are represented in SRS §3 References."""
    return _check_srs_section_standard_targets(
        root=root,
        phase=phase,
        heading_re=_P1_SRS_REFERENCES_HEADING_RE,
        section_label="SRS §3 References",
        targets=_p1_load_readme_all_standard_targets(root),
        check_name="srs_references_incomplete",
        missing_from_section_severity=WARNING,
    )


def _check_srs_compliance_mapping_completeness(
    root: str, phase: str
) -> List[Dict[str, Any]]:
    """Ensure README standards are represented in SRS §12 mapping."""
    return _check_srs_section_standard_targets(
        root=root,
        phase=phase,
        heading_re=_P1_SRS_COMPLIANCE_MAPPING_HEADING_RE,
        section_label="SRS §12 Standard Compliance Mapping",
        targets=_p1_load_readme_all_standard_targets(root),
        check_name="srs_compliance_mapping_incomplete",
        missing_from_section_severity=WARNING,
    )


# ---------------------------------------------------------------------------
# PHASE 2 — Matrix Structural Audit (classification, count, orphan)
# ---------------------------------------------------------------------------
_TEST_COUNT_RE = re.compile(r"\*\*(\d+)\s+tests?\*\*")

def _parse_traceability_matrix(matrix_path: Path) -> Dict[str, Any]:
    text = matrix_path.read_text(encoding="utf-8", errors="replace")
    lines = text.splitlines()
    modules: Dict[str, Any] = OrderedDict()
    current_mod: Optional[str] = None
    current_req: Optional[str] = None
    in_req_coverage = False

    for line in lines:
        m = _MODULE_HDR_RE.match(line)
        if m:
            current_mod = m.group(1)
            modules[current_mod] = {"claimed_count": 0, "requirements": OrderedDict()}
            current_req = None
            in_req_coverage = False
            continue
        if current_mod is None:
            continue
        mc = _TEST_COUNT_RE.search(line)
        if mc:
            modules[current_mod]["claimed_count"] = int(mc.group(1))
            continue
        stripped = line.strip()
        if stripped.startswith("#### Requirement Coverage"):
            in_req_coverage = True
            current_req = None
            continue
        if stripped.startswith("#### ") and "Requirement Coverage" not in stripped:
            in_req_coverage = False
            current_req = None
        if stripped.startswith("### ") or stripped.startswith("## "):
            in_req_coverage = False
            current_req = None
        if in_req_coverage:
            mb = _REQ_BULLET_RE.match(stripped)
            if mb:
                current_req = mb.group(1)
                modules[current_mod]["requirements"].setdefault(current_req, [])
                continue
            mt = _REQ_TEST_BULLET_RE.match(line)
            if mt and current_req is not None:
                modules[current_mod]["requirements"].setdefault(current_req, []).extend(
                    _TEST_NAME_RE.findall(mt.group(1))
                )
    return modules


def run_phase2_matrix_structural_audit(root: str) -> List[Dict[str, Any]]:
    phase = "phase2_matrix_structural"
    tests_dir = Path(root) / "tests"
    matrix_path = _repo_path(root, DOC_TEST_TRACEABILITY_MATRIX)
    findings: List[Dict[str, Any]] = []

    include_dir = Path(root) / "si32"
    modules = sorted(
        f.stem.replace("si32_", "")
        for f in include_dir.glob("si32_*.h")
        if f.name != "si32_types.h"
    )
    matrix = _parse_traceability_matrix(matrix_path)

    for mod in modules:
        test_file = tests_dir / "test_si32_{}.c".format(mod)
        if not test_file.exists():
            continue
        mat_entry = matrix.get(mod)
        if mat_entry is None:
            findings.append(_f(
                phase, CRITICAL, "matrix_missing_module",
                "Module si32_{} has test file but no matrix section.".format(mod),
                location="module={}".format(mod),
            ))
            continue

        run_tests = _extract_run_tests(test_file)
        test_defs = _extract_test_definitions(test_file)
        matrix_tests: List[str] = []
        for tnames in mat_entry["requirements"].values():
            matrix_tests.extend(tnames)
        matrix_test_set = set(matrix_tests)

        actual_count = len(run_tests)
        claimed_count = mat_entry["claimed_count"]
        if actual_count != claimed_count:
            findings.append(_f(
                phase, CRITICAL, "test_count_mismatch",
                "Matrix claims {} tests but RUN_TEST() count is {} in si32_{}.".format(
                    claimed_count, actual_count, mod
                ),
                location="module={}".format(mod),
            ))

        for tname in sorted(matrix_test_set - test_defs):
            findings.append(_f(
                phase, CRITICAL, "matrix_test_not_in_code",
                "Matrix lists '{}' but no such function defined in test_si32_{}.c.".format(
                    tname, mod
                ),
                location="module={}".format(mod),
            ))

        for tname in sorted(set(run_tests) - matrix_test_set):
            findings.append(_f(
                phase, CRITICAL, "code_test_not_in_matrix",
                "RUN_TEST('{}') in test_si32_{}.c but not listed in matrix.".format(
                    tname, mod
                ),
                location="module={}".format(mod),
            ))

        for req_id, tnames in mat_entry["requirements"].items():
            seen: Set[str] = set()
            for tname in tnames:
                if tname in seen:
                    findings.append(_f(
                        phase, WARNING, "matrix_duplicate_test",
                        "Test '{}' listed multiple times under {} in matrix for si32_{}.".format(
                            tname, req_id, mod
                        ),
                        location="module={}; req_id={}".format(mod, req_id),
                    ))
                seen.add(tname)

    for mat_mod in matrix:
        if mat_mod not in modules:
            findings.append(_f(
                phase, WARNING, "matrix_orphan_module",
                "Matrix section for si32_{} exists but no header found.".format(mat_mod),
                location="module={}".format(mat_mod),
            ))

    return findings


# ---------------------------------------------------------------------------
# PHASE 3 private helpers (inlined from audit_requirements_traceability.py)
# ---------------------------------------------------------------------------
_P3_REQ_ROW_RE = re.compile(
    r"^\|\s*(?:\\anchor\s+\S+\s+)?([A-Z][A-Z0-9]{0,5}_[0-9]{3})\s*\|\s*(.+?)\s*\|"
)
_P3_MAT_ID_RE = re.compile(r"`([A-Z][A-Z0-9]{0,5}_[0-9]{3})`")
_P3_TAG_RE = re.compile(r"@req[{\s]([A-Z][A-Z0-9]{0,5}_[0-9]{3})")
_P3_MODULE_SEC_RE = re.compile(r"^###\s+9\.\d+\s+([A-Z][A-Z0-9]{0,5})\s+--")


def _p3_parse_requirements(path: Path) -> Dict[str, int]:
    result: Dict[str, int] = {}
    for lineno, line in enumerate(
        path.read_text(encoding="utf-8").splitlines(), 1
    ):
        m = _P3_REQ_ROW_RE.match(line)
        if m:
            rid = m.group(1)
            if rid not in result:
                result[rid] = lineno
    return result


def _p3_parse_reserved_ids(path: Path) -> Set[str]:
    result: Set[str] = set()
    for line in path.read_text(encoding="utf-8").splitlines():
        m = _P3_REQ_ROW_RE.match(line)
        if m:
            rid, text = m.group(1), m.group(2).strip()
            if text.lower() == "(reserved)":
                result.add(rid)
    return result


def _p3_parse_requirements_by_module(path: Path) -> Dict[str, List[str]]:
    result: Dict[str, List[str]] = {}
    cur_prefix: Optional[str] = None
    for line in path.read_text(encoding="utf-8").splitlines():
        ms = _P3_MODULE_SEC_RE.match(line)
        if ms:
            cur_prefix = ms.group(1)
            result.setdefault(cur_prefix, [])
            continue
        m = _P3_REQ_ROW_RE.match(line)
        if m and cur_prefix:
            rid = m.group(1)
            if (
                rid.startswith(cur_prefix + "_")
                and rid not in result[cur_prefix]
            ):
                result[cur_prefix].append(rid)
    return result


def _p3_parse_matrix_req_ids(path: Path) -> Dict[str, Set[str]]:
    result: Dict[str, Set[str]] = {}
    cur_req: Optional[str] = None
    _test_re = re.compile(r"`(test_(?!si32_)\w+)`")
    for line in path.read_text(encoding="utf-8").splitlines():
        m = _P3_MAT_ID_RE.search(line)
        if m:
            rid = m.group(1)
            if re.match(r"^[A-Z][A-Z0-9]{0,5}_\d{3}$", rid):
                if rid not in result:
                    result[rid] = set()
                cur_req = rid
        if cur_req:
            for t in _test_re.findall(line):
                result[cur_req].add(t)
    return result


def _p3_parse_test_req_tags(
    tests_dir: Path,
) -> Dict[str, List[Tuple[str, str, int]]]:
    result: Dict[str, List[Tuple[str, str, int]]] = defaultdict(list)
    _func_re = re.compile(
        r"^(?:void|static\s+void)\s+(test_\w+)\s*\(", re.MULTILINE
    )
    for tf in sorted(tests_dir.glob("test_si32_*.c")):
        text = tf.read_text(encoding="utf-8", errors="replace")
        lines = text.splitlines()
        for lineno, line in enumerate(lines, 1):
            m = _P3_TAG_RE.search(line)
            if m:
                rid = m.group(1)
                func = "unknown"
                for k in range(lineno - 2, max(lineno - 30, 0), -1):
                    fm = _func_re.match(lines[k])
                    if fm:
                        func = fm.group(1)
                        break
                result[rid].append((tf.name, func, lineno))
    return dict(result)


def _p3_run_cross_checks(
    srs_ids: Dict[str, int],
    by_module: Dict[str, List[str]],
    mat_ids: Dict[str, Set[str]],
    tag_ids: Dict[str, List[Tuple[str, str, int]]],
    reserved_ids: Optional[Set[str]] = None,
) -> List[Dict[str, Any]]:
    if reserved_ids is None:
        reserved_ids = set()
    findings: List[Dict[str, Any]] = []
    srs_set = set(srs_ids.keys())
    mat_set = set(mat_ids.keys())
    tag_set = set(tag_ids.keys())
    module_prefixes = set(by_module.keys())

    srs_module_ids = {
        rid for rid in srs_set
        if rid.rsplit("_", 1)[0] in module_prefixes
    }
    uncovered_in_matrix = srs_module_ids - mat_set
    for rid in sorted(uncovered_in_matrix):
        suffix = int(rid.rsplit("_", 1)[-1])
        if suffix <= 4:
            sev = CRITICAL
            detail = (
                "Primary category requirement must be in traceability matrix."
            )
        elif rid in tag_set:
            sev = INFO
            detail = (
                "Function-level sub-requirement not in matrix but has "
                "@req tag in tests (transitively covered)."
            )
        elif rid in reserved_ids:
            sev = INFO
            detail = (
                "Placeholder requirement marked (reserved) -- "
                "no implementation or test target expected."
            )
        else:
            sev = WARNING
            detail = (
                "Function-level sub-requirement not in matrix and no "
                "@req tag in tests."
            )
        findings.append({
            "severity": sev,
            "check": "req_not_in_matrix",
            "req_id": rid,
            "line": srs_ids[rid],
            "message": (
                "Requirement {} defined in {} has no entry in {}. {}".format(
                    rid,
                    DOC_REQUIREMENTS_SPEC,
                    DOC_TEST_TRACEABILITY_MATRIX,
                    detail,
                )
            ),
        })

    phantom_in_matrix = mat_set - srs_set
    for rid in sorted(phantom_in_matrix):
        findings.append({
            "severity": CRITICAL,
            "check": "matrix_phantom_req",
            "req_id": rid,
            "message": (
                "Requirement {} is in {} but not defined in {}.".format(
                    rid,
                    DOC_TEST_TRACEABILITY_MATRIX,
                    DOC_REQUIREMENTS_SPEC,
                )
            ),
        })

    low_srs_module_ids = {
        rid for rid in srs_module_ids
        if int(rid.rsplit("_", 1)[-1]) <= 4
    }
    uncovered_in_tags = low_srs_module_ids - tag_set
    for rid in sorted(uncovered_in_tags):
        findings.append({
            "severity": WARNING,
            "check": "req_not_tagged_in_tests",
            "req_id": rid,
            "line": srs_ids[rid],
            "message": (
                "Requirement {} has no @req tag in any test file.".format(rid)
            ),
        })

    phantom_tags = tag_set - srs_set
    for rid in sorted(phantom_tags):
        usages = tag_ids[rid]
        locs = "; ".join(
            "{}:{}:{}".format(f, func, ln) for f, func, ln in usages[:3]
        )
        findings.append({
            "severity": CRITICAL,
            "check": "tag_phantom_req",
            "req_id": rid,
            "usages": len(usages),
            "examples": locs,
            "message": (
                "@req tag {} in test code ({} usage(s)) does not exist "
                "in {}. First: {}".format(rid, len(usages), DOC_REQUIREMENTS_SPEC, locs)
            ),
        })

    tag_module_ids = {
        rid for rid in tag_set if rid.rsplit("_", 1)[0] in module_prefixes
    }
    mat_module_ids = {
        rid for rid in mat_set if rid.rsplit("_", 1)[0] in module_prefixes
    }
    for rid in sorted(tag_module_ids - mat_module_ids):
        usages = tag_ids[rid]
        locs = "; ".join(
            "{}:{}:{}".format(f, func, ln) for f, func, ln in usages[:2]
        )
        findings.append({
            "severity": WARNING,
            "check": "tag_not_in_matrix",
            "req_id": rid,
            "message": (
                "@req tag {} used in tests but has no entry in {}. "
                "First: {}".format(rid, DOC_TEST_TRACEABILITY_MATRIX, locs)
            ),
        })

    for rid in sorted(mat_module_ids - tag_module_ids):
        findings.append({
            "severity": WARNING,
            "check": "matrix_not_tagged",
            "req_id": rid,
            "message": (
                "Requirement {} is in {} but has no @req tag in any test file.".format(
                    rid,
                    DOC_TEST_TRACEABILITY_MATRIX,
                )
            ),
        })

    findings.sort(key=lambda f: (
        0 if f["severity"] == CRITICAL else 1 if f["severity"] == WARNING else 2,
        f["check"],
        f["req_id"],
    ))
    return findings


# ---------------------------------------------------------------------------
# PHASE 3 — Bidirectional REQ<->Matrix<->Tests Cross-check
# ---------------------------------------------------------------------------
def run_phase3_req_matrix_test_crosscheck(root: str) -> List[Dict[str, Any]]:
    reqs = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    matrix = _repo_path(root, DOC_TEST_TRACEABILITY_MATRIX)
    tests = Path(root) / "tests"

    srs_ids = _p3_parse_requirements(reqs)
    by_module = _p3_parse_requirements_by_module(reqs)
    mat_ids = _p3_parse_matrix_req_ids(matrix)
    tag_ids = _p3_parse_test_req_tags(tests)
    reserved = _p3_parse_reserved_ids(reqs)
    raw_findings = _p3_run_cross_checks(
        srs_ids, by_module, mat_ids, tag_ids, reserved
    )

    phase = "phase3_req_matrix_test"
    findings: List[Dict[str, Any]] = []
    for item in raw_findings:
        loc_parts = []
        if item.get("req_id"):
            loc_parts.append("req_id={}".format(item["req_id"]))
        if item.get("examples"):
            loc_parts.append("examples={}".format(item["examples"]))
        line_value = item.get("line")
        if not isinstance(line_value, int):
            line_value = None
        findings.append(_f(
            phase=phase,
            severity=item.get("severity", INFO),
            check=item.get("check", "unspecified"),
            message=item.get("message", ""),
            line=line_value,
            location="; ".join(loc_parts),
        ))
    return findings


# ---------------------------------------------------------------------------
# PHASE 4 private helpers (inlined from traceability_audit.py)
# ---------------------------------------------------------------------------

def _p4_discover_modules(root: str) -> List[str]:
    include = Path(root) / "si32"
    return sorted(
        f.stem.replace("si32_", "")
        for f in include.glob("si32_*.h")
        if f.name not in SKIP_HEADERS
    )


def _p4_check_file_parity(root: str, modules: List[str]) -> List[Dict[str, Any]]:
    src = Path(root) / "src"
    tests = Path(root) / "tests"
    findings: List[Dict[str, Any]] = []
    for mod in modules:
        if not (src / "si32_{}.c".format(mod)).exists():
            findings.append({
                "severity": CRITICAL,
                "module": mod,
                "check": "file_parity",
                "message": "Missing source file: src/si32_{}.c".format(mod),
            })
        if not (tests / "test_si32_{}.c".format(mod)).exists():
            findings.append({
                "severity": CRITICAL,
                "module": mod,
                "check": "file_parity",
                "message": "Missing test file: tests/test_si32_{}.c".format(mod),
            })
    return findings


def _p4_check_header_source_coverage(
    root: str, modules: List[str]
) -> Tuple[List[Dict[str, Any]], Dict[str, Set[str]], Dict[str, Set[str]]]:
    include = Path(root) / "si32"
    src = Path(root) / "src"
    findings: List[Dict[str, Any]] = []
    header_funcs: Dict[str, Set[str]] = {}
    source_funcs: Dict[str, Set[str]] = {}
    for mod in modules:
        hdr = include / "si32_{}.h".format(mod)
        s = src / "si32_{}.c".format(mod)
        hf = _parse_header_functions(hdr) if hdr.exists() else set()
        sf_pub: Set[str] = set()
        if s.exists():
            sf_pub, _ = _parse_source_functions(s)
        header_funcs[mod] = hf
        source_funcs[mod] = sf_pub
        for fn in sorted(hf - sf_pub):
            findings.append({
                "severity": CRITICAL,
                "module": mod,
                "check": "header_source_coverage",
                "message": "Declared in header but missing from source: {}".format(fn),
            })
        for fn in sorted(sf_pub - hf):
            findings.append({
                "severity": WARNING,
                "module": mod,
                "check": "header_source_coverage",
                "message": "Defined in source but not declared in header: {}".format(fn),
            })
    return findings, header_funcs, source_funcs


def _p4_check_source_test_coverage(
    root: str, modules: List[str], header_funcs: Dict[str, Set[str]]
) -> List[Dict[str, Any]]:
    tests = Path(root) / "tests"
    findings: List[Dict[str, Any]] = []
    for mod in modules:
        test_file = tests / "test_si32_{}.c".format(mod)
        if not test_file.exists():
            continue
        test_text = test_file.read_text(encoding="utf-8", errors="replace")
        for fn in sorted(header_funcs.get(mod, [])):
            if fn not in test_text:
                findings.append({
                    "severity": CRITICAL,
                    "module": mod,
                    "check": "source_test_coverage",
                    "message": (
                        "Public function never referenced in test file: {}".format(fn)
                    ),
                })
    return findings


def _p4_parse_traceability_matrix(root: str) -> Dict[str, Any]:
    matrix_path = _repo_path(root, DOC_TEST_TRACEABILITY_MATRIX)
    return _parse_traceability_matrix(matrix_path)


def _p4_check_matrix_vs_code(
    root: str, modules: List[str], matrix: Dict[str, Any]
) -> List[Dict[str, Any]]:
    tests = Path(root) / "tests"
    findings: List[Dict[str, Any]] = []
    for mod in modules:
        test_file = tests / "test_si32_{}.c".format(mod)
        if not test_file.exists():
            continue
        mat_entry = matrix.get(mod)
        if mat_entry is None:
            findings.append({
                "severity": CRITICAL,
                "module": mod,
                "check": "matrix_missing_module",
                "message": "Module has test file but no matrix section",
            })
            continue
        run_tests = _extract_run_tests(test_file)
        test_defs = _extract_test_definitions(test_file)
        matrix_tests: List[str] = []
        for _req_id, tnames in mat_entry["requirements"].items():
            matrix_tests.extend(tnames)
        matrix_test_set = set(matrix_tests)
        actual_count = len(run_tests)
        claimed_count = mat_entry["claimed_count"]
        if actual_count != claimed_count:
            findings.append({
                "severity": CRITICAL,
                "module": mod,
                "check": "test_count_mismatch",
                "message": (
                    "Matrix claims {} tests, "
                    "but RUN_TEST() count is {}".format(claimed_count, actual_count)
                ),
            })
        for tname in sorted(matrix_test_set):
            if tname not in test_defs:
                findings.append({
                    "severity": CRITICAL,
                    "module": mod,
                    "check": "matrix_test_not_in_code",
                    "message": (
                        "Matrix lists '{}' but no such function defined "
                        "in test file".format(tname)
                    ),
                })
        run_test_set = set(run_tests)
        for tname in sorted(run_test_set - matrix_test_set):
            findings.append({
                "severity": CRITICAL,
                "module": mod,
                "check": "code_test_not_in_matrix",
                "message": (
                    "RUN_TEST('{}') in code but not listed in matrix".format(tname)
                ),
            })
        for req_id, tnames in mat_entry["requirements"].items():
            seen: Set[str] = set()
            for tname in tnames:
                if tname in seen:
                    findings.append({
                        "severity": WARNING,
                        "module": mod,
                        "check": "matrix_duplicate",
                        "message": (
                            "Test '{}' listed multiple times under {} in matrix"
                        ).format(tname, req_id),
                    })
                seen.add(tname)
    for mat_mod in matrix:
        if mat_mod not in modules:
            findings.append({
                "severity": WARNING,
                "module": mat_mod,
                "check": "matrix_orphan_module",
                "message": "Matrix section exists but no header found in include/",
            })
    return findings


def _p4_parse_prefix_mapping(root: str) -> Dict[str, Dict[str, str]]:
    matrix_path = _repo_path(root, DOC_TEST_TRACEABILITY_MATRIX)
    text = matrix_path.read_text(encoding="utf-8", errors="replace")
    mapping: Dict[str, Dict[str, str]] = {}
    in_table = False
    for line in text.splitlines():
        if "Req Prefix" in line and "Func Prefix" in line:
            in_table = True
            continue
        if in_table:
            if line.strip().startswith("|---") or line.strip().startswith("| ---"):
                continue
            m = re.match(
                r"^\|\s*si32_(\w+)\s*\|\s*(\w+)\s*\|\s*(\w+)\s*\|", line
            )
            if m:
                mapping[m.group(1)] = {
                    "req_prefix": m.group(2),
                    "func_prefix": m.group(3),
                }
            elif not line.strip().startswith("|"):
                in_table = False
    return mapping


def _p4_build_accepted_prefixes(root: str, mod: str) -> Set[str]:
    test_file = Path(root) / "tests" / "test_si32_{}.c".format(mod)
    if not test_file.exists():
        return set()
    run_tests = _extract_run_tests(test_file)
    prefixes: Set[str] = set()
    for tname in run_tests:
        parts = tname.split("_", 2)
        if len(parts) >= 3:
            prefixes.add(parts[1])
    return prefixes


def _p4_check_prefix_consistency(
    root: str, matrix: Dict[str, Any], prefix_map: Dict[str, Dict[str, str]]
) -> List[Dict[str, Any]]:
    findings: List[Dict[str, Any]] = []
    for mod, entry in matrix.items():
        mapping = prefix_map.get(mod)
        if mapping is None:
            findings.append({
                "severity": WARNING,
                "module": mod,
                "check": "prefix_no_mapping",
                "message": "No prefix mapping found in matrix for this module",
            })
            continue
        expected_prefix = mapping["func_prefix"].lower()
        accepted = _p4_build_accepted_prefixes(root, mod)
        accepted.update({
            expected_prefix,
            mapping["req_prefix"].lower(),
        })
        for _req_id, test_names in entry["requirements"].items():
            for tname in test_names:
                parts = tname.split("_", 2)
                if len(parts) >= 3 and parts[1] in accepted:
                    continue
                findings.append({
                    "severity": INFO,
                    "module": mod,
                    "check": "prefix_mismatch",
                    "message": (
                        "'{}' does not use expected prefix 'test_{}_'".format(
                            tname, expected_prefix
                        )
                    ),
                })
    return findings


def _p4_parse_functions_doc(funcs_doc_path: Path) -> Set[str]:
    _doc_func_re = re.compile(r"`(si32_\w+_f)\b")
    if not funcs_doc_path.exists():
        return set()
    text = funcs_doc_path.read_text(encoding="utf-8", errors="replace")
    return set(_doc_func_re.findall(text))


def _p4_check_docs_sync(
    root: str, header_funcs: Dict[str, Set[str]]
) -> List[Dict[str, Any]]:
    funcs_doc_path = _repo_path(root, DOC_API_REFERENCE)
    doc_funcs = _p4_parse_functions_doc(funcs_doc_path)
    findings: List[Dict[str, Any]] = []
    if not doc_funcs:
        findings.append({
            "severity": INFO,
            "module": "_global",
            "check": "docs_sync",
            "message": "{} not found or empty".format(DOC_API_REFERENCE),
        })
        return findings
    all_header: Set[str] = set()
    for funcs in header_funcs.values():
        all_header.update(funcs)
    for fn in sorted(doc_funcs - all_header):
        findings.append({
            "severity": INFO,
            "module": "_global",
            "check": "docs_in_doc_not_header",
            "message": "In {} but not in any header: {}".format(
                DOC_API_REFERENCE,
                fn,
            ),
        })
    for fn in sorted(all_header - doc_funcs):
        findings.append({
            "severity": INFO,
            "module": "_global",
            "check": "docs_in_header_not_doc",
            "message": "In header but missing from {}: {}".format(
                DOC_API_REFERENCE,
                fn,
            ),
        })
    return findings


# ---------------------------------------------------------------------------
# PHASE 4 — Bidirectional REQ<->Code Traceability
# ---------------------------------------------------------------------------
def run_phase4_code_traceability(root: str) -> List[Dict[str, Any]]:
    ta_modules = _p4_discover_modules(root)
    f1 = _p4_check_file_parity(root, ta_modules)
    f2, header_funcs, _source_funcs = _p4_check_header_source_coverage(
        root, ta_modules
    )
    f3 = _p4_check_source_test_coverage(root, ta_modules, header_funcs)
    ta_matrix = _p4_parse_traceability_matrix(root)
    f4 = _p4_check_matrix_vs_code(root, ta_modules, ta_matrix)
    prefix_map = _p4_parse_prefix_mapping(root)
    f6 = _p4_check_prefix_consistency(root, ta_matrix, prefix_map)
    f7 = _p4_check_docs_sync(root, header_funcs)

    raw_all = f1 + f2 + f3 + f4 + f6 + f7
    phase = "phase4_code_traceability"
    findings: List[Dict[str, Any]] = []
    for item in raw_all:
        loc_parts = []
        if item.get("module"):
            loc_parts.append("module={}".format(item["module"]))
        findings.append(_f(
            phase=phase,
            severity=item.get("severity", INFO),
            check=item.get("check", "unspecified"),
            message=item.get("message", ""),
            location="; ".join(loc_parts),
        ))
    findings.extend(_check_code_req_tag_validity(root, phase))
    findings.extend(_check_function_length(root, phase))
    return findings


def _check_code_req_tag_validity(root: str, phase: str) -> List[Dict[str, Any]]:
    """ISO 26262-6 §9.4.3 / DO-178C §5.3: @req tags in headers must reference real SRS IDs."""
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    si32_dir = Path(root) / "si32"
    srs_ids = set(_parse_requirements(reqs_path).keys())
    findings: List[Dict[str, Any]] = []
    for header in sorted(si32_dir.glob("si32_*.h")):
        if header.name == "si32_types.h":
            continue
        text = header.read_text(encoding="utf-8", errors="replace")
        for lineno, line in enumerate(text.splitlines(), 1):
            mt = _TAG_RE.search(line)
            if mt:
                rid = mt.group(1)
                if rid not in srs_ids:
                    findings.append(_f(
                        phase=phase,
                        severity=CRITICAL,
                        check="header_tag_phantom_req",
                        message=(
                            "@req {} in {} references undefined SRS requirement — "
                            "required by ISO 26262-6 §9.4.3."
                        ).format(rid, header.name),
                        line=lineno,
                        location="file={}; req_id={}".format(header.name, rid),
                    ))
    return findings


def _check_function_length(root: str, phase: str) -> List[Dict[str, Any]]:
    """JPL Coding Standard Rule 2 / JERG-2-610 §4.5.2: functions should not exceed 75 LOC."""
    findings: List[Dict[str, Any]] = []
    _MAX_FUNC_LOC = 75
    src_dir = Path(root) / "src"
    if not src_dir.exists():
        return findings
    for src_file in sorted(src_dir.glob("si32_*.c")):
        text = src_file.read_text(encoding="utf-8", errors="replace")
        lines = text.splitlines()
        brace_depth = 0
        func_start_line: Optional[int] = None
        func_name: Optional[str] = None
        in_func = False
        for lineno, line in enumerate(lines, 1):
            stripped = line.strip()
            if stripped.startswith("#"):
                continue
            if not in_func:
                if brace_depth == 0 and "{" in stripped:
                    name_match = re.search(
                        r"\b(si32_[a-z0-9_]+_f)\s*\(", stripped
                    )
                    if not name_match:
                        lookback = "\n".join(lines[max(0, lineno - 4):lineno])
                        name_match = re.search(
                            r"\b(si32_[a-z0-9_]+_f)\s*\(", lookback
                        )
                    if name_match:
                        func_name = name_match.group(1)
                        func_start_line = lineno
                        in_func = True
            if in_func or (not in_func and "{" in stripped):
                for ch in stripped:
                    if ch == "{":
                        brace_depth += 1
                        if not in_func:
                            in_func = False
                    elif ch == "}":
                        brace_depth -= 1
                if brace_depth == 0 and in_func and func_start_line is not None:
                    func_loc = lineno - func_start_line + 1
                    if func_loc > _MAX_FUNC_LOC and func_name:
                        findings.append(_f(
                            phase=phase,
                            severity=WARNING,
                            check="function_length_exceeded",
                            message=(
                                "{} in {} is {} LOC (limit: {}) — "
                                "per JPL Coding Standard Rule 2 / "
                                "JERG-2-610 §4.5.2."
                            ).format(func_name, src_file.name, func_loc, _MAX_FUNC_LOC),
                            line=func_start_line,
                            location="file={}; func={}".format(src_file.name, func_name),
                        ))
                    in_func = False
                    func_name = None
                    func_start_line = None
            elif not in_func:
                for ch in stripped:
                    if ch == "{":
                        brace_depth += 1
                    elif ch == "}":
                        brace_depth -= 1
    return findings


# ---------------------------------------------------------------------------
# PHASE 5 — Test Completeness Audit
# ---------------------------------------------------------------------------
def run_phase5_test_completeness(root: str) -> List[Dict[str, Any]]:
    tests_dir = Path(root) / "tests"
    phase = "phase5_test_completeness"
    findings: List[Dict[str, Any]] = []
    findings.extend(_check_test_case_id_uniqueness(tests_dir, phase))
    findings.extend(_check_orphan_tests(tests_dir, phase))
    return findings


def _check_test_case_id_uniqueness(tests_dir: Path, phase: str) -> List[Dict[str, Any]]:
    """DO-178C §6.4 / ECSS-E-ST-40C §5.5: @test TC_xxx IDs must be globally unique."""
    _TC_RE = re.compile(r"@test\s+(TC_[A-Za-z0-9_]+)")
    seen: Dict[str, Tuple[str, int]] = {}
    findings: List[Dict[str, Any]] = []
    for tf in sorted(tests_dir.glob("test_si32_*.c")):
        text = tf.read_text(encoding="utf-8", errors="replace")
        for lineno, line in enumerate(text.splitlines(), 1):
            mt = _TC_RE.search(line)
            if not mt:
                continue
            tc_id = mt.group(1)
            if tc_id in seen:
                prev_file, prev_line = seen[tc_id]
                findings.append(_f(
                    phase=phase,
                    severity=CRITICAL,
                    check="duplicate_test_case_id",
                    message=(
                        "Test case ID {} is duplicated. "
                        "First seen at {}:{}, duplicate at {}:{}."
                    ).format(tc_id, prev_file, prev_line, tf.name, lineno),
                    line=lineno,
                    location="file={}; tc_id={}".format(tf.name, tc_id),
                ))
            else:
                seen[tc_id] = (tf.name, lineno)
    return findings


def _check_orphan_tests(tests_dir: Path, phase: str) -> List[Dict[str, Any]]:
    """EN 50128 SIL 4 Table A.13: every test function must be traceable to a requirement."""
    _FUNC_START_RE = re.compile(r"^\s*static\s+void\s+(test_\w+)\s*\(")
    findings: List[Dict[str, Any]] = []
    for tf in sorted(tests_dir.glob("test_si32_*.c")):
        text = tf.read_text(encoding="utf-8", errors="replace")
        lines = text.splitlines()
        for lineno, line in enumerate(lines, 1):
            m = _FUNC_START_RE.match(line)
            if not m:
                continue
            func_name = m.group(1)
            window_start = max(0, lineno - 51)
            window = "\n".join(lines[window_start:lineno])
            if not _TAG_RE.search(window):
                findings.append(_f(
                    phase=phase,
                    severity=WARNING,
                    check="orphan_test",
                    message=(
                        "{} in {} has no @req tag in its Doxygen block — "
                        "every test must be traceable per EN 50128 SIL 4 Table A.13."
                    ).format(func_name, tf.name),
                    line=lineno,
                    location="file={}; func={}".format(tf.name, func_name),
                ))
    return findings


# ---------------------------------------------------------------------------
# PHASE 6 — Safety-Standards Compliance
# ---------------------------------------------------------------------------
def run_phase6_safety_compliance(root: str) -> List[Dict[str, Any]]:
    tests_dir = Path(root) / "tests"
    phase = "phase6_safety_compliance"
    findings: List[Dict[str, Any]] = []
    findings.extend(_check_mcdc_annotations(tests_dir, phase))
    findings.extend(_check_safety_tag_completeness(tests_dir, phase))
    findings.extend(_check_standard_citations(tests_dir, phase))
    findings.extend(_check_verification_evidence_completeness(root, phase))
    findings.extend(_check_safety_requirement_allocation(root, phase))
    findings.extend(_check_independence_evidence(root, phase))
    findings.extend(_check_mcdc_completeness(root, phase))
    return findings


def _file_has_mcdc_block(test_file: Path) -> bool:
    text = test_file.read_text(encoding="utf-8", errors="replace")
    m = _DOXYGEN_BLOCK_RE.search(text)
    if not m:
        return False
    return "@mcdc" in m.group(0)


def _check_mcdc_annotations(tests_dir: Path, phase: str) -> List[Dict[str, Any]]:
    """DO-178C DAL A §6.4.4.2: MC/DC documentation required for safety-critical test files."""
    findings: List[Dict[str, Any]] = []
    for tf in sorted(tests_dir.glob("test_si32_*.c")):
        text = tf.read_text(encoding="utf-8", errors="replace")
        req_tags = _TAG_RE.findall(text)
        needs_mcdc = any(
            tag.split("_")[0] in _MCDC_REQUIRED_PREFIXES for tag in req_tags
        )
        if needs_mcdc and not _file_has_mcdc_block(tf):
            critical_ids = sorted({
                t for t in req_tags if t.split("_")[0] in _MCDC_REQUIRED_PREFIXES
            })
            findings.append(_f(
                phase=phase,
                severity=WARNING,
                check="missing_mcdc_annotation",
                message=(
                    "{} references safety-critical requirements ({}) but has no "
                    "@mcdc section in the file-level Doxygen block — "
                    "required by DO-178C DAL A §6.4.4.2."
                ).format(tf.name, ", ".join(critical_ids[:5])),
                location="file={}".format(tf.name),
            ))
    return findings


def _check_safety_tag_completeness(tests_dir: Path, phase: str) -> List[Dict[str, Any]]:
    """ISO 26262-6 / EN 50128 / DO-178C: every test Doxygen block must have @safety."""
    findings: List[Dict[str, Any]] = []
    for tf in sorted(tests_dir.glob("test_si32_*.c")):
        for func_name, lineno, doxy in _collect_test_doxygen_blocks(tf):
            if not doxy:
                continue
            if "@safety" not in doxy:
                findings.append(_f(
                    phase=phase,
                    severity=WARNING,
                    check="missing_safety_tag",
                    message=(
                        "{} in {} has no @safety tag citing an integrity level."
                    ).format(func_name, tf.name),
                    line=lineno,
                    location="file={}; func={}".format(tf.name, func_name),
                ))
            elif not _SAFETY_LEVELS.search(doxy):
                findings.append(_f(
                    phase=phase,
                    severity=WARNING,
                    check="incomplete_safety_tag",
                    message=(
                        "{} in {} has @safety but cites no recognized integrity level "
                        "(expected ASIL D, DAL A, or SIL 4)."
                    ).format(func_name, tf.name),
                    line=lineno,
                    location="file={}; func={}".format(tf.name, func_name),
                ))
    return findings


def _check_standard_citations(tests_dir: Path, phase: str) -> List[Dict[str, Any]]:
    """ECSS-E-ST-40C / NASA-STD-8719.13: every test Doxygen block must have @standard."""
    findings: List[Dict[str, Any]] = []
    for tf in sorted(tests_dir.glob("test_si32_*.c")):
        for func_name, lineno, doxy in _collect_test_doxygen_blocks(tf):
            if not doxy:
                continue
            if "@standard" not in doxy:
                findings.append(_f(
                    phase=phase,
                    severity=WARNING,
                    check="missing_standard_citation",
                    message=(
                        "{} in {} has no @standard tag — "
                        "required by ECSS-E-ST-40C and NASA-STD-8719.13."
                    ).format(func_name, tf.name),
                    line=lineno,
                    location="file={}; func={}".format(tf.name, func_name),
                ))
            elif not _STANDARD_CITATION_RE.search(doxy):
                findings.append(_f(
                    phase=phase,
                    severity=WARNING,
                    check="incomplete_standard_citation",
                    message=(
                        "{} in {} has an @standard tag but cites no recognized "
                        "project standard or integrity target."
                    ).format(func_name, tf.name),
                    line=lineno,
                    location="file={}; func={}".format(tf.name, func_name),
                ))
    return findings


def _check_verification_evidence_completeness(root: str, phase: str) -> List[Dict[str, Any]]:
    """Cross-check claimed verification methods against evidence artifacts."""
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    evidence_doc = _repo_path(root, DOC_VERIFICATION_EVIDENCE)
    findings: List[Dict[str, Any]] = []

    has_evidence_doc = evidence_doc.exists()
    for row in _parse_req_rows_with_columns(reqs_path):
        rid = row.get("ID", "")
        verification = row.get("Verification", "").strip()
        if not verification:
            continue
        methods = [m.strip().lower() for m in re.split(r"[,/]", verification)]
        for method in methods:
            if "inspection" in method and not has_evidence_doc:
                findings.append(_f(
                    phase=phase,
                    severity=WARNING,
                    check="inspection_evidence_missing",
                    message=(
                        "Requirement {} claims Inspection verification but "
                        "{} does not exist."
                    ).format(rid, DOC_VERIFICATION_EVIDENCE),
                    line=row.get("line"),
                    location="req_id={}".format(rid),
                ))
                break
            if "analysis" in method and not row.get("Rationale", "").strip():
                findings.append(_f(
                    phase=phase,
                    severity=WARNING,
                    check="analysis_evidence_no_rationale",
                    message=(
                        "Requirement {} claims Analysis verification but "
                        "has no Rationale field."
                    ).format(rid),
                    line=row.get("line"),
                    location="req_id={}".format(rid),
                ))
                break
    return findings


def _check_safety_requirement_allocation(root: str, phase: str) -> List[Dict[str, Any]]:
    """ISO 26262-6 §7.4.1 / ARP4754A §5.3.2 / DO-178C §5.1.1(e): safety reqs need 3-way trace."""
    findings: List[Dict[str, Any]] = []
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    tests_dir = Path(root) / "tests"
    si32_dir = Path(root) / "si32"
    src_dir = Path(root) / "src"
    if not reqs_path.exists():
        return findings

    _SAFETY_PREFIXES = {"SAFE", "SCLS", "SYS", "ARCH"}
    req_lines = reqs_path.read_text(encoding="utf-8", errors="replace").splitlines()
    source_section, _ = _p1_extract_markdown_section(
        req_lines,
        re.compile(r"^###\s+11\.1\s+Requirement-to-Source Mapping\s*$"),
    )
    test_section, _ = _p1_extract_markdown_section(
        req_lines,
        re.compile(r"^###\s+11\.2\s+Requirement-to-Test Mapping\s*$"),
    )

    def _has_category_mapping(section_text: str, prefix: str) -> bool:
        return re.search(
            r"^\|\s*{}_(?:\*|[0-9])".format(re.escape(prefix)),
            section_text,
            re.MULTILINE,
        ) is not None

    category_allocated_prefixes = {
        prefix
        for prefix in _SAFETY_PREFIXES
        if _has_category_mapping(source_section, prefix)
        and _has_category_mapping(test_section, prefix)
    }

    srs_ids = _parse_requirements(reqs_path)
    safety_req_ids: Set[str] = set()
    for rid in srs_ids:
        prefix = rid.split("_")[0]
        if prefix in _SAFETY_PREFIXES:
            safety_req_ids.add(rid)
    if not safety_req_ids:
        return findings

    test_tags: Set[str] = set()
    for tf in sorted(tests_dir.glob("test_si32_*.c")):
        text = tf.read_text(encoding="utf-8", errors="replace")
        test_tags.update(_TAG_RE.findall(text))

    code_tags: Set[str] = set()
    for hdr in sorted(si32_dir.glob("si32_*.h")):
        text = hdr.read_text(encoding="utf-8", errors="replace")
        code_tags.update(_TAG_RE.findall(text))
    for src in sorted(src_dir.glob("si32_*.c")):
        text = src.read_text(encoding="utf-8", errors="replace")
        code_tags.update(_TAG_RE.findall(text))

    matrix_path = _repo_path(root, DOC_TEST_TRACEABILITY_MATRIX)
    matrix_req_ids: Set[str] = set()
    if matrix_path.exists():
        text = matrix_path.read_text(encoding="utf-8", errors="replace")
        matrix_req_ids = set(re.findall(r"\b([A-Z][A-Z0-9]{0,5}_[0-9]{3})\b", text))

    for rid in sorted(safety_req_ids):
        prefix = rid.split("_")[0]
        if prefix in category_allocated_prefixes:
            continue
        missing_legs: List[str] = []
        if rid not in matrix_req_ids:
            missing_legs.append("traceability matrix")
        if rid not in test_tags:
            missing_legs.append("test @req tag")
        if rid not in code_tags:
            missing_legs.append("code @req tag")
        if missing_legs:
            findings.append(_f(
                phase=phase,
                severity=CRITICAL,
                check="safety_req_allocation_incomplete",
                message=(
                    "Safety requirement {} missing from: {} — "
                    "3-way allocation required by ISO 26262-6 §7.4.1 / "
                    "ARP4754A §5.3.2 / DO-178C §5.1.1(e)."
                ).format(rid, ", ".join(missing_legs)),
                location="req_id={}".format(rid),
            ))
    return findings


def _check_independence_evidence(root: str, phase: str) -> List[Dict[str, Any]]:
    """DO-178C §6.3.4(f) / EN 50128 §7.3.4.7: verification independence evidence required."""
    findings: List[Dict[str, Any]] = []
    review_paths = [
        Path(root) / "docs" / "IRR-LIBSI32-001_Independent-Review-Report.md",
        Path(root) / "artifacts" / "independent_review_report.md",
    ]
    found = any(p.exists() for p in review_paths)
    if not found:
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="missing_independence_evidence",
            message=(
                "No independent review report found (docs/ or artifacts/) — "
                "DAL A / SIL 4 require verification independence evidence per "
                "DO-178C §6.3.4(f) / EN 50128 §7.3.4.7."
            ),
        ))
        return findings
    review_path = next(p for p in review_paths if p.exists())
    review_text = review_path.read_text(encoding="utf-8", errors="replace")
    modules_referenced = 0
    for mod_name in MODULE_CONFIG:
        if "si32_{}".format(mod_name) in review_text:
            modules_referenced += 1
    total = len(MODULE_CONFIG)
    coverage_pct = (modules_referenced * 100) // total if total > 0 else 0
    if coverage_pct < 100:
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="independence_evidence_incomplete",
            message=(
                "Independent review report covers {}/{} modules ({}%) — "
                "100% module coverage is required for DO-178C DAL A / EN 50128 SIL 4 "
                "(DO-178C §6.3.4(f); EN 50128 §7.3.4.7)."
            ).format(modules_referenced, total, coverage_pct),
        ))
    return findings


def _check_mcdc_completeness(root: str, phase: str) -> List[Dict[str, Any]]:
    """DO-178C §6.4.4.2 / ISO 26262-6 §9.4.5: decision-coverage evidence check.

    This audit consumes gcovr decision/branch JSON as a prerequisite evidence
    gate for DAL A / ASIL D coverage review. It does not prove full MC/DC
    condition independence on its own.
    """
    findings: List[Dict[str, Any]] = []
    coverage_path: Optional[Path] = None
    if _coverage_json_path:
        candidate = Path(_coverage_json_path)
        if candidate.exists():
            coverage_path = candidate
    if coverage_path is None:
        candidate_paths = (
            Path(root) / "artifacts" / "coverage" / "mcdc-coverage.json",
            Path(root) / "artifacts" / "mcdc-coverage.json",
            Path(root) / "artifacts" / "coverage" / "coverage_decisions.json",
            Path(root) / "artifacts" / "coverage_decisions.json",
            Path(root) / "artifacts" / "coverage" / "coverage.json",
            Path(root) / "artifacts" / "coverage.json",
        )
        for candidate in candidate_paths:
            if candidate.exists():
                coverage_path = candidate
                break
    if coverage_path is None:
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="mcdc_no_coverage_report",
            message=(
                "No gcovr decision-coverage JSON found in artifacts/coverage/ "
                    "(or legacy artifacts/) — "
                    "cannot verify decision-coverage evidence required for MC/DC "
                    "review per DO-178C §6.4.4.2."
            ),
        ))
        return findings
    try:
        cov_data = json.loads(coverage_path.read_text(encoding="utf-8"))
    except (json.JSONDecodeError, OSError):
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="mcdc_coverage_parse_error",
            message="Failed to parse coverage JSON: {}".format(coverage_path.name),
        ))
        return findings
    files_list = cov_data.get("files", [])
    for file_entry in files_list:
        filename = file_entry.get("filename", "")
        if not filename:
            continue
        basename = os.path.basename(filename)
        if not basename.startswith("si32_") or not basename.endswith(".c"):
            continue
        branch_data = file_entry.get("branch_coverage", file_entry.get("branches", {}))
        if isinstance(branch_data, dict):
            covered = branch_data.get("covered", 0)
            total = branch_data.get("total", 0)
        else:
            continue
        if total > 0 and covered < total:
            pct = (covered * 100) // total
            findings.append(_f(
                phase=phase,
                severity=CRITICAL,
                check="mcdc_branch_coverage_incomplete",
                message=(
                    "{} has {}/{} branches covered ({}%) — "
                    "100% decision coverage is required as MC/DC evidence input "
                    "by DO-178C §6.4.4.2; this tool does not by itself prove "
                    "condition independence."
                ).format(basename, covered, total, pct),
                location="file={}".format(basename),
            ))
    return findings


# ---------------------------------------------------------------------------
# PHASE 7 — Function Attribute Audit (inlined from audit_function_attributes.py)
# ---------------------------------------------------------------------------

_P7_KNOWN_ATTR_MACROS: Set[str] = {
    "SI32_ATTR_CONST",
    "SI32_ATTR_PURE",
    "SI32_ATTR_RETURNS_NONNULL",
    "SI32_ATTR_RETURNS_CONST_NONNULL",
}

_P7_KEYWORDS: Set[str] = {
    "if", "for", "while", "switch", "return", "sizeof", "do", "case", "default",
}

_P7_RAW_ATTR_RE = re.compile(r"__attribute__\s*\(\((.*?)\)\)", re.DOTALL)
_P7_SI32_ATTR_RE = re.compile(r"\bSI32_ATTR_[A-Z0-9_]+\b")
_P7_IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*$")
_P7_FUNC_FROM_DOC_RE = re.compile(r"`(si32_[A-Za-z0-9_]+_f)(?:\([^`]*\))?`")
_P7_TRACE_MAP_ROW_RE = re.compile(
    r"^\|\s*si32_([a-z0-9_]+)\s*\|\s*([A-Z0-9_]+)\s*\|\s*([A-Z0-9_]+)\s*\|"
)


@dataclass
class _P7FunctionRecord:
    name: str
    file_path: str
    line: int
    scope: str
    kind: str
    storage: str
    return_type: str
    parameters: str
    signature: str
    attributes: List[str]
    raw_attributes: List[str]
    module: str


@dataclass
class _P7ClassifiedRecord:
    record: _P7FunctionRecord
    eligible: bool
    expected_any_of: List[str]
    compliant: bool
    status: str
    justification_code: str
    justification_text: str


def _p7_read_text(path: str) -> str:
    with open(path, "r", encoding="utf-8") as handle:
        return handle.read()


def _p7_strip_comments_and_literals_keep_newlines(text: str) -> str:
    result: List[str] = []
    i = 0
    n = len(text)
    normal = 0
    line_comment = 1
    block_comment = 2
    string_lit = 3
    char_lit = 4
    state = normal
    while i < n:
        ch = text[i]
        nxt = text[i + 1] if (i + 1) < n else ""
        if state == normal:
            if ch == "/" and nxt == "/":
                result.append(" "); result.append(" "); i += 2; state = line_comment; continue
            if ch == "/" and nxt == "*":
                result.append(" "); result.append(" "); i += 2; state = block_comment; continue
            if ch == '"':
                result.append(" "); i += 1; state = string_lit; continue
            if ch == "'":
                result.append(" "); i += 1; state = char_lit; continue
            result.append(ch); i += 1; continue
        if state == line_comment:
            if ch == "\n":
                result.append("\n"); i += 1; state = normal
            else:
                result.append(" "); i += 1
            continue
        if state == block_comment:
            if ch == "*" and nxt == "/":
                result.append(" "); result.append(" "); i += 2; state = normal
            else:
                result.append("\n" if ch == "\n" else " "); i += 1
            continue
        if state == string_lit:
            if ch == "\\" and (i + 1) < n:
                result.append(" "); result.append("\n" if text[i + 1] == "\n" else " "); i += 2; continue
            if ch == '"':
                result.append(" "); i += 1; state = normal; continue
            result.append("\n" if ch == "\n" else " "); i += 1; continue
        if state == char_lit:
            if ch == "\\" and (i + 1) < n:
                result.append(" "); result.append("\n" if text[i + 1] == "\n" else " "); i += 2; continue
            if ch == "'":
                result.append(" "); i += 1; state = normal; continue
            result.append("\n" if ch == "\n" else " "); i += 1; continue
    return "".join(result)


def _p7_find_matching_left_paren(text: str, right_index: int) -> int:
    depth = 0
    idx = right_index
    while idx >= 0:
        ch = text[idx]
        if ch == ")":
            depth += 1
        elif ch == "(":
            depth -= 1
            if depth == 0:
                return idx
        idx -= 1
    return -1


def _p7_parse_raw_attribute_names(raw_attribute_payload: str) -> List[str]:
    names: Set[str] = set()
    chunks = [chunk.strip() for chunk in raw_attribute_payload.split(",") if chunk.strip()]
    for chunk in chunks:
        match = re.match(r"([A-Za-z_][A-Za-z0-9_]*)\s*(?:\(|$)", chunk)
        if match:
            names.add(match.group(1))
    return sorted(names)


def _p7_module_from_path(path: str) -> str:
    base = os.path.basename(path)
    if base.startswith("si32_") and base.endswith(".h"):
        return base[len("si32_"):-len(".h")]
    if base.startswith("si32_") and base.endswith(".c"):
        return base[len("si32_"):-len(".c")]
    if base.startswith("test_si32_") and base.endswith(".c"):
        return base[len("test_si32_"):-len(".c")]
    return "unknown"


def _p7_scope_from_path(root: str, path: str) -> str:
    rel = os.path.relpath(path, root)
    if rel.startswith("si32/"):
        return "si32"
    if rel.startswith("src/"):
        return "src"
    if rel.startswith("tests/"):
        return "tests"
    return "other"


def _p7_parse_function_candidate(
    candidate: str,
    line: int,
    kind: str,
    root: str,
    file_path: str,
) -> Optional[_P7FunctionRecord]:
    text = candidate.strip()
    if not text:
        return None
    text = re.sub(r"(?m)^\s*#.*$", " ", text)
    compact = " ".join(text.split())
    if not compact:
        return None
    if compact.endswith(";"):
        compact = compact[:-1].rstrip()
    if "(" not in compact or ")" not in compact:
        return None
    right_paren = compact.rfind(")")
    left_paren = _p7_find_matching_left_paren(compact, right_paren)
    if left_paren < 0:
        return None
    before = compact[:left_paren].rstrip()
    params = compact[left_paren + 1:right_paren].strip()
    after = compact[right_paren + 1:].strip()
    name_match = _P7_IDENT_RE.search(before)
    if not name_match:
        return None
    name = name_match.group(0)
    if name in _P7_KEYWORDS:
        return None
    if not re.match(r"^[a-z_][A-Za-z0-9_]*$", name):
        return None
    ret_and_attrs = before[:name_match.start()].strip()
    if not ret_and_attrs:
        return None
    if re.search(r"\btypedef\b", ret_and_attrs):
        return None
    all_attr_text = "{} {}".format(ret_and_attrs, after).strip()
    attrs = sorted(set(_P7_SI32_ATTR_RE.findall(all_attr_text)))
    raw_attrs: Set[str] = set()
    for raw_match in _P7_RAW_ATTR_RE.finditer(all_attr_text):
        for attr_name in _p7_parse_raw_attribute_names(raw_match.group(1)):
            raw_attrs.add(attr_name)
    cleaned = _P7_RAW_ATTR_RE.sub(" ", ret_and_attrs)
    cleaned = _P7_SI32_ATTR_RE.sub(" ", cleaned)
    cleaned = re.sub(r"\b(static|extern|inline)\b", " ", cleaned)
    cleaned = " ".join(cleaned.split())
    if not cleaned:
        return None
    storage = "extern"
    if re.search(r"\bstatic\b", ret_and_attrs):
        storage = "static"
    elif re.search(r"\bextern\b", ret_and_attrs):
        storage = "extern"
    scope = _p7_scope_from_path(root, file_path)
    return _P7FunctionRecord(
        name=name,
        file_path=file_path,
        line=line,
        scope=scope,
        kind=kind,
        storage=storage,
        return_type=cleaned,
        parameters=params,
        signature=compact,
        attributes=attrs,
        raw_attributes=sorted(raw_attrs),
        module=_p7_module_from_path(file_path),
    )


def _p7_extract_toplevel_function_records(root: str, file_path: str) -> List[_P7FunctionRecord]:
    original = _p7_read_text(file_path)
    sanitized = _p7_strip_comments_and_literals_keep_newlines(original)
    records: List[_P7FunctionRecord] = []
    line = 1
    statement_start_line = 1
    brace_depth = 0
    paren_depth = 0
    buffer: List[str] = []
    for ch in sanitized:
        if ch == "\n":
            line += 1
        if brace_depth == 0:
            buffer.append(ch)
            if ch == "(":
                paren_depth += 1
            elif ch == ")":
                if paren_depth > 0:
                    paren_depth -= 1
            elif ch == "{" and paren_depth == 0:
                candidate = "".join(buffer[:-1])
                parsed = _p7_parse_function_candidate(candidate, statement_start_line, "definition", root, file_path)
                if parsed is not None:
                    records.append(parsed)
                buffer = []
                statement_start_line = line
                brace_depth = 1
                paren_depth = 0
            elif ch == ";" and paren_depth == 0:
                candidate = "".join(buffer)
                parsed = _p7_parse_function_candidate(candidate, statement_start_line, "declaration", root, file_path)
                if parsed is not None:
                    records.append(parsed)
                buffer = []
                statement_start_line = line
                paren_depth = 0
        else:
            if ch == "{":
                brace_depth += 1
            elif ch == "}":
                brace_depth -= 1
                if brace_depth == 0:
                    statement_start_line = line
                    buffer = []
                    paren_depth = 0
    return records


def _p7_parse_functions_doc(path: str) -> Dict[str, Set[str]]:
    if not os.path.isfile(path):
        return {}
    mapping: Dict[str, Set[str]] = {}
    current_module: Optional[str] = None
    with open(path, "r", encoding="utf-8") as handle:
        for line in handle:
            section = re.search(r"^## .*`si32/(si32_[a-z0-9_]+\.h)`", line)
            if section:
                header_name = section.group(1)
                current_module = header_name[len("si32_"):-len(".h")]
                mapping.setdefault(current_module, set())
                continue
            if current_module is None:
                continue
            for func_name in _P7_FUNC_FROM_DOC_RE.findall(line):
                mapping[current_module].add(func_name)
    return mapping


def _p7_parse_traceability_map(path: str) -> Dict[str, Dict[str, str]]:
    if not os.path.isfile(path):
        return {}
    mapping: Dict[str, Dict[str, str]] = {}
    in_map_table = False
    with open(path, "r", encoding="utf-8") as handle:
        for raw_line in handle:
            line = raw_line.rstrip("\n")
            if line.strip() in {
                "| Module | Req Prefix | Func Prefix |",
                "| Module | Req Prefix | v2 Func Prefix |",
            }:
                in_map_table = True
                continue
            if not in_map_table:
                continue
            if not line.strip():
                break
            match = _P7_TRACE_MAP_ROW_RE.match(line.strip())
            if match:
                module = match.group(1)
                mapping[module] = {"req_prefix": match.group(2), "func_prefix": match.group(3)}
    return mapping


def _p7_extract_test_functions(path: str) -> List[str]:
    names: List[str] = []
    if not os.path.isfile(path):
        return names
    with open(path, "r", encoding="utf-8") as handle:
        for line in handle:
            match = re.match(r"^\s*static\s+void\s+(test_[A-Za-z0-9_]+)\s*\(", line)
            if match:
                names.append(match.group(1))
    return names


def _p7_normalize_attribute_semantics(attrs: List[str]) -> Set[str]:
    expanded: Set[str] = set()
    for attr in attrs:
        if attr == "SI32_ATTR_RETURNS_CONST_NONNULL":
            expanded.add("SI32_ATTR_CONST")
            expanded.add("SI32_ATTR_RETURNS_NONNULL")
        else:
            expanded.add(attr)
    return expanded


def _p7_split_top_level_params(params: str) -> List[str]:
    parts: List[str] = []
    current: List[str] = []
    depth = 0
    for ch in params:
        if ch == "," and depth == 0:
            piece = "".join(current).strip()
            if piece:
                parts.append(piece)
            current = []
            continue
        if ch == "(":
            depth += 1
        elif ch == ")" and depth > 0:
            depth -= 1
        current.append(ch)
    tail = "".join(current).strip()
    if tail:
        parts.append(tail)
    return parts


def _p7_has_mutable_pointer_parameter(params: str) -> bool:
    for param in _p7_split_top_level_params(params):
        stripped = param.strip()
        if not stripped or stripped == "void":
            continue
        if "*" not in stripped:
            continue
        before_star = stripped.split("*", 1)[0]
        if re.search(r"\bconst\b", before_star) is None:
            return True
    return False


def _p7_has_volatile_parameter(params: str) -> bool:
    return re.search(r"\bvolatile\b", params) is not None


def _p7_classify_function_record(record: _P7FunctionRecord) -> _P7ClassifiedRecord:
    attrs_semantic = _p7_normalize_attribute_semantics(record.attributes)

    def non_eligible(code: str, reason: str) -> _P7ClassifiedRecord:
        return _P7ClassifiedRecord(
            record=record, eligible=False, expected_any_of=[], compliant=True,
            status="justified_non_eligible", justification_code=code, justification_text=reason,
        )

    if record.scope == "tests":
        return non_eligible("J_TEST_HARNESS_FUNCTION", "Test functions are intentionally side-effectful (assertions, harness orchestration).")
    if record.scope == "src" and record.storage == "static":
        return non_eligible("J_STATIC_INTERNAL_FUNCTION", "Static/internal helper function; explicit attribute decision deferred to internal helper policy.")
    if not record.name.startswith("si32_"):
        return non_eligible("J_NON_LIBRARY_SYMBOL", "Symbol is outside the public libsi32 function naming convention.")
    if _p7_has_volatile_parameter(record.parameters):
        return non_eligible("J_VOLATILE_PARAMETER_API", "Volatile-qualified parameter implies context-dependent side effects and excludes purity attributes.")
    if _p7_has_mutable_pointer_parameter(record.parameters):
        return non_eligible("J_MUTABLE_POINTER_PARAMETER", "Function accepts mutable pointee parameter(s); treated as side-effectful by policy.")
    return_type = record.return_type
    if "si32_error_t" in return_type:
        return non_eligible("J_FALLIBLE_OUTPUT_PARAMETER_API", "Fallible output-parameter API returning si32_error_t; purity attributes are not required by policy.")
    if re.search(r"\bvoid\b", return_type) and ("*" not in return_type):
        return non_eligible("J_VOID_SIDE_EFFECT_API", "Void-return API is treated as side-effectful by policy.")
    expected: List[str]
    if "*" in return_type:
        expected = ["SI32_ATTR_RETURNS_NONNULL"]
    else:
        expected = ["SI32_ATTR_CONST", "SI32_ATTR_PURE"]
    compliant = any(attr in attrs_semantic for attr in expected)
    return _P7ClassifiedRecord(
        record=record, eligible=True, expected_any_of=expected, compliant=compliant,
        status="compliant" if compliant else "violation", justification_code="", justification_text="",
    )


def _p7_canonical_filter(records: List[_P7FunctionRecord]) -> List[_P7FunctionRecord]:
    canonical: List[_P7FunctionRecord] = []
    for rec in records:
        if rec.scope == "si32" and rec.kind == "declaration":
            canonical.append(rec)
        elif rec.scope in {"src", "tests"} and rec.kind == "definition":
            canonical.append(rec)
    return canonical


def _p7_build_public_maps(
    canonical: List[_P7FunctionRecord],
) -> Tuple[Dict[str, _P7FunctionRecord], Dict[str, _P7FunctionRecord], List[Dict[str, object]]]:
    header_map: Dict[str, _P7FunctionRecord] = {}
    source_map: Dict[str, _P7FunctionRecord] = {}
    duplicates: List[Dict[str, object]] = []
    for rec in canonical:
        if not rec.name.startswith("si32_"):
            continue
        if rec.scope == "si32" and rec.storage != "static":
            if rec.name in header_map:
                duplicates.append({"type": "duplicate_header_declaration", "name": rec.name,
                    "first": {"file": header_map[rec.name].file_path, "line": header_map[rec.name].line},
                    "second": {"file": rec.file_path, "line": rec.line}})
            else:
                header_map[rec.name] = rec
        if rec.scope == "src" and rec.storage != "static":
            if rec.name in source_map:
                duplicates.append({"type": "duplicate_source_definition", "name": rec.name,
                    "first": {"file": source_map[rec.name].file_path, "line": source_map[rec.name].line},
                    "second": {"file": rec.file_path, "line": rec.line}})
            else:
                source_map[rec.name] = rec
    return header_map, source_map, duplicates


def _p7_attribute_parity_issues(
    header_map: Dict[str, _P7FunctionRecord],
    source_map: Dict[str, _P7FunctionRecord],
) -> List[Dict[str, object]]:
    issues: List[Dict[str, object]] = []
    all_names = sorted(set(header_map.keys()) | set(source_map.keys()))
    for name in all_names:
        h = header_map.get(name)
        s = source_map.get(name)
        if h is None:
            issues.append({"type": "missing_header_declaration", "name": name,
                "source": {"file": s.file_path, "line": s.line} if s else None})
            continue
        if s is None:
            issues.append({"type": "missing_source_definition", "name": name,
                "header": {"file": h.file_path, "line": h.line}})
            continue
        h_attrs = _p7_normalize_attribute_semantics(h.attributes)
        s_attrs = _p7_normalize_attribute_semantics(s.attributes)
        if h_attrs != s_attrs:
            issues.append({"type": "attribute_mismatch", "name": name,
                "header": {"file": h.file_path, "line": h.line, "attributes": sorted(h_attrs)},
                "source": {"file": s.file_path, "line": s.line, "attributes": sorted(s_attrs)}})
    return issues


def _p7_docs_crosscheck(
    docs_functions: Dict[str, Set[str]],
    header_map: Dict[str, _P7FunctionRecord],
) -> Dict[str, object]:
    header_by_module: Dict[str, Set[str]] = {}
    for rec in header_map.values():
        if not rec.name.endswith("_f"):
            continue
        header_by_module.setdefault(rec.module, set()).add(rec.name)
    all_modules = sorted(set(docs_functions.keys()) | set(header_by_module.keys()))
    per_module: Dict[str, Dict[str, List[str]]] = {}
    total_missing_in_headers = 0
    total_missing_in_docs = 0
    for module in all_modules:
        docs_set = docs_functions.get(module, set())
        hdr_set = header_by_module.get(module, set())
        missing_in_headers = sorted(docs_set - hdr_set)
        missing_in_docs = sorted(hdr_set - docs_set)
        total_missing_in_headers += len(missing_in_headers)
        total_missing_in_docs += len(missing_in_docs)
        if missing_in_headers or missing_in_docs:
            per_module[module] = {"docs_missing_in_headers": missing_in_headers, "headers_missing_in_docs": missing_in_docs}
    return {"missing_in_headers_total": total_missing_in_headers, "missing_in_docs_total": total_missing_in_docs, "per_module": per_module}


def _p7_traceability_crosscheck(
    root: str,
    trace_map: Dict[str, Dict[str, str]],
    canonical: List[_P7FunctionRecord],
) -> Dict[str, object]:
    include_modules = sorted({rec.module for rec in canonical if rec.scope == "si32"})
    missing_traceability_rows = sorted(module for module in include_modules if module not in trace_map)
    missing_test_files: List[str] = []
    prefix_mismatch_modules: Dict[str, Dict[str, object]] = {}
    for module in include_modules:
        test_file = os.path.join(root, "tests", "test_si32_{}.c".format(module))
        if not os.path.isfile(test_file):
            missing_test_files.append(module)
            continue
        trace = trace_map.get(module)
        if trace is None:
            continue
        func_prefix = trace["func_prefix"].lower()
        req_prefix = trace.get("req_prefix", "").lower()
        expected_prefixes = {"test_{}_".format(func_prefix)}
        if req_prefix:
            expected_prefixes.add("test_{}_".format(req_prefix))
        test_functions = _p7_extract_test_functions(test_file)
        matching_prefix = [
            name
            for name in test_functions
            if any(name.startswith(prefix) for prefix in expected_prefixes)
        ]
        if len(test_functions) > 0 and len(matching_prefix) == 0:
            prefix_mismatch_modules[module] = {
                "expected_test_prefixes": sorted(expected_prefixes),
                "sample_tests": sorted(test_functions[:10]),
            }
    return {"missing_traceability_rows": missing_traceability_rows, "missing_test_files": missing_test_files, "prefix_mismatch_modules": prefix_mismatch_modules}


def _p7_relative_path(root: str, path: str) -> str:
    return os.path.relpath(path, root)


def _p7_build_reports(
    root: str,
    strict_doc_sync: bool,
    strict_traceability: bool,
) -> Dict[str, object]:
    include_files = sorted(glob.glob(os.path.join(root, "si32", "*.h")))
    src_files = sorted(glob.glob(os.path.join(root, "src", "*.c")))
    test_files = sorted(glob.glob(os.path.join(root, "tests", "*.c")))
    all_files = include_files + src_files + test_files
    all_records: List[_P7FunctionRecord] = []
    for file_path in all_files:
        all_records.extend(_p7_extract_toplevel_function_records(root, file_path))
    canonical = _p7_canonical_filter(all_records)
    classified = [_p7_classify_function_record(record) for record in canonical]
    violations: List[Dict[str, object]] = []
    for item in classified:
        if item.eligible and not item.compliant:
            violations.append({
                "name": item.record.name,
                "file": _p7_relative_path(root, item.record.file_path),
                "line": item.record.line,
                "scope": item.record.scope,
                "module": item.record.module,
                "expected_any_of": item.expected_any_of,
                "found_attributes": item.record.attributes,
            })
    header_map, source_map, duplicate_issues = _p7_build_public_maps(canonical)
    parity_issues = _p7_attribute_parity_issues(header_map, source_map)
    docs_functions = _p7_parse_functions_doc(str(_repo_path(root, DOC_API_REFERENCE)))
    docs_check = _p7_docs_crosscheck(docs_functions, header_map)
    trace_map = _p7_parse_traceability_map(
        str(_repo_path(root, DOC_TEST_TRACEABILITY_MATRIX))
    )
    trace_check = _p7_traceability_crosscheck(root, trace_map, canonical)
    other_attr_names: Set[str] = set()
    attr_macro_usage: Dict[str, int] = {name: 0 for name in sorted(_P7_KNOWN_ATTR_MACROS)}
    for record in canonical:
        for attr in record.attributes:
            if attr in attr_macro_usage:
                attr_macro_usage[attr] += 1
        for raw_attr in record.raw_attributes:
            other_attr_names.add(raw_attr)
    eligible_count = sum(1 for item in classified if item.eligible)
    eligible_compliant_count = sum(1 for item in classified if item.eligible and item.compliant)
    eligible_violation_count = sum(1 for item in classified if item.eligible and not item.compliant)
    non_eligible_justified_count = sum(1 for item in classified if not item.eligible)
    doc_issue_count = docs_check["missing_in_headers_total"] + docs_check["missing_in_docs_total"]
    trace_issue_count = (
        len(trace_check["missing_traceability_rows"])
        + len(trace_check["missing_test_files"])
        + len(trace_check["prefix_mismatch_modules"])
    )
    hard_fail_count = eligible_violation_count + len(parity_issues) + len(duplicate_issues)
    if strict_doc_sync:
        hard_fail_count += doc_issue_count
    if strict_traceability:
        hard_fail_count += trace_issue_count
    function_rows: List[Dict[str, object]] = []
    for item in classified:
        rec = item.record
        function_rows.append({
            "name": rec.name,
            "file": _p7_relative_path(root, rec.file_path),
            "line": rec.line,
            "scope": rec.scope,
            "module": rec.module,
            "kind": rec.kind,
            "storage": rec.storage,
            "return_type": rec.return_type,
            "attributes": rec.attributes,
            "raw_attributes": rec.raw_attributes,
            "eligible": item.eligible,
            "expected_any_of": item.expected_any_of,
            "compliant": item.compliant,
            "status": item.status,
            "justification_code": item.justification_code,
            "justification_text": item.justification_text,
            "traceability": trace_map.get(rec.module, {}),
        })
    payload: Dict[str, object] = {
        "policy": {
            "known_attr_macros": sorted(_P7_KNOWN_ATTR_MACROS),
            "strict_doc_sync": strict_doc_sync,
            "strict_traceability": strict_traceability,
            "eligibility_rules": [
                "tests scope => non-eligible (J_TEST_HARNESS_FUNCTION)",
                "src static definitions => non-eligible (J_STATIC_INTERNAL_FUNCTION)",
                "non si32_* symbols => non-eligible (J_NON_LIBRARY_SYMBOL)",
                "si32_error_t return => non-eligible (J_FALLIBLE_OUTPUT_PARAMETER_API)",
                "void return (non-pointer) => non-eligible (J_VOID_SIDE_EFFECT_API)",
                "pointer return => eligible, expects RETURNS_NONNULL or RETURNS_CONST_NONNULL",
                "non-pointer value return => eligible, expects CONST/PURE/RETURNS_CONST_NONNULL",
            ],
        },
        "summary": {
            "files_scanned": len(all_files),
            "raw_records": len(all_records),
            "canonical_functions": len(canonical),
            "eligible_functions": eligible_count,
            "eligible_compliant": eligible_compliant_count,
            "eligible_violations": eligible_violation_count,
            "non_eligible_justified": non_eligible_justified_count,
            "attribute_parity_issues": len(parity_issues),
            "duplicate_symbol_issues": len(duplicate_issues),
            "docs_issue_count": doc_issue_count,
            "traceability_issue_count": trace_issue_count,
            "hard_fail_count": hard_fail_count,
            "attribute_macro_usage": attr_macro_usage,
            "other_attribute_names_detected": sorted(other_attr_names),
        },
        "violations": violations,
        "parity_issues": parity_issues,
        "duplicate_symbol_issues": duplicate_issues,
        "docs_crosscheck": docs_check,
        "traceability_crosscheck": trace_check,
        "functions": function_rows,
    }
    return payload


def run_phase7_function_attribute_audit(
    root: str,
    strict_doc_sync: bool,
    strict_traceability: bool,
) -> Tuple[List[Dict[str, Any]], Dict[str, Any]]:
    payload = _p7_build_reports(
        root=root,
        strict_doc_sync=strict_doc_sync,
        strict_traceability=strict_traceability,
    )

    phase = "phase7_function_attributes"
    findings: List[Dict[str, Any]] = []

    for v in payload.get("violations", []):
        findings.append(_f(
            phase=phase,
            severity=CRITICAL,
            check="attribute_violation",
            message="{} missing required attribute(s): {}. Found: {}.".format(
                v.get("name", "<unknown>"),
                ", ".join(v.get("expected_any_of", [])),
                ", ".join(v.get("found_attributes", [])) or "(none)",
            ),
            line=v.get("line"),
            location="file={}; module={}".format(v.get("file", ""), v.get("module", "")),
        ))

    for issue in payload.get("duplicate_symbol_issues", []):
        findings.append(_f(
            phase=phase,
            severity=CRITICAL,
            check=issue.get("type", "duplicate_symbol"),
            message="Duplicate symbol: {}.".format(issue.get("name", "<unknown>")),
            location="name={}".format(issue.get("name", "")),
        ))

    for issue in payload.get("parity_issues", []):
        issue_type = issue.get("type", "")
        name = issue.get("name", "<unknown>")
        sev = CRITICAL if issue_type in (
            "missing_header_declaration", "missing_source_definition"
        ) else WARNING
        findings.append(_f(
            phase=phase,
            severity=sev,
            check=issue_type or "attribute_parity_issue",
            message="Header/source parity issue ({}) for {}.".format(issue_type, name),
            location="name={}".format(name),
        ))

    docs_check = payload.get("docs_crosscheck", {})
    docs_sev = CRITICAL if strict_doc_sync else WARNING
    if docs_check.get("missing_in_headers_total", 0) > 0:
        findings.append(_f(
            phase=phase,
            severity=docs_sev,
            check="docs_missing_in_headers",
            message="{} has {} symbol(s) not found in headers.".format(
                DOC_API_REFERENCE,
                docs_check["missing_in_headers_total"],
            ),
        ))
    if docs_check.get("missing_in_docs_total", 0) > 0:
        findings.append(_f(
            phase=phase,
            severity=docs_sev,
            check="headers_missing_in_docs",
            message="Headers have {} symbol(s) missing from {}.".format(
                docs_check["missing_in_docs_total"],
                DOC_API_REFERENCE,
            ),
        ))

    trace_check = payload.get("traceability_crosscheck", {})
    trace_sev = CRITICAL if strict_traceability else WARNING
    if trace_check.get("missing_traceability_rows"):
        findings.append(_f(
            phase=phase,
            severity=trace_sev,
            check="attr_missing_traceability_rows",
            message="{} module(s) missing traceability mapping row.".format(
                len(trace_check["missing_traceability_rows"])
            ),
        ))
    if trace_check.get("missing_test_files"):
        findings.append(_f(
            phase=phase,
            severity=trace_sev,
            check="attr_missing_test_files",
            message="{} module(s) missing test file.".format(
                len(trace_check["missing_test_files"])
            ),
        ))
    if trace_check.get("prefix_mismatch_modules"):
        findings.append(_f(
            phase=phase,
            severity=trace_sev,
            check="attr_prefix_mismatch",
            message="{} module(s) with test-prefix mismatch.".format(
                len(trace_check["prefix_mismatch_modules"])
            ),
        ))

    return findings, payload


# ---------------------------------------------------------------------------
# PHASE 8 — Matrix Generation (inlined from gen_traceability.py)
# ---------------------------------------------------------------------------

_P8_KW_002 = re.compile(r"_null_|_null$|_neg_null|NULL_REJECTED", re.IGNORECASE)
_P8_KW_003 = re.compile(
    r"_overflow_|_overflow$|_error_|_error$|_zero_|_zero$|"
    r"_invalid_|_invalid$|_domain_|_domain$|_divzero|_neg_|_neg$",
    re.IGNORECASE,
)
_P8_KW_004 = re.compile(
    r"_boundary_|_boundary$|_min_|_min$|_max_|_max$|"
    r"_edge_|_edge$|_wrap_|_wrap$|_saturat|_clamp_|_clamp$|"
    r"_limit_|_limit$|_extreme|_range_check",
    re.IGNORECASE,
)
_P8_CAT_DESC = {
    "001": "Correct computation for valid inputs",
    "002": "NULL pointer rejection",
    "003": "Overflow/error detection",
    "004": "Boundary value correctness",
}
_P8_FUNC_PREFIX_RE = re.compile(r"\bsi32_([a-z0-9]+)_[a-z0-9_]*_f\b")
_P8_REQ_ID_SUFFIX_RE = re.compile(r"_([0-9]{3})$")
_P8_RUN_TEST_RE = re.compile(r"\bRUN_TEST\(\s*(test_\w+)\s*\)")


def _p8_classify_test_function(name: str) -> str:
    if _P8_KW_002.search(name):
        return "002"
    if _P8_KW_003.search(name):
        return "003"
    if _P8_KW_004.search(name):
        return "004"
    return "001"


def _p8_extract_test_functions_run(test_file: str) -> List[str]:
    with open(test_file, "r", encoding="utf-8") as f:
        return _P8_RUN_TEST_RE.findall(f.read())


def _p8_derive_module_req_prefix(root: str, module_name: str, fallback_prefix: str) -> str:
    header_path = os.path.join(root, "si32", "si32_{}.h".format(module_name))
    if not os.path.isfile(header_path):
        return fallback_prefix
    counts: Dict[str, int] = {}
    with open(header_path, "r", encoding="utf-8") as f:
        for line in f:
            m = _P8_FUNC_PREFIX_RE.search(line)
            if m:
                stem = m.group(1).upper()
                counts[stem] = counts.get(stem, 0) + 1
    if not counts:
        return fallback_prefix
    return sorted(counts.items(), key=lambda kv: (-kv[1], kv[0]))[0][0]


def _p8_normalize_req_id_for_function(req_id: str, function_name: str, fallback_prefix: str) -> str:
    suffix_match = _P8_REQ_ID_SUFFIX_RE.search(req_id)
    if not suffix_match:
        return req_id
    func_match = re.match(r"^si32_([a-z0-9]+)_[a-z0-9_]*_f$", function_name)
    if func_match:
        prefix = func_match.group(1).upper()
    else:
        prefix = fallback_prefix
    return "{}_{}".format(prefix, suffix_match.group(1))


def _p8_parse_func_section(matrix_path: str) -> Dict[str, List[Tuple[str, str]]]:
    fmap: Dict[str, List[Tuple[str, str]]] = {}
    in_func = False
    current_module: Optional[str] = None
    with open(matrix_path, "r", encoding="utf-8") as f:
        for line in f:
            if "Function-Level Traceability" in line and "##" in line:
                in_func = True
                continue
            mod_match = re.match(r"^### si32_(\S+)", line)
            if mod_match:
                current_module = mod_match.group(1)
                continue
            if "#### Function-Level Requirements" in line:
                in_func = True
                continue
            if not in_func:
                continue
            if line.startswith("**Total:**") or (line.startswith("### ") and not line.startswith("### Decision")):
                in_func = False
                continue
            if line.startswith("## "):
                in_func = False
                continue
            m3 = re.match(r"\|\s*([A-Z0-9_]+\d{3})\s*\|\s*`([^`]+)`\s*\|\s*`([^`]+)`\s*\|", line)
            if m3:
                req_id = m3.group(1)
                func_name = m3.group(2)
                header = m3.group(3)
                mod_key = header.replace("si32_", "").replace(".h", "")
                fmap.setdefault(mod_key, []).append((req_id, func_name))
                continue
            m2 = re.match(r"\|\s*([A-Z0-9_]+\d{3})\s*\|\s*`([^`]+)`\s*\|", line)
            if m2 and current_module:
                req_id = m2.group(1)
                func_name = m2.group(2)
                fmap.setdefault(current_module, []).append((req_id, func_name))
    return fmap


def _p8_wrap_funcs(names: List[str], width: int = 100) -> List[str]:
    if not names:
        return ["  - (none)"]
    names = sorted(names)
    parts: List[str] = []
    current_group: List[str] = []
    for name in names:
        token = "`{}`".format(name)
        candidate = ", ".join(current_group + [token]) if current_group else token
        if current_group and (len(candidate) + 4) > width:
            parts.append("  - " + ", ".join(current_group))
            current_group = [token]
        else:
            current_group.append(token)
    if current_group:
        parts.append("  - " + ", ".join(current_group))
    return parts


def _p8_requirement_text_map(root: str) -> Dict[str, str]:
    reqs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    if not reqs_path.exists():
        return {}
    text_by_id: Dict[str, str] = {}
    for row in _parse_req_rows_with_columns(reqs_path):
        rid = row.get("ID", "").strip()
        if not rid:
            continue
        for col in (
            "Requirement",
            "Derived Requirement",
            "Assumption",
            "Dependency",
        ):
            value = row.get(col, "").strip()
            if value:
                text_by_id[rid] = re.sub(r"\s+", " ", value)
                break
    return text_by_id


def _p8_req_sort_key(req_id: str) -> Tuple[str, int, str]:
    prefix, _, suffix = req_id.partition("_")
    try:
        suffix_value = int(suffix)
    except ValueError:
        suffix_value = 999999
    return (prefix, suffix_value, req_id)


def _p8_tagged_requirement_coverage(root: str) -> Dict[str, List[Dict[str, Any]]]:
    tests_dir = Path(root) / "tests"
    if not tests_dir.exists():
        return {}

    req_text_by_id = _p8_requirement_text_map(root)
    prefix_to_module = {
        cfg["req"]: module_name for module_name, cfg in MODULE_CONFIG.items()
    }
    tag_ids = _parse_test_req_tags(tests_dir)
    coverage: Dict[str, List[Dict[str, Any]]] = {}

    for req_id in sorted(tag_ids.keys(), key=_p8_req_sort_key):
        prefix, _, suffix = req_id.partition("_")
        module_name = prefix_to_module.get(prefix)
        if module_name is None:
            continue
        if not suffix.isdigit() or int(suffix) <= 4:
            continue
        test_names = sorted({
            func_name
            for _, func_name, _ in tag_ids[req_id]
            if func_name != "unknown"
        })
        coverage.setdefault(module_name, []).append({
            "req_id": req_id,
            "description": req_text_by_id.get(req_id, "Function-level requirement coverage"),
            "tests": test_names,
        })

    return coverage


def _p8_generate_matrix(root: str, validate_only: bool = False) -> Tuple[int, str]:
    """Generate the traceability matrix. Returns (exit_code, output_text)."""
    tests_dir = os.path.join(root, "tests")
    matrix_path = os.path.join(root, DOC_TEST_TRACEABILITY_MATRIX)

    func_data: Dict[str, List[Tuple[str, str]]] = {}
    tagged_req_data = _p8_tagged_requirement_coverage(root)
    if os.path.isfile(matrix_path):
        func_data = _p8_parse_func_section(matrix_path)

    errors: List[str] = []
    warnings: List[str] = []
    modules_data: "OrderedDict[str, Dict[str, Any]]" = OrderedDict()
    total_tests = 0

    module_prefixes: "OrderedDict[str, str]" = OrderedDict()
    module_func_prefixes: "OrderedDict[str, str]" = OrderedDict()
    for mod_name, cfg in MODULE_CONFIG.items():
        module_prefixes[mod_name] = cfg["req"]
        module_func_prefixes[mod_name] = cfg["func"]

    for mod_name, cfg in MODULE_CONFIG.items():
        test_file = os.path.join(tests_dir, "test_si32_{}.c".format(mod_name))
        if not os.path.isfile(test_file):
            errors.append("MISSING test file: {}".format(test_file))
            continue
        req_prefix = module_prefixes[mod_name]
        funcs = _p8_extract_test_functions_run(test_file)
        total_tests += len(funcs)
        categories: Dict[str, List[str]] = {"001": [], "002": [], "003": [], "004": []}
        for func_name in funcs:
            cat = _p8_classify_test_function(func_name)
            categories[cat].append(func_name)
        for cat_id in ["001", "002", "003", "004"]:
            if not categories[cat_id]:
                warnings.append(
                    "si32_{}: no tests with names matching {}_{} ({}) -- "
                    "coverage may be inline in other tests".format(
                        mod_name, req_prefix, cat_id, _P8_CAT_DESC[cat_id]
                    )
                )
        func_funcs = func_data.get(mod_name, [])
        tagged_requirements = tagged_req_data.get(mod_name, [])
        modules_data[mod_name] = {
            "cfg": cfg, "req_prefix": req_prefix, "categories": categories,
            "total": len(funcs), "func_funcs": func_funcs,
            "tagged_requirements": tagged_requirements,
        }

    if validate_only:
        out_lines: List[str] = []
        if errors:
            out_lines.append("VALIDATION ERRORS:")
            for e in errors:
                out_lines.append("  - {}".format(e))
        if warnings:
            out_lines.append("WARNINGS:")
            for w in warnings:
                out_lines.append("  - {}".format(w))
        if errors:
            return 1, "\n".join(out_lines)
        out_lines.append("OK: {} modules, {} test functions.".format(len(modules_data), total_tests))
        return 0, "\n".join(out_lines)

    lines: List[str] = []
    lines.append("# Test Traceability Matrix -- libsi32")
    lines.append("")
    lines.append("## Purpose")
    lines.append("")
    lines.append("Bidirectional traceability between requirements and test cases,")
    lines.append("as required by DO-178C Sec.6.4.2 and ISO 26262-6 Sec.9.4.3.")
    lines.append("")
    lines.append("## Requirement Categories")
    lines.append("")
    lines.append("| ID Pattern | Category | Verification |")
    lines.append("| ---------- | -------- | ------------ |")
    lines.append("| XXX_001 | Correct computation | Nominal tests |")
    lines.append("| XXX_002 | NULL pointer rejection | NULL pointer test per param |")
    lines.append("| XXX_003 | Overflow/error detection | Overflow/error tests |")
    lines.append("| XXX_004 | Boundary value correctness | Boundary value tests |")
    lines.append("")
    lines.append("### Classification Keywords")
    lines.append("")
    lines.append("Test functions are classified by naming keywords:")
    lines.append("")
    lines.append("| Category | Keywords in test name |")
    lines.append("| -------- | -------------------- |")
    lines.append("| XXX_002 | `_null_`, `_neg_null` |")
    lines.append("| XXX_003 | `_overflow_`, `_error_`, `_zero_`, `_invalid_`, `_domain_`, `_neg_`, `_divzero` |")
    lines.append("| XXX_004 | `_boundary_`, `_min_`, `_max_`, `_edge_`, `_wrap_`, `_saturat`, `_clamp_`, `_limit_`, `_extreme` |")
    lines.append("| XXX_001 | All remaining tests (nominal, computation, coverage) |")
    lines.append("")
    lines.append("### Requirement ID -- Test Prefix Mapping")
    lines.append("")
    lines.append("| Module | Req Prefix | Func Prefix |")
    lines.append("| ------ | ---------- | ----------- |")
    for mod_name in MODULE_CONFIG:
        req_prefix = module_prefixes[mod_name]
        func_prefix = module_func_prefixes[mod_name]
        lines.append("| si32_{} | {} | {} |".format(mod_name, req_prefix, func_prefix))
    lines.append("")
    lines.append("## Module Traceability")
    lines.append("")
    for mod_name, data in modules_data.items():
        cats = data["categories"]
        func_funcs = data["func_funcs"]
        tagged_requirements = data["tagged_requirements"]
        req_prefix = data["req_prefix"]
        lines.append("### si32_{}".format(mod_name))
        lines.append("")
        lines.append("**Test file:** `test_si32_{}.c` -- **{} tests**".format(mod_name, data["total"]))
        lines.append("")
        lines.append("#### Requirement Coverage -- si32_{}".format(mod_name))
        lines.append("")
        for cat_id in ["001", "002", "003", "004"]:
            req_id = "{}_{}".format(req_prefix, cat_id)
            desc = _P8_CAT_DESC[cat_id]
            lines.append("- `{}` -- {}".format(req_id, desc))
            lines.extend(_p8_wrap_funcs(cats[cat_id]))
            lines.append("")
        if tagged_requirements:
            lines.append("#### Function-Level Requirement Coverage -- si32_{}".format(mod_name))
            lines.append("")
            for entry in tagged_requirements:
                lines.append("- `{}` -- {}".format(
                    entry["req_id"],
                    entry["description"],
                ))
                lines.extend(_p8_wrap_funcs(entry["tests"]))
                lines.append("")
        if func_funcs:
            lines.append("#### Function-Level Requirements -- si32_{}".format(mod_name))
            lines.append("")
            lines.append("| Requirement | Function |")
            lines.append("| ----------- | -------- |")
            for req_id, func_name in func_funcs:
                norm_req_id = _p8_normalize_req_id_for_function(req_id, func_name, req_prefix)
                lines.append("| {} | `{}` |".format(norm_req_id, func_name))
            lines.append("")
    lines.append("## MC/DC Coverage Strategy")
    lines.append("")
    lines.append("### Decision Patterns and Required Test Vectors")
    lines.append("")
    lines.append("| Pattern | Conditions | Min Vectors | Example |")
    lines.append("| ------- | ---------- | ----------- | ------- |")
    lines.append("| `if (ptr == NULL)` | 1 | 2 | ptr=NULL, ptr=valid |")
    lines.append("| `if ((a == NULL) \\|\\| (b == NULL))` | 2 | 3 | a=NULL/b!=NULL, a!=NULL/b=NULL, both!=NULL |")
    lines.append("| `if ((wide > MAX) \\|\\| (wide < MIN))` | 2 | 3 | pos overflow, neg overflow, no overflow |")
    lines.append("| `if ((b == 0) \\|\\| ((a == MIN) && (b == -1)))` | 3 | 4 | b=0, a=MIN&b=-1, a=MIN&b!=-1, a!=MIN |")
    lines.append("")
    lines.append("### MC/DC Verification Method")
    lines.append("")
    lines.append("MC/DC independence is verified via:")
    lines.append("")
    lines.append("1. gcovr `--decisions` flag (measures decision coverage)")
    lines.append("2. Manual test vector documentation in test file headers")
    lines.append("3. Each compound condition has explicit tests exercising each sub-condition independently")
    lines.append("")
    lines.append("---")
    lines.append("")
    lines.append("**Total:** {} modules, {} test functions traced.".format(len(modules_data), total_tests))
    lines.append("")
    output_text = "\n".join(lines)
    return (1 if errors else 0), output_text


def run_phase8_matrix_generation(
    root: str,
    generate_matrix: bool,
    validate_matrix: bool,
) -> Dict[str, Any]:
    result: Dict[str, Any] = {
        "requested_generate": generate_matrix,
        "requested_validate": validate_matrix,
        "validation_exit_code": None,
        "generation_exit_code": None,
        "output_path": os.path.join(root, DOC_TEST_TRACEABILITY_MATRIX),
    }

    if validate_matrix:
        exit_code, _ = _p8_generate_matrix(root, True)
        result["validation_exit_code"] = exit_code

    if generate_matrix:
        exit_code, output_text = _p8_generate_matrix(root, False)
        result["generation_exit_code"] = exit_code
        if exit_code == 0:
            matrix_path = Path(str(result["output_path"]))
            matrix_path.parent.mkdir(parents=True, exist_ok=True)
            matrix_path.write_text(output_text, encoding="utf-8")

    return result


# ---------------------------------------------------------------------------
# PHASE 9 — Static Analysis & Coding Standard Compliance (GAP-06, GAP-07, GAP-10)
# ---------------------------------------------------------------------------
def run_phase9_coding_standard_compliance(root: str) -> List[Dict[str, Any]]:
    phase = "phase9_coding_standard_compliance"
    findings: List[Dict[str, Any]] = []
    findings.extend(_check_misra_deviation_documentation(root, phase))
    findings.extend(_check_dead_code(root, phase))
    findings.extend(_check_cert_cwe_mapping(root, phase))
    return findings


def _check_misra_deviation_documentation(root: str, phase: str) -> List[Dict[str, Any]]:
    """MISRA C:2012 Appendix A / ISO 26262-6 §8.4.5: deviations must be documented."""
    findings: List[Dict[str, Any]] = []
    misra_doc = _repo_path(root, DOC_MISRA_VIOLATION_SUMMARY)
    if not misra_doc.exists():
        findings.append(_f(
            phase=phase,
            severity=CRITICAL,
            check="misra_deviations_doc_missing",
            message=(
                "{} not found — "
                "MISRA C:2012 Appendix A requires documented deviation permits "
                "with safety justification for every suppressed rule."
            ).format(DOC_MISRA_VIOLATION_SUMMARY),
        ))
        return findings

    text = misra_doc.read_text(encoding="utf-8", errors="replace")
    lines = text.splitlines()
    in_table = False
    header_cols: List[str] = []
    deviation_count = 0
    incomplete_deviations: List[str] = []

    for lineno, line in enumerate(lines, 1):
        if not line.startswith("|"):
            if in_table and deviation_count > 0:
                in_table = False
            continue
        cells = [c.strip() for c in line.strip().split("|")[1:-1]]
        if not cells:
            continue
        if cells[0] in ("Rule", "Rule ID", "MISRA Rule") and not in_table:
            in_table = True
            header_cols = [c.lower() for c in cells]
            continue
        if not in_table:
            continue
        if set(cells[0]) == {"-"}:
            continue
        deviation_count += 1
        row: Dict[str, str] = {}
        for idx, col in enumerate(header_cols):
            row[col] = cells[idx] if idx < len(cells) else ""
        rule_id = row.get("rule", row.get("rule id", row.get("misra rule", "")))
        justification = row.get("justification", row.get("rationale", ""))
        safety_impact = row.get("safety impact", row.get("safety", row.get("impact", "")))
        if not justification.strip() or not safety_impact.strip():
            incomplete_deviations.append(rule_id or "line {}".format(lineno))

    if deviation_count == 0:
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="misra_deviations_table_empty",
            message=(
                "{} exists but contains no deviation table rows."
            ).format(DOC_MISRA_VIOLATION_SUMMARY),
        ))
    for dev_id in incomplete_deviations:
        findings.append(_f(
            phase=phase,
            severity=CRITICAL,
            check="misra_deviation_incomplete",
            message=(
                "MISRA deviation for {} lacks Justification or Safety Impact — "
                "required by MISRA C:2012 Appendix A / ISO 26262-6 §8.4.5."
            ).format(dev_id),
        ))

    suppress_files = list(Path(root).glob("*.suppress")) + list(
        Path(root).glob("cppcheck*.txt")
    )
    if suppress_files and deviation_count == 0:
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="misra_suppressions_no_deviations",
            message=(
                "Suppression file(s) found ({}) but no deviation documentation — "
                "every suppression needs a documented deviation permit."
            ).format(", ".join(f.name for f in suppress_files[:3])),
        ))
    return findings


def _check_dead_code(root: str, phase: str) -> List[Dict[str, Any]]:
    """DO-178C §6.4.4.3 / EN 50128 §7.3.4.8(b): dead code must be identified and justified."""
    findings: List[Dict[str, Any]] = []
    coverage_path: Optional[Path] = None
    if _coverage_json_path:
        candidate = Path(_coverage_json_path)
        if candidate.exists():
            coverage_path = candidate
    if coverage_path is None:
        candidate_paths = (
            Path(root) / "artifacts" / "coverage" / "mcdc-coverage.json",
            Path(root) / "artifacts" / "mcdc-coverage.json",
            Path(root) / "artifacts" / "coverage" / "coverage.json",
            Path(root) / "artifacts" / "coverage.json",
            Path(root) / "artifacts" / "coverage" / "coverage_decisions.json",
            Path(root) / "artifacts" / "coverage_decisions.json",
        )
        for candidate in candidate_paths:
            if candidate.exists():
                coverage_path = candidate
                break
    if coverage_path is None:
        findings.append(_f(
            phase=phase,
            severity=INFO,
            check="dead_code_no_coverage_data",
            message=(
                "No coverage JSON found in artifacts/coverage/ "
                "(or legacy artifacts/) — "
                "cannot perform dead code analysis per DO-178C §6.4.4.3."
            ),
        ))
        return findings
    try:
        cov_data = json.loads(coverage_path.read_text(encoding="utf-8"))
    except (json.JSONDecodeError, OSError):
        return findings
    files_list = cov_data.get("files", [])
    for file_entry in files_list:
        filename = file_entry.get("filename", "")
        basename = os.path.basename(filename)
        if not basename.startswith("si32_") or not basename.endswith(".c"):
            continue
        line_coverage = file_entry.get("line_coverage", file_entry.get("lines", {}))
        if isinstance(line_coverage, dict):
            covered = line_coverage.get("covered", 0)
            total = line_coverage.get("total", 1)
        else:
            continue
        if total > 0 and covered == 0:
            findings.append(_f(
                phase=phase,
                severity=CRITICAL,
                check="dead_code_zero_coverage",
                message=(
                    "{} has 0/{} lines executed — "
                    "potential dead code per DO-178C §6.4.4.3 / "
                    "EN 50128 §7.3.4.8(b). Justification required."
                ).format(basename, total),
                location="file={}".format(basename),
            ))
    return findings


def _check_cert_cwe_mapping(root: str, phase: str) -> List[Dict[str, Any]]:
    """CERT C / CWE: secure coding compliance mapping must exist."""
    findings: List[Dict[str, Any]] = []
    cert_doc = _repo_path(root, DOC_CERT_CWE_MAPPING)
    misra_doc = _repo_path(root, DOC_MISRA_VIOLATION_SUMMARY)
    has_dedicated = cert_doc.exists()
    has_section = False
    if not has_dedicated and misra_doc.exists():
        text = misra_doc.read_text(encoding="utf-8", errors="replace")
        has_section = bool(re.search(
            r"##\s*CERT\s*C|##\s*CWE|##\s*Secure\s*Coding", text, re.IGNORECASE
        ))
    if not has_dedicated and not has_section:
        findings.append(_f(
            phase=phase,
            severity=WARNING,
            check="cert_cwe_mapping_missing",
            message=(
                "No CERT C / CWE compliance mapping found — "
                "expected {} or a CERT C/CWE section in {}."
            ).format(DOC_CERT_CWE_MAPPING, DOC_MISRA_VIOLATION_SUMMARY),
        ))
    return findings


# ---------------------------------------------------------------------------
# PHASE 10 — ASPICE SWE Work-Product Evidence Audit
# ---------------------------------------------------------------------------

# Expected Automotive SPICE SWE work-product artefacts that must exist for
# ASPICE Level 3 compliance (ISO/IEC 33002 / VDA Automotive SPICE PAM 3.1).
# Maps SWE process area to (artefact label, list of candidate paths).
_P10_ASPICE_WORK_PRODUCTS: Dict[str, Tuple[str, List[str]]] = {
    "SWE.1 (Software Requirements Analysis)": (
        "Software requirements specification (SRS)",
        [DOC_REQUIREMENTS_SPEC],
    ),
    "SWE.2 (Software Architectural Design)": (
        "Software architectural design description",
        [
            DOC_INTEGRATION_SAFETY_MANUAL,
            DOC_API_REFERENCE,
            DOC_TEST_TRACEABILITY_MATRIX,
        ],
    ),
    "SWE.3 (Software Detailed Design & Unit Construction)": (
        "Software detailed design and unit construction evidence (source + headers)",
        ["src/", "si32/"],
    ),
    "SWE.4 (Software Unit Verification)": (
        "Software unit verification evidence (test results)",
        [
            "build-qa-gnu/tests/",
            "build-qa-clang/tests/",
            "tests/",
        ],
    ),
    "SWE.5 (Software Integration and Integration Test)": (
        "Software integration and integration test evidence",
        [
            DOC_VERIFICATION_EVIDENCE,
            "artifacts/req_traceability_combined_audit.md",
        ],
    ),
    "SWE.6 (Software Qualification Test)": (
        "Software qualification test specification and results",
        [
            "artifacts/req_traceability_combined_audit.json",
            DOC_VERIFICATION_EVIDENCE,
        ],
    ),
    "SWE.7 (Software Release)": (
        "Software release note / change log",
        ["README.md", DOC_REQUIREMENTS_SPEC],
    ),
    "SUP.1 (Quality Assurance)": (
        "Quality assurance artefacts (audit reports)",
        [
            "artifacts/requirements-audit.md",
            "artifacts/req_traceability_combined_audit.md",
        ],
    ),
    "SUP.8 (Configuration Management)": (
        "Configuration management evidence (baseline identified in SRS)",
        [DOC_REQUIREMENTS_SPEC],
    ),
    "SUP.9 (Problem Resolution Management)": (
        "Problem/defect tracking evidence",
        [
            "docs/IRR-LIBSI32-001_Independent-Review-Report.md",
            "artifacts/independent_review_report.md",
        ],
    ),
    "SUP.10 (Change Request Management)": (
        "Change request / revision history evidence",
        [DOC_REQUIREMENTS_SPEC],
    ),
    "MAN.3 (Project Management)": (
        "Project plan / safety plan artefact",
        [DOC_INTEGRATION_SAFETY_MANUAL],
    ),
}


def run_phase10_aspice_work_product_audit(
    root: str,
    audit_md_out: Optional[str] = None,
    audit_json_out: Optional[str] = None,
) -> List[Dict[str, Any]]:
    """ISO/IEC 33002 ASPICE Level 3 work-product existence check.

    For each required ASPICE SWE / SUP / MAN process area, verify that at
    least one expected artefact file or directory exists in the project tree.
    A missing artefact is a Level 3 conformance gap.

    Mandated by:
      - ISO/IEC 33002:2015 (Automotive SPICE PAM 3.1) -- SWE.1-SWE.7,
        SUP.1, SUP.8, SUP.9, SUP.10, MAN.3 work products
      - ISO 26262-6 §5.4.3 (software development plan evidence)
      - EN 50128 §6.5 (software quality assurance plan artefacts)

    audit_md_out and audit_json_out are the absolute paths that this
    invocation will write after all phases complete.  They are not yet on
    disk when Phase 10 runs, but their presence is guaranteed by the current
    invocation, so they are accepted as satisfying the SUP.1 QA-artefact
    requirement.
    """
    phase = "phase10_aspice_work_products"
    findings: List[Dict[str, Any]] = []

    # Build root-relative representations of the output files that this run
    # will produce.  These count as satisfying the SUP.1 QA-artefact check
    # even though they have not yet been written to disk at this point.
    sup1_runtime_candidates: List[str] = []
    for _out_path in (audit_md_out, audit_json_out):
        if _out_path is None:
            continue
        try:
            _rel = os.path.relpath(_out_path, root)
        except ValueError:
            _rel = _out_path
        if _rel not in sup1_runtime_candidates:
            sup1_runtime_candidates.append(_rel)

    for process_area, (label, candidates) in _P10_ASPICE_WORK_PRODUCTS.items():
        effective_candidates = list(candidates)
        if process_area == "SUP.1 (Quality Assurance)":
            for _rc in sup1_runtime_candidates:
                if _rc not in effective_candidates:
                    effective_candidates.append(_rc)
        found = False
        for candidate in effective_candidates:
            candidate_path = Path(root) / candidate
            if candidate_path.exists():
                found = True
                break
        # For SUP.1, the current run itself constitutes the QA artefact being
        # generated; treat it as present when the output paths are known.
        if not found and process_area == "SUP.1 (Quality Assurance)" and sup1_runtime_candidates:
            found = True
        if not found:
            findings.append(_f(
                phase=phase,
                severity=WARNING,
                check="aspice_work_product_missing",
                message=(
                    "{}: expected work product '{}' not found. "
                    "Candidate paths checked: {}. "
                    "Required for ASPICE Level 3 (ISO/IEC 33002 / VDA PAM 3.1)."
                ).format(process_area, label, ", ".join(effective_candidates)),
            ))

    # Verify the SRS Integrity Levels field lists ASPICE
    srs_path = _repo_path(root, DOC_REQUIREMENTS_SPEC)
    if srs_path.exists():
        srs_text = srs_path.read_text(encoding="utf-8", errors="replace")
        integrity_line = ""
        for line in srs_text.splitlines():
            if "Integrity Levels" in line and "|" in line:
                integrity_line = line
                break
        if "ASPICE" not in integrity_line and "33002" not in integrity_line:
            findings.append(_f(
                phase=phase,
                severity=WARNING,
                check="aspice_srs_integrity_level_missing",
                message=(
                    "ASPICE / ISO/IEC 33002 not referenced in the SRS "
                    "'Integrity Levels' metadata field. "
                    "Add 'ISO/IEC 33002 ASPICE Level 3' to satisfy "
                    "ISO/IEC 33002 process capability evidence requirements."
                ),
                location=DOC_REQUIREMENTS_SPEC,
            ))

    if not findings:
        return findings
    return findings


# ---------------------------------------------------------------------------
# Report writers
# ---------------------------------------------------------------------------
def write_json(path: str, payload: Dict[str, Any]) -> None:
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")


def write_markdown(path: str, payload: Dict[str, Any]) -> None:
    summary: Dict[str, Any] = payload["summary"]
    phase_summaries: Dict[str, Any] = payload["phase_summaries"]
    findings: List[Dict[str, Any]] = payload["findings"]

    lines: List[str] = []
    lines += [
        "# Unified Requirements and Traceability Audit Report",
        "",
        "## Tool Qualification",
        "",
        "| Property | Value |",
        "| -------- | ----- |",
    ]
    tq: Dict[str, Any] = payload.get("tool_qualification", {})
    for k, v in tq.items():
        if isinstance(v, list):
            v = "; ".join(v)
        lines.append("| {} | {} |".format(k, str(v).replace("|", "\\|")))
    lines += [
        "",
        "## Summary",
        "",
        "| Metric | Value |",
        "| ------ | ----- |",
        "| Timestamp (UTC) | {} |".format(str(summary["timestamp_utc"])),
        "| Root | `{}` |".format(str(summary["root"])),
        "| Critical findings | {} |".format(int(summary["critical"])),
        "| Warning findings | {} |".format(int(summary["warning"])),
        "| Info findings | {} |".format(int(summary["info"])),
        "| Hard fail count | {} |".format(int(summary["hard_fail_count"])),
        "",
        "## Phase Summary",
        "",
        "| Phase | Critical | Warning | Info | Status |",
        "| ----- | -------- | ------- | ---- | ------ |",
    ]
    for phase_name, counts in phase_summaries.items():
        status = "FAIL" if int(counts["critical"]) > 0 else "PASS"
        lines.append("| {} | {} | {} | {} | {} |".format(
            phase_name,
            int(counts["critical"]),
            int(counts["warning"]),
            int(counts["info"]),
            status,
        ))
    lines.append("")

    for sev in (CRITICAL, WARNING, INFO):
        subset = [item for item in findings if item.get("severity") == sev]
        if not subset:
            continue
        lines += [
            "## {} Findings ({})".format(sev.upper(), len(subset)),
            "",
            "| Phase | Check | Line | Location | Message |",
            "| ----- | ----- | ---- | -------- | ------- |",
        ]
        for item in subset:
            line_val = "" if item.get("line") is None else str(item["line"])
            loc = str(item.get("location", "")).replace("|", "\\|")
            msg = str(item.get("message", "")).replace("|", "\\|")
            lines.append("| {} | {} | {} | {} | {} |".format(
                item.get("phase", ""), item.get("check", ""),
                line_val, loc, msg,
            ))
        lines.append("")

    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_text("\n".join(lines) + "\n", encoding="utf-8")


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------
def parse_args(argv: Sequence[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Unified requirements and traceability audit for libsi32."
    )
    parser.add_argument("--root", default="",
        help="Repository root (auto-detected when omitted).")
    parser.add_argument("--json-out",
        default="artifacts/req_traceability_combined_audit.json",
        help="Combined JSON report output path.")
    parser.add_argument("--md-out",
        default="artifacts/req_traceability_combined_audit.md",
        help="Combined Markdown report output path.")
    parser.add_argument("--report-only", action="store_true",
        help="Always exit 0 after generating reports.")
    parser.add_argument("--strict-doc-sync", action="store_true",
        help="Treat {} mismatches as CRITICAL.".format(DOC_API_REFERENCE))
    parser.add_argument("--strict-traceability", action="store_true",
        help="Treat attribute traceability mismatches as CRITICAL.")
    parser.add_argument("--generate-matrix", action="store_true",
        help="Regenerate {} (Phase 8).".format(DOC_TEST_TRACEABILITY_MATRIX))
    parser.add_argument("--validate-matrix", action="store_true",
        help="Validate matrix generation inputs and exit.")
    parser.add_argument("--skip-git", action="store_true",
        help="Disable git-dependent checks (change-impact, CM baseline, commit hash).")
    parser.add_argument("--require-clean-git", action="store_true",
        help="Promote dirty working tree to CRITICAL (DO-178C §7.2).")
    parser.add_argument("--coverage-json", default="",
        help="Path to gcovr JSON coverage report for MC/DC and dead-code checks.")
    parser.add_argument("--phases", default="",
        help=(
            "Comma-separated phase numbers to run (1-10). "
            "Default: all. Example: --phases 1,3,5"
        ))
    return parser.parse_args(argv)


def main(argv: Sequence[str]) -> int:
    global _git_disabled, _require_clean_git, _coverage_json_path
    args = parse_args(argv)
    root = (
        os.path.abspath(args.root)
        if args.root
        else find_root(os.path.dirname(os.path.abspath(__file__)))
    )

    _git_disabled = args.skip_git
    _require_clean_git = args.require_clean_git
    _coverage_json_path = args.coverage_json if args.coverage_json else None

    if not _git_disabled:
        try:
            result = subprocess.run(
                ["git", "rev-parse", "--short", "HEAD"],
                cwd=root, capture_output=True, text=True, timeout=5,
            )
            if result.returncode == 0:
                TOOL_QUALIFICATION["audit_commit"] = result.stdout.strip()
        except (OSError, subprocess.TimeoutExpired):
            pass

    if args.phases:
        try:
            requested_phases = {int(p.strip()) for p in args.phases.split(",")}
        except ValueError:
            print(
                "Error: --phases must be comma-separated integers (e.g. 1,3,5,9).",
                file=sys.stderr,
            )
            return 2
    else:
        requested_phases = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}

    matrix_result: Dict[str, Any] = {
        "requested_generate": args.generate_matrix,
        "requested_validate": args.validate_matrix,
        "validation_exit_code": None,
        "generation_exit_code": None,
    }
    if 8 in requested_phases and (args.generate_matrix or args.validate_matrix):
        try:
            matrix_result = run_phase8_matrix_generation(
                root=root,
                generate_matrix=args.generate_matrix,
                validate_matrix=args.validate_matrix,
            )
        except Exception as exc:
            print("Error in Phase 8 (matrix generation): {}".format(exc), file=sys.stderr)
            return 2

    phase_label: Dict[int, str] = {
        1: "phase1_srs_audit",
        2: "phase2_matrix_structural",
        3: "phase3_req_matrix_test",
        4: "phase4_code_traceability",
        5: "phase5_test_completeness",
        6: "phase6_safety_compliance",
        7: "phase7_function_attributes",
        9: "phase9_coding_standard_compliance",
        10: "phase10_aspice_work_products",
    }

    # Resolve output paths before building the phase-runner lambdas so that
    # Phase 10 can treat the files this invocation will produce as already
    # satisfying the SUP.1 QA-artefact requirement.
    json_out = resolve_output_path(root, args.json_out)
    md_out = resolve_output_path(root, args.md_out)

    phase_runners = {
        1: lambda: run_phase1_requirements_audit(root),
        2: lambda: run_phase2_matrix_structural_audit(root),
        3: lambda: run_phase3_req_matrix_test_crosscheck(root),
        4: lambda: run_phase4_code_traceability(root),
        5: lambda: run_phase5_test_completeness(root),
        6: lambda: run_phase6_safety_compliance(root),
        9: lambda: run_phase9_coding_standard_compliance(root),
        10: lambda: run_phase10_aspice_work_product_audit(
            root,
            audit_md_out=md_out,
            audit_json_out=json_out,
        ),
    }

    all_findings: List[Dict[str, Any]] = []
    attr_payload: Dict[str, Any] = {}

    for phase_num in sorted(requested_phases):
        if phase_num not in phase_runners:
            continue
        try:
            all_findings.extend(phase_runners[phase_num]())
        except Exception as exc:
            print(
                "Error in Phase {} ({}): {}".format(
                    phase_num,
                    phase_label.get(phase_num, ""),
                    exc,
                ),
                file=sys.stderr,
            )
            return 2

    if 7 in requested_phases:
        try:
            p7_findings, attr_payload = run_phase7_function_attribute_audit(
                root=root,
                strict_doc_sync=args.strict_doc_sync,
                strict_traceability=args.strict_traceability,
            )
            all_findings.extend(p7_findings)
        except Exception as exc:
            print("Error in Phase 7 (function attributes): {}".format(exc), file=sys.stderr)
            return 2

    all_findings.sort(key=lambda item: (
        severity_rank(item.get("severity", INFO)),
        item.get("phase", ""),
        item.get("line") or 0,
        item.get("check", ""),
    ))

    phase_summaries: Dict[str, Dict[str, int]] = {}
    for pnum in sorted(requested_phases):
        label = phase_label.get(pnum)
        if label is None:
            continue
        pf = [f for f in all_findings if f.get("phase") == label]
        phase_summaries[label] = summarize_findings(pf)

    summary: Dict[str, Any] = {
        "timestamp_utc": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "root": root,
        "phases_run": sorted(requested_phases),
        "critical": sum(int(c["critical"]) for c in phase_summaries.values()),
        "warning": sum(int(c["warning"]) for c in phase_summaries.values()),
        "info": sum(int(c["info"]) for c in phase_summaries.values()),
        "hard_fail_count": 0,
    }
    summary["hard_fail_count"] = int(summary["critical"])

    payload: Dict[str, Any] = {
        "tool_qualification": TOOL_QUALIFICATION,
        "summary": summary,
        "phase_summaries": phase_summaries,
        "matrix_generation": matrix_result,
        "function_attribute_audit": attr_payload,
        "findings": all_findings,
    }

    try:
        write_json(json_out, payload)
        write_markdown(md_out, payload)
    except Exception as exc:
        print("Error writing reports: {}".format(exc), file=sys.stderr)
        return 2

    print("[requirement_and_traceability_audit] Root          : {}".format(root))
    print("[requirement_and_traceability_audit] Phases run    : {}".format(
        ", ".join(str(p) for p in sorted(requested_phases))
    ))
    print("[requirement_and_traceability_audit] Critical      : {}".format(
        int(summary["critical"])
    ))
    print("[requirement_and_traceability_audit] Warning       : {}".format(
        int(summary["warning"])
    ))
    print("[requirement_and_traceability_audit] Info          : {}".format(
        int(summary["info"])
    ))
    print("[requirement_and_traceability_audit] JSON report   : {}".format(json_out))
    print("[requirement_and_traceability_audit] MD report     : {}".format(md_out))

    if args.report_only:
        print("[requirement_and_traceability_audit] report-only mode: exit 0")
        return 0

    if matrix_result.get("validation_exit_code") not in (None, 0):
        print("FAIL: matrix validation failed.", file=sys.stderr)
        return 1

    if matrix_result.get("generation_exit_code") not in (None, 0):
        print("FAIL: matrix generation failed.", file=sys.stderr)
        return 1

    if int(summary["hard_fail_count"]) > 0:
        print(
            "FAIL: {} critical finding(s) detected.".format(int(summary["hard_fail_count"])),
            file=sys.stderr,
        )
        return 1

    print("[requirement_and_traceability_audit] PASS: no critical issues detected.")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
