#include "game.h"

/* Loads the accumulator from vertex i0, crosses it with vertex i1 and dots it with vertex i2.
 * Returns 1 when the result is not positive (flip negates it first). */
s32 Lib_MeshTriTest1(s32 flip, s32 i0, s32 i1, s32 i2)
{
    Vec3 *positions;
    Vec3 *v0;
    Vec3 *v1;
    Vec3 *v2;
    f32 dot;

    positions = g_meshPositions;
    v0 = &positions[i0];
    v1 = &positions[i1];
    v2 = &positions[i2];

    VecAcc_Load(v0);
    VecAcc_Cross(v1);
    dot = VecAcc_Dot(v2);

    if (flip != 0) {
        dot = -dot;
    }

    /* Denormals count as zero (FPSCR.DN), so this is "dot > 0". */
    if (dot >= 1.1754944e-38f) {
        return 0;
    }
    return 1;
}
