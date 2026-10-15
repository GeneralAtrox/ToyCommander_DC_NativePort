/* S47: engine library system (project.json extra_functions); designed by its designer.
 * Lib_MeshTriTest*: the screen-space facing test of a mesh triangle (vertices: x at +4, y at +8). The "1"
 * variants take vertex indices, the others vertex pointers; the Store variants also write the result to
 * g_meshGroupState (S17). flip nonzero swaps front and back. */
#ifndef S47_H
#define S47_H

/* Lib_MeshTriTest* results. */
#define LIB_TRI_FRONT 0
#define LIB_TRI_BACK 1
#define LIB_TRI_SKIP 2   /* |cross product| <= g_meshCullEpsilon, or all three x or all three y negative */

#endif
