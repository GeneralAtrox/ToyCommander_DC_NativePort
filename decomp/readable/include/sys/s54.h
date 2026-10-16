/* S54: mesh vertex lighting (MeshLightFn callbacks, s17.h; g_meshLightFn / g_meshLightTexFn). Each sums the
 * lights with Lights_ShadeVertex (S25: out[0] diffuse, out[1] specular) and weights them by g_curMaterial
 * (S17's Material: flags MATERIAL_*, color0 ambient, color1 diffuse, color2 specular, value30 blend).
 * - Lib_MeshLightVertex / Lib_MeshLightFlat write one colour.
 * - The textured variants write two: out[LIB_LIGHT_OUT_OFFSET] (added to the texel) and
 *   out[LIB_LIGHT_OUT_BASE] (modulates the texel). */
#ifndef S54_H
#define S54_H

#define LIB_LIGHT_OUT_OFFSET 0
#define LIB_LIGHT_OUT_BASE 1
#define LIB_LIGHT_OUT_COUNT 2 /* colours written by the textured variants */

/* Lights_ShadeVertex's output (a local ColorRgbF[2]). */
#define LIB_LIGHT_DIFFUSE 0
#define LIB_LIGHT_SPECULAR 1

/* The ambient light colour: S21's g_ambientLight holds three f32 (0x8c0fc3c8, declared u32[3]: the world
 * loaders copy it word by word from the world header). */
#define LIB_AMBIENT_LIGHT (*(const ColorRgbF *)(const void *)g_ambientLight)

#endif
