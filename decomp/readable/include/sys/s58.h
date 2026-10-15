/* S58: the engine's collision tests (point inside, overlap and contact of boxes, spheres and tapered capsules).
 *
 * Every vector is 3 floats passed as f32 * (x, y, z); S08 passes Vec3 / BoxBody fields by their address.
 * - A box (a convex hexahedron, S08's HullBody) is f32[8][3] corners and f32[6][3] outward face normals. Corner 0
 *   and 6 are opposite; the corners of face i are g_hullFaceCorners[i] (S08), its 4 neighbouring faces
 *   g_hullFaceNeighbors[i], the far ends of its 4 side edges g_hullFaceOppositeCorners[i], and the box's 12
 *   edges g_hullEdges (corner pairs).
 * - A quad is 4 corners in order plus its normal; "inside" means on the inner side of all 4 edges.
 * - A tapered capsule (S08's CylinderBody) is an axis from capA to capB with radiusA at capA and radiusB at
 *   capB, capped by spheres of those radii.
 * - A contact is a LibContact (sdk_lib.h): point, normal, depth. The box / capsule contact functions start
 *   out->depth at -g_floatMax (S28) and keep the largest signed gap found over all the axes they try, so a
 *   negative depth is a penetration.
 * - Each source file had its own copy of the small vector helpers: Lib_Vec3* (sphere / box file),
 *   Lib_Vec3*B (capsule file) and Lib_Vec3*C (capsule against box file). They return out. */
#ifndef S58_H
#define S58_H

/* ---- What the functions do (u32 results are 1 / 0) ----
 * Lib_SegmentHitsBox: 1 when end a or b is inside the box (Lib_BoxContainsPoint) or the segment crosses one of
 *   its faces (Lib_SegmentHitsBoxFace for face 0..5). Lib_BoxOverlapBox runs it on the 12 edges (g_hullEdges)
 *   of each box against the other.
 * Lib_SegmentHitsBoxFace: intersects segment a-b with the plane of face `face` (normals[face]); 0 when the
 *   segment is parallel (|dot| under a literal epsilon) or the hit is outside t 0..1; else
 *   Lib_QuadContainsPoint on the face's 4 corners (copied by g_hullFaceCorners[face]).
 * Lib_ClipPolygonToPlane: Sutherland-Hodgman clip of the polygon verts[count] (3 floats each) to the side
 *   dot(v, n) <= dot(planePoint, n). Copies verts[0] to verts[count] first (verts needs count + 1 entries);
 *   writes the kept and the crossing vertices to out and returns their count.
 * Lib_QuadPointsContainPoint: Lib_QuadContainsPoint with the 4 corners as separate pointers.
 * Lib_QuadPrismContainsPoint: as Lib_QuadPointsContainPoint, and the point must not be behind the quad's plane
 *   (dot(point - c0, normal) >= 0).
 * Lib_ClosestPointOnSegment: out = the point of segment a-b nearest to point.
 * Lib_TaperedCapsuleSeparation: the signed gap along normal from the capsule's lowest point (the end points
 *   pushed by their radii against normal, perpendicular to the axis) up to the plane through planePoint. A gap
 *   >= LIB_SEPARATION_MIN_GAP: out->depth = g_floatMax, returns 1 (separated). Else (a gap under 1 counts as
 *   0) when the gap is larger than out->depth: out->depth = gap, out->normal = normal * normalScale,
 *   out->point = that lowest point; returns 0.
 * Lib_CapsuleBoxBestAxis: for directions along the capsule axis (both ways) and around it (see
 *   LIB_AXIS_SEARCH_*), the deepest box corner (corners[8]) behind the capsule; a depth <= 0 larger than
 *   out->depth is recorded in out (point = that corner, normal = the direction).
 * Lib_SegmentHitsTaperedCapsule: 1 when segment p0-p1 touches the tapered capsule: an end inside it
 *   (Lib_TaperedCylinderContainsPoint), within an end sphere, or crossing the tapered side (a quadratic).
 * Lib_EdgeTaperedCapsuleDepth: depth of box edge edgeA-edgeB (a side edge of the face through planePoint with
 *   normal) into the capsule, measured along normal from the face plane; a depth below *minDepth replaces it
 *   and point.
 * Lib_CylinderCrossesQuad: for a cylinder (axisA-axisB, radius) lying parallel to the quad's plane, 1 when one
 *   of the two lines where it crosses the plane passes a point inside the quad (Lib_QuadPointsContainPoint).
 * Lib_CylinderPlaneChord: for an axis parallel to the plane (else 0), the chord where the cylinder crosses the
 *   plane at the cross-section through axisA: outA / outB its ends; 0 when it does not reach the plane.
 * Lib_ClipSegmentToPlane: clips segment a-b (in place) to the side dot(x, n) <= dot(planePoint, n); returns 1
 *   when it lies wholly on the other side.
 * Lib_CylinderFaceDepth: the Lib_CylinderPlaneChord chord on the plane (planePoint, planeNormal), clipped by 3
 *   planes; each remaining end's dot(end - planePoint, depthNormal) below *minDepth replaces it and point.
 * Lib_TaperedCapsuleBoxFaceContact: the capsule's contact with face `face` of the box (its corners, edges and
 *   neighbouring faces); a better (larger, <= 0) depth than out->depth replaces out, normal = normals[face]. */

#define LIB_BOX_CORNERS 8
#define LIB_BOX_FACES 6
#define LIB_BOX_EDGES 12          /* g_hullEdges rows */
#define LIB_QUAD_CORNERS 4

/* Lib_CapsuleBoxContact: one bit per box face (1 << face) that the capsule may touch. A box edge that the
 * capsule touches (Lib_SegmentHitsTaperedCapsule) sets the bits of its two faces; a capsule end inside the
 * box sets all of them. Each set face then gets Lib_TaperedCapsuleBoxFaceContact. */
#define LIB_BOX_FACE_BIT(face) (1u << (face))
#define LIB_BOX_ALL_FACES 0x3fu

/* Lib_TaperedCapsuleSeparation: a gap at least this large along an axis separates the shapes; a smaller
 * positive gap counts as touching (0). */
#define LIB_SEPARATION_MIN_GAP 1.0f

/* Lib_CapsuleBoxBestAxis: after the capsule axis (both ways) it tries directions around the axis at angles
 * LIB_AXIS_SEARCH_START, minus LIB_AXIS_SEARCH_STEP each round, while the angle is nonzero (0x10000 per turn,
 * Math_SinCos style fsca angles). */
#define LIB_AXIS_SEARCH_START 0x8000u
#define LIB_AXIS_SEARCH_STEP 0x400u

#endif
