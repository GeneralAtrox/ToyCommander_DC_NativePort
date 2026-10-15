#include "game.h"

/* Projects one point {depth, x, y, undivided flag} to screen x and y. An undivided point (flag > 0) has
 * its x and y multiplied by depth first. */
static void MeshTri_ProjectPoint(const f32 *p, f32 *screenX, f32 *screenY)
{
    f32 depth = p[0];
    f32 x = p[1];
    f32 y = p[2];

    if (*(const s32 *)&p[3] > 0) {
        x = x * depth;
        y = y * depth;
    }
    *screenX = (g_screenCenterX * depth - x) * g_invScreenScaleX;
    *screenY = (g_screenCenterY * depth - y) * g_invScreenScaleY;
}

/* Facing test for the triangle (a, b, c) in screen space: the dot product of the three projected points,
 * negated when flip is set. Returns 1 when the result is not positive, else 0. */
s32 Lib_MeshTriTest2(s32 flip, const f32 *a, const f32 *b, const f32 *c)
{
    /* The function's own frame: b's depth, then b's screen x and y, then the flip word. */
    f32 frame[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 aScreenX;
    f32 aScreenY;
    f32 accZ;
    f32 accY;
    f32 accX;
    f32 cScreenX;
    f32 cScreenY;
    f32 dot;

    *(s32 *)&frame[3] = flip;

    MeshTri_ProjectPoint(a, &aScreenX, &aScreenY);
    accZ = a[0];
    accY = aScreenY;
    accX = aScreenX;

    frame[0] = b[0];
    MeshTri_ProjectPoint(b, &frame[1], &frame[2]);

    sh4_set_fr(12, accZ);
    sh4_set_fr(13, accY);
    sh4_set_fr(14, accX);
    (void)VecAcc_CrossXyz(frame[1], frame[2], frame[0]);
    accZ = sh4_fr(12);
    accY = sh4_fr(13);
    accX = sh4_fr(14);

    MeshTri_ProjectPoint(c, &cScreenX, &cScreenY);

    sh4_set_fr(12, accZ);
    sh4_set_fr(13, accY);
    sh4_set_fr(14, accX);
    dot = VecAcc_DotXyz(cScreenX, cScreenY, c[0]);

    if (flip != 0) {
        dot = -dot;
    }

    /* Denormals count as zero (FPSCR.DN), so this is "dot > 0". */
    if (dot >= 1.17549435e-38f) {
        return 0;
    }
    return 1;
}
