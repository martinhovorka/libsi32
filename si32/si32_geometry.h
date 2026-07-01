// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_geometry.h
 * @brief Integer 2-D geometry: point-in-polygon, polygon area, rectangle intersection, and convex hull.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Integer two-dimensional computational geometry for collision
 * detection, spatial queries, and map computations.  This header
 * provides operations to:
 *
 *  - test segment-segment intersection and compute line intersection
 *    points in Q16;
 *  - perform point-in-polygon (ray-casting) and point-in-convex-polygon
 *    tests;
 *  - compute polygon area (shoelace), centroid, and winding direction;
 *  - compute axis-aligned bounding boxes, rectangle intersection, and
 *    rectangle union;
 *  - project points onto line segments and infinite lines;
 *  - compute squared point-to-segment and circumradius distances;
 *  - test polygon convexity and point-on-segment containment;
 *  - compute polyline length and triangle signed area;
 *  - clip line segments to rectangles (Cohen-Sutherland);
 *  - test point-in-rectangle and point-in-ellipse (Q16).
 *
 * Coordinates are plain integers; Q16 is used only where sub-unit
 * precision is required (projections, centroids).
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_GEOMETRY_H
#define SI32_GEOMETRY_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup geometry Computational Geometry
 *  @brief Integer-safe planar geometry helpers for intersections and polygons.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_linalg.h
 *  @see si32_angle.h
 *  @see si32_graphics.h  Integer graphics primitives: line drawing, clipping, colour blending, and Z-buffer.
 *  @see si32_nav.h  Navigation helpers: bearing, distance approximation, and waypoint sequencing.
 *  @see si32_space.h  3-D integer geometry: vector arithmetic, cross product, and coordinate transforms.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                          | Effect                          | Detection                                   | Mitigation                         |
 *  |---------------------------------------|---------------------------------|---------------------------------------------|------------------------------------|
 *  | Cross-product overflow                | Incorrect winding/area sign     | 64-bit widening for cross product           | Return SI32_ERROR_OVERFLOW         |
 *  | Degenerate polygon (collinear points) | Zero area or undefined inside   | Vertex count and collinearity check         | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | NULL pointer passed                   | No geometry result computed     | NULL check at entry                         | Return SI32_ERROR_NULL_POINTER     |
 *  | Integer coordinate quantization       | Point on boundary misclassified | Boundary treated as inclusive by convention | Document boundary inclusion rules  |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *  - CHAR_BIT == 8; si32_t is exactly 32 bits. Required for Q16 fixed-point scaling and polygon centroid arithmetic.
 *  - Compiler provides si32_i64_t (64-bit signed integer) for widening operations. Required by polygon_area2_f, triangle_area2_f, rect_area_f, segment_intersection_point_q16_f, and circumradius_sq_f.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Test whether two line segments intersect.
 *
 * Computes four cross products of segment endpoints. Segments intersect
 * if and only if the endpoints of each segment straddle the line defined
 * by the other (cross products have opposite signs).
 *
 * @param[in]  a0     First endpoint of segment A.
 * @param[in]  a1     Second endpoint of segment A.
 * @param[in]  b0     First endpoint of segment B.
 * @param[in]  b1     Second endpoint of segment B.
 * @param[out] result Pointer to store the boolean result.
 * @warning Collinear or touching segments return SI32_FALSE.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{GEO_001}
 */
si32_error_t si32_geo_segment_intersect_f(const si32_vec2_t a0, const si32_vec2_t a1, const si32_vec2_t b0,
                                          const si32_vec2_t b1, si32_bool_t* const result);

/**
 * @brief Compute the intersection point of two infinite lines through AB and CD (Q16 result).
 *
 * Solves the parametric line equations via cross-product ratios and
 * returns the intersection point in Q16 fixed-point coordinates.
 *
 * @param[in]  a0         First endpoint of segment A.
 * @param[in]  a1         Second endpoint of segment A.
 * @param[in]  b0         First endpoint of segment B.
 * @param[in]  b1         Second endpoint of segment B.
 * @param[out] result_q16 Pointer to store the intersection point in Q16 fixed-point (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (parallel/no intersection).
 * @post On success, *result_q16 contains the line intersection point in Q16.
 * @post On any error return, *result_q16 is unchanged.
 * @req{GEO_002}
 */
si32_error_t si32_geo_segment_intersection_point_q16_f(const si32_vec2_t a0, const si32_vec2_t a1, const si32_vec2_t b0,
                                                       const si32_vec2_t b1, si32_vec2_t* const result_q16);

/**
 * @brief Test whether a point lies inside a simple polygon (ray-casting).
 *
 * Casts a horizontal ray from the query point and counts edge crossings.
 * An odd crossing count indicates the point is inside.
 *
 * @param[in]  vertices Array of polygon vertices (simple, non-self-intersecting).
 * @param[in]  count    Number of vertices.
 * @param[in]  point    Query point.
 * @param[out] result   Pointer to store the boolean result (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @pre Polygon must be simple (non-self-intersecting). (not validated by the function; self-intersecting input may yield incorrect results)
 * @warning Points on edges may return either SI32_TRUE or SI32_FALSE.
 * @note Complexity: O(count) ray-casting scan over polygon edges.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 3).
 * @post On success, *result is SI32_TRUE or SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{GEO_003}
 */
si32_error_t si32_geo_point_in_polygon_f(const si32_vec2_t* const vertices, const si32_t count, const si32_vec2_t point,
                                         si32_bool_t* const result);

/**
 * @brief Compute twice the signed area of a simple polygon (shoelace formula).
 *
 * Accumulates cross products of consecutive vertex pairs using the
 * shoelace formula with a 64-bit intermediate sum.
 *
 * @param[in]  vertices Array of polygon vertices in order.
 * @param[in]  count    Number of vertices.
 * @param[out] result   Pointer to store 2x signed area (positive = CCW) (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Returns signed 2x area: positive for CCW winding, negative for CW.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE (count < 3),
 *         or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(n) where n is the number of polygon vertices.
 * @post On success, *result contains twice the signed polygon area.
 * @post On any error return, *result is unchanged.
 * @req{GEO_004}
 */
si32_error_t si32_geo_polygon_area2_f(const si32_vec2_t* const vertices, const si32_t count, si32_t* const result);

/**
 * @brief Compute the intersection rectangle of two axis-aligned rectangles.
 *
 * Computes the AABB intersection: result origin = max(a_min, b_min),
 * result corner = min(a_max, b_max), with width and height clamped to
 * zero when no overlap exists.
 *
 * @param[in]  ax  X-origin of rectangle A.
 * @param[in]  ay  Y-origin of rectangle A.
 * @param[in]  aw  Width of rectangle A.
 * @param[in]  ah  Height of rectangle A.
 * @param[in]  bx  X-origin of rectangle B.
 * @param[in]  by  Y-origin of rectangle B.
 * @param[in]  bw  Width of rectangle B.
 * @param[in]  bh  Height of rectangle B.
 * @param[out] rx  Pointer to store result X-origin.
 * @param[out] ry  Pointer to store result Y-origin.
 * @param[out] rw  Pointer to store result width (0 if no overlap).
 * @param[out] rh  Pointer to store result height (0 if no overlap).
 * @note Non-overlapping rectangles produce a result with zero width or height.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *rx, *ry, *rw, *rh contain the intersection rectangle.
 * @post On any error return, *rx, *ry, *rw, *rh are unchanged.
 * @req{GEO_005}
 */
si32_error_t si32_geo_rect_intersect_f(const si32_t ax, const si32_t ay, const si32_t aw, const si32_t ah,
                                       const si32_t bx, const si32_t by, const si32_t bw, const si32_t bh,
                                       si32_t* const rx, si32_t* const ry, si32_t* const rw, si32_t* const rh);

/**
 * @brief Compute the bounding box (union) of two axis-aligned rectangles.
 *
 * Computes the AABB union: result origin = min(a_min, b_min), result
 * corner = max(a_max, b_max).
 *
 * @param[in]  ax  X-origin of rectangle A.
 * @param[in]  ay  Y-origin of rectangle A.
 * @param[in]  aw  Width of rectangle A.
 * @param[in]  ah  Height of rectangle A.
 * @param[in]  bx  X-origin of rectangle B.
 * @param[in]  by  Y-origin of rectangle B.
 * @param[in]  bw  Width of rectangle B.
 * @param[in]  bh  Height of rectangle B.
 * @param[out] rx  Pointer to store result X-origin.
 * @param[out] ry  Pointer to store result Y-origin.
 * @param[out] rw  Pointer to store result width.
 * @param[out] rh  Pointer to store result height.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *rx, *ry, *rw, *rh contain the bounding-box union.
 * @post On any error return, *rx, *ry, *rw, *rh are unchanged.
 * @req{GEO_006}
 */
si32_error_t si32_geo_aabb_union_f(const si32_t ax, const si32_t ay, const si32_t aw, const si32_t ah, const si32_t bx,
                                   const si32_t by, const si32_t bw, const si32_t bh, si32_t* const rx,
                                   si32_t* const ry, si32_t* const rw, si32_t* const rh);

/**
 * @brief Project a point onto a line segment (Q16 result).
 *
 * Projects a point onto the closest position on a line segment,
 * returning the Q16 parametric coordinate along the segment.
 *
 * @param[in]  point      The point to project.
 * @param[in]  seg0       First endpoint of the segment.
 * @param[in]  seg1       Second endpoint of the segment.
 * @param[out] result_q16 Pointer to store the closest point on the segment (Q16) (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result_q16 contains the projected point in Q16.
 * @post On any error return, *result_q16 is unchanged.
 * @req{GEO_007}
 */
si32_error_t si32_geo_project_point_segment_q16_f(const si32_vec2_t point, const si32_vec2_t seg0,
                                                  const si32_vec2_t seg1, si32_vec2_t* const result_q16);

/**
 * @brief Compute the squared distance from a point to a line segment.
 *
 * Projects the query point onto the segment using a clamped parametric
 * coordinate, then computes the squared Euclidean distance from the
 * point to the projection.
 *
 * @param[in]  point  The query point.
 * @param[in]  seg0   First endpoint of the segment.
 * @param[in]  seg1   Second endpoint of the segment.
 * @param[out] result Pointer to store the squared distance (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Returns squared distance (no square root applied).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the squared point-to-segment distance.
 * @post On any error return, *result is unchanged.
 * @req{GEO_008}
 */
si32_error_t si32_geo_distance_point_segment_sq_f(const si32_vec2_t point, const si32_vec2_t seg0,
                                                  const si32_vec2_t seg1, si32_t* const result);

/**
 * @brief Test whether a polygon is convex.
 *
 * Iterates all consecutive vertex triples and computes cross products.
 * The polygon is convex if and only if all non-zero cross products share
 * the same sign.
 *
 * @param[in]  vertices Array of polygon vertices in order.
 * @param[in]  count    Number of vertices.
 * @param[out] result   Pointer to store the boolean result (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @pre Polygon must be simple (non-self-intersecting). (not validated by the function; self-intersecting input may yield incorrect results)
 * @note Collinear triples (cross product == 0) are skipped.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 3).
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @note Complexity: O(n) where n is the number of polygon vertices.
 * @req{GEO_009}
 */
si32_error_t si32_geo_is_convex_polygon_f(const si32_vec2_t* const vertices, const si32_t count,
                                          si32_bool_t* const result);

/**
 * @brief Determine the winding direction of a polygon.
 *
 * Delegates to si32_geo_polygon_area2_f and maps the sign of twice the
 * area to the winding direction.
 *
 * @param[in]  vertices Array of polygon vertices in order.
 * @param[in]  count    Number of vertices.
 * @param[out] result   Pointer to store the winding (SI32_SIGN_POSITIVE = CCW, SI32_SIGN_NEGATIVE = CW) (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Returns SI32_ERROR_DOMAIN (not SI32_ERROR_OVERFLOW) if the area
 *       computation overflows.
 * @note Complexity: O(count) via internal polygon area computation.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE (count < 3),
 *         SI32_ERROR_DOMAIN (area overflow or zero area).
 * @post On success, *result contains the polygon winding direction.
 * @post On any error return, *result is unchanged.
 * @req{GEO_010}
 */
si32_error_t si32_geo_polygon_winding_f(const si32_vec2_t* const vertices, const si32_t count,
                                        si32_sign_t* const result);

/**
 * @brief Compute polygon centroid in Q16 coordinates.
 *
 * Computes the weighted centroid via cross products of consecutive vertex
 * pairs, divided by 3 times the signed area. The result is in Q16
 * fixed-point coordinates.
 *
 * @param[in]  vertices     Polygon vertices in order.
 * @param[in]  count        Number of vertices.
 * @param[out] result_q16   Pointer to store centroid in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note count < 3 returns SI32_ERROR_OUT_OF_RANGE; zero-area polygon returns SI32_ERROR_DOMAIN.
 * @note Complexity: O(count) vertex scan.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE (count < 3),
 *         SI32_ERROR_DOMAIN (degenerate polygon with zero area).
 * @post On success, *result_q16 contains the polygon centroid in Q16.
 * @post On any error return, *result_q16 is unchanged.
 * @req{GEO_011}
 */
si32_error_t si32_geo_polygon_centroid_q16_f(const si32_vec2_t* const vertices, const si32_t count,
                                             si32_vec2_t* const result_q16);

/**
 * @brief Compute axis-aligned bounding box of a polygon.
 *
 * Scans all vertices to find minimum and maximum x and y coordinates.
 *
 * @param[in]  vertices  Polygon vertices.
 * @param[in]  count     Number of vertices.
 * @param[out] min_x     Pointer to store minimum x.
 * @param[out] min_y     Pointer to store minimum y.
 * @param[out] max_x     Pointer to store maximum x.
 * @param[out] max_y     Pointer to store maximum y.
 * @note Complexity: O(count) vertex scan.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 1).
 * @post On success, *min_x, *min_y, *max_x, *max_y bound all polygon vertices.
 * @post On any error return, output pointers are unchanged.
 * @req{GEO_012}
 */
si32_error_t si32_geo_polygon_bbox_f(const si32_vec2_t* const vertices, const si32_t count, si32_t* const min_x,
                                     si32_t* const min_y, si32_t* const max_x, si32_t* const max_y);

/**
 * @brief Compute intersection point of two infinite lines in Q16.
 *
 * Solves the parametric line equations via cross-product ratios in 64-bit
 * arithmetic. Returns SI32_ERROR_DOMAIN if the lines are parallel
 * (zero denominator).
 *
 * @param[in]  a0         First point on line A.
 * @param[in]  a1         Second point on line A.
 * @param[in]  b0         First point on line B.
 * @param[in]  b1         Second point on line B.
 * @param[out] result_q16 Pointer to store line intersection in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (parallel lines).
 * @post On success, *result_q16 contains the intersection point in Q16.
 * @post On any error return, *result_q16 is unchanged.
 * @req{GEO_013}
 */
si32_error_t si32_geo_line_intersection_q16_f(const si32_vec2_t a0, const si32_vec2_t a1, const si32_vec2_t b0,
                                              const si32_vec2_t b1, si32_vec2_t* const result_q16);

/**
 * @brief Test whether a point lies inside a convex polygon.
 *
 * Tests inclusion by computing cross products of the query point against
 * each edge. The point is inside if all cross products share the same sign
 * (consistent half-plane test).
 *
 * @param[in]  vertices  Convex polygon vertices.
 * @param[in]  count     Number of vertices.
 * @param[in]  point     Query point.
 * @param[out] result    Pointer to store inclusion decision (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @pre The polygon must be convex. (not validated by the function; non-convex input may produce incorrect results)
 * @note Complexity: O(count) half-plane tests.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 3).
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{GEO_014}
 */
si32_error_t si32_geo_convex_polygon_contains_f(const si32_vec2_t* const vertices, const si32_t count,
                                                const si32_vec2_t point, si32_bool_t* const result);

/**
 * @brief Project a point onto an infinite line in Q16 coordinates.
 *
 * Projects a point onto the closest position on an infinite line,
 * returning the Q16 parametric coordinate along the line.
 *
 * @param[in]  point       Query point.
 * @param[in]  line0       First point on the line.
 * @param[in]  line1       Second point on the line.
 * @param[out] result_q16  Pointer to store projected point in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Unlike segment projection, the parametric coordinate is not
 *       clamped and can exceed [0, 65536] for points beyond the segment.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result_q16 contains the projected point in Q16.
 * @post On any error return, *result_q16 is unchanged.
 * @req{GEO_015}
 */
si32_error_t si32_geo_project_point_line_q16_f(const si32_vec2_t point, const si32_vec2_t line0,
                                               const si32_vec2_t line1, si32_vec2_t* const result_q16);

/**
 * @brief Compute polyline length in Q16.
 *
 * Sums Euclidean segment lengths using integer square root (Babylonian
 * method) per segment. The accumulated total is returned in Q16.
 *
 * @param[in]  vertices     Polyline vertices.
 * @param[in]  count        Number of vertices.
 * @param[out] result_q16   Pointer to store total length in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Returns 0 if count < 2.
 * @note Complexity: O(count) per-segment summation.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result_q16 contains the total polyline length in Q16.
 * @post On any error return, *result_q16 is unchanged.
 * @req{GEO_016}
 */
si32_error_t si32_geo_polyline_length_q16_f(const si32_vec2_t* const vertices, const si32_t count,
                                            si32_t* const result_q16);

/**
 * @brief Test whether a point lies inside an axis-aligned rectangle.
 *
 * Returns SI32_TRUE when x >= rect_x && x < rect_x + rect_w
 * && y >= rect_y && y < rect_y + rect_h.
 *
 * @param[in] x   Rectangle origin x.
 * @param[in] y   Rectangle origin y.
 * @param[in] w   Rectangle width.
 * @param[in] h   Rectangle height.
 * @param[in] px  Point x.
 * @param[in] py  Point y.
 * @return SI32_TRUE if px >= x && px < x+w && py >= y && py < y+h, SI32_FALSE otherwise.
 * @req{GEO_017}
 */
SI32_ATTR_CONST si32_bool_t si32_geo_rect_contains_f(const si32_t x, const si32_t y, const si32_t w, const si32_t h,
                                                     const si32_t px, const si32_t py);

/**
 * @brief Clip a segment to an axis-aligned rectangle using Cohen-Sutherland.
 *
 * Iteratively clips the segment endpoints against the rectangle bounds
 * using 4-bit outcodes. Returns SI32_ERROR_DOMAIN if the segment lies
 * entirely outside the rectangle.
 *
 * @param[in]  p0     Segment start point.
 * @param[in]  p1     Segment end point.
 * @param[in]  xmin   Rectangle minimum x.
 * @param[in]  ymin   Rectangle minimum y.
 * @param[in]  xmax   Rectangle maximum x.
 * @param[in]  ymax   Rectangle maximum y.
 * @param[out] out0   Pointer to store clipped start point.
 * @param[out] out1   Pointer to store clipped end point.
 * @note Iteration is bounded to 8 passes; axis-aligned segments use a
 *       guard substitution to prevent division by zero.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (segment lies entirely outside the clipping rectangle).
 * @post On success, *out0 and *out1 contain the clipped segment endpoints.
 * @post On any error return, *out0 and *out1 are unchanged.
 * @req{GEO_018}
 */
si32_error_t si32_geo_clip_segment_cohen_sutherland_f(const si32_vec2_t p0, const si32_vec2_t p1, const si32_t xmin,
                                                      const si32_t ymin, const si32_t xmax, const si32_t ymax,
                                                      si32_vec2_t* const out0, si32_vec2_t* const out1);

/**
 * @brief Compute twice the signed area of a triangle.
 *
 * Returns 2 * Area using the cross-product formula:
 *   2A = (b.x - a.x)(c.y - a.y) - (b.y - a.y)(c.x - a.x)
 * The sign indicates orientation: positive = counter-clockwise,
 * negative = clockwise, zero = collinear.
 *
 * Intermediate arithmetic is 64-bit to prevent overflow; the final value is
 * clamped and returned as si32_t.
 *
 * @param[in]  a       First vertex.
 * @param[in]  b       Second vertex.
 * @param[in]  c       Third vertex.
 * @param[out] result  Pointer to store twice the signed triangle area (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains twice the signed triangle area.
 * @post On any error return, *result is unchanged.
 * @req{GEO_019}
 */
si32_error_t si32_geo_triangle_area2_f(const si32_vec2_t a, const si32_vec2_t b, const si32_vec2_t c,
                                       si32_t* const result);

/**
 * @brief Test whether a point lies on a line segment.
 *
 * Returns SI32_TRUE if point @p p is collinear with, and between, @p a and
 * @p b (inclusive of endpoints).  Uses the cross-product collinearity test
 * combined with an axis-aligned bounding-box test.
 *
 * @param[in] a  First segment endpoint.
 * @param[in] b  Second segment endpoint.
 * @param[in] p  Point to test.
 * @return SI32_TRUE if @p p lies on segment AB, SI32_FALSE otherwise.
 * @req{GEO_020}
 */
SI32_ATTR_CONST si32_bool_t si32_geo_point_on_segment_f(const si32_vec2_t a, const si32_vec2_t b, const si32_vec2_t p);

/**
 * @brief Test whether a point lies inside an axis-aligned ellipse (Q16).
 *
 * Returns SI32_TRUE if:
 *   (px - cx)^2 / rx^2 + (py - cy)^2 / ry^2 <= 1
 * where rx = @p rx_q16 / 65536 and ry = @p ry_q16 / 65536 (semi-axes).
 * Arithmetic is in Q16 fixed-point throughout.
 *
 * @param[in] px      Point X.
 * @param[in] py      Point Y.
 * @param[in] cx      Ellipse centre X.
 * @param[in] cy      Ellipse centre Y.
 * @param[in] rx_q16  Semi-axis along X in Q16 (must be > 0).
 * @param[in] ry_q16  Semi-axis along Y in Q16 (must be > 0).
 * @return SI32_TRUE if inside or on the boundary, SI32_FALSE otherwise
 *         (including if any radius is zero).
 * @req{GEO_021}
 */
SI32_ATTR_CONST si32_bool_t si32_geo_ellipse_contains_q16_f(const si32_t px, const si32_t py, const si32_t cx,
                                                            const si32_t cy, const si32_t rx_q16, const si32_t ry_q16);

/**
 * @brief Compute the area of an axis-aligned rectangle.
 *
 * Returns (@p xmax - @p xmin) * (@p ymax - @p ymin) using a 64-bit
 * intermediate, returning SI32_ERROR_OVERFLOW if the result exceeds INT32_MAX.
 * For inverted rectangles (xmax < xmin or ymax < ymin), the result is set to 0.
 *
 * @param[in]  xmin    Left edge.
 * @param[in]  ymin    Bottom edge.
 * @param[in]  xmax    Right edge (must be >= xmin).
 * @param[in]  ymax    Top edge (must be >= ymin).
 * @param[out] result  Pointer to store the area (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Inverted rectangles (xmax < xmin or ymax < ymin) return 0
 *       without error.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the rectangle area.
 * @post On any error return, *result is unchanged.
 * @req{GEO_022}
 */
si32_error_t si32_geo_rect_area_f(const si32_t xmin, const si32_t ymin, const si32_t xmax, const si32_t ymax,
                                  si32_t* const result);

/**
 * @brief Compute the squared circumradius of a triangle.
 *
 * The circumradius R satisfies R = |AB|*|BC|*|CA| / (2*|2A|).  This
 * function returns R^2 * 4 (scaled to avoid square roots), useful for
 * comparing triangle regularity or detecting degenerate triangles without
 * floating-point arithmetic.
 *
 * @param[in]  a       First vertex.
 * @param[in]  b       Second vertex.
 * @param[in]  c       Third vertex.
 * @param[out] result  Pointer to store 4*R^2 (same units squared as vertices) (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (degenerate triangle with zero area).
 * @post On success, *result contains 4 * R^2 of the circumscribed circle.
 * @post On any error return, *result is unchanged.
 * @req{GEO_023}
 */
si32_error_t si32_geo_circumradius_sq_f(const si32_vec2_t a, const si32_vec2_t b, const si32_vec2_t c,
                                        si32_t* const result);

/** @} */

#endif /* SI32_GEOMETRY_H */
