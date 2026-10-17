/* Blended in-between frames (frame_blend.c, frame_blend_math.c). */
#ifndef FRAME_BLEND_H
#define FRAME_BLEND_H

void FrameBlend_Snapshot(void);
void FrameBlend_Apply(f32 alpha);
void FrameBlend_End(void);
void FrameBlend_AheadTime(f32 alpha);
void FrameBlend_UpdateCamera(s32 view);

f32 Blend_Lerp(f32 a, f32 b, f32 t);
f32 Blend_DistSq(const Vec3 *a, const Vec3 *b);
int Blend_Rot(Mat3 *out, const Mat3 *a, const Mat3 *b, f32 t);
void Blend_Pos(Vec3 *out, const Vec3 *a, const Vec3 *b, f32 t);
int Blend_Xf(Transform *out, const Transform *a, const Transform *b, f32 t, f32 jump_sq);

#endif
