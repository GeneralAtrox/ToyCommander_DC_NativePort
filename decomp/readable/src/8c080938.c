#include "game.h"

/* Contact between the tapered capsules a0-a1 (radiusA0, radiusA1) and b0-b1 (radiusB0, radiusB1). The end caps
 * of each capsule are tested against the other capsule first; then the side of each capsule is swept around its
 * axis in 32 steps. A separating test returns early. out keeps the deepest contact found. */
void Lib_TaperedCapsulesContact(LibContact *out, const f32 *a0, const f32 *a1, const f32 *b0, const f32 *b1, f32 radiusA0, f32 radiusA1, f32 radiusB0, f32 radiusB1)
{
    Vec3 axisA;
    Vec3 axisB;
    Mat3 frameA;
    Mat3 frameB;
    Vec3 sideDir;
    Vec3 sideNormal;
    Vec3 taper;
    Vec3 radial;
    Vec3 scaledRadius;
    /* One scratch vector serves several steps in turn: the negated normal, the sine part, the cross product and
     * the rim point never live at the same time. */
    union {
        Vec3 negNormal;
        Vec3 sinPart;
        Vec3 cross;
        Vec3 rim;
    } scratch;
    f32 sinT;
    f32 cosT;
    f32 *negPtr;
    f32 *sinPtr;
    f32 *cosPtr;
    f32 *crossPtr;
    f32 *normalPtr;
    f32 *rimPtr;
    u32 angle;

    out->depth = -g_floatMax;

    Lib_Vec3SubB(&axisA.x, a1, a0);
    Lib_Vec3SubB(&axisB.x, b1, b0);
    Mat3_FromForward(&frameA, &axisA, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_FromForward(&frameB, &axisB, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    /* End caps of A against B, then end caps of B against A. */
    if (Lib_TaperedCapsuleSeparation(out, a0, &frameA.row[2].x, b0, b1, radiusB0, radiusB1, -1.0f) != 0u) {
        return;
    }
    negPtr = Lib_Vec3NegateB(&scratch.negNormal.x, &frameA.row[2].x);
    if (Lib_TaperedCapsuleSeparation(out, a1, negPtr, b0, b1, radiusB0, radiusB1, -1.0f) != 0u) {
        return;
    }
    if (Lib_TaperedCapsuleSeparation(out, b0, &frameB.row[2].x, a0, a1, radiusA0, radiusA1, 1.0f) != 0u) {
        return;
    }
    negPtr = Lib_Vec3NegateB(&scratch.negNormal.x, &frameB.row[2].x);
    if (Lib_TaperedCapsuleSeparation(out, b1, negPtr, a0, a1, radiusA0, radiusA1, 1.0f) != 0u) {
        return;
    }

    for (angle = ANGLE_HALF_TURN; angle != 0u; angle -= 0x400u) {
        sh4_fsca(angle, &sinT, &cosT);

        /* Capsule A: the radial direction at this angle, its taper, and the side planes through a0. */
        sinPtr = Lib_Vec3ScaleB(&scratch.sinPart.x, &frameA.row[1].x, sinT);
        cosPtr = Lib_Vec3ScaleB(&radial.x, &frameA.row[0].x, cosT);
        Lib_Vec3AddB(&radial.x, cosPtr, sinPtr);

        Lib_Vec3ScaleB(&taper.x, &radial.x, radiusA1 - radiusA0);
        Lib_Vec3AddB(&sideDir.x, &axisA.x, &taper.x);
        crossPtr = Lib_Vec3CrossB(&scratch.cross.x, &axisA.x, &radial.x);
        normalPtr = Lib_Vec3CrossB(&sideNormal.x, &sideDir.x, crossPtr);
        Vec3_Normalize(&sideNormal, (const Vec3 *)normalPtr);
        Lib_Vec3ScaleB(&scaledRadius.x, &radial.x, radiusA0);
        rimPtr = Lib_Vec3AddB(&scratch.rim.x, a0, &scaledRadius.x);
        if (Lib_TaperedCapsuleSeparation(out, rimPtr, &sideNormal.x, b0, b1, radiusB0, radiusB1, -1.0f) != 0u) {
            return;
        }

        Lib_Vec3SubB(&sideDir.x, &axisA.x, &taper.x);
        crossPtr = Lib_Vec3CrossB(&scratch.cross.x, &axisA.x, &radial.x);
        normalPtr = Lib_Vec3CrossB(&sideNormal.x, crossPtr, &sideDir.x);
        Vec3_Normalize(&sideNormal, (const Vec3 *)normalPtr);
        rimPtr = Lib_Vec3SubB(&scratch.rim.x, a0, &scaledRadius.x);
        if (Lib_TaperedCapsuleSeparation(out, rimPtr, &sideNormal.x, b0, b1, radiusB0, radiusB1, -1.0f) != 0u) {
            return;
        }

        /* Capsule B: the same construction on frame B, tested against capsule A. */
        sinPtr = Lib_Vec3ScaleB(&scratch.sinPart.x, &frameB.row[1].x, sinT);
        cosPtr = Lib_Vec3ScaleB(&radial.x, &frameB.row[0].x, cosT);
        Lib_Vec3AddB(&radial.x, cosPtr, sinPtr);

        Lib_Vec3ScaleB(&taper.x, &radial.x, radiusB1 - radiusB0);
        Lib_Vec3AddB(&sideDir.x, &axisB.x, &taper.x);
        crossPtr = Lib_Vec3CrossB(&scratch.cross.x, &axisB.x, &radial.x);
        normalPtr = Lib_Vec3CrossB(&sideNormal.x, &sideDir.x, crossPtr);
        Vec3_Normalize(&sideNormal, (const Vec3 *)normalPtr);
        Lib_Vec3ScaleB(&scaledRadius.x, &radial.x, radiusB0);
        rimPtr = Lib_Vec3AddB(&scratch.rim.x, b0, &scaledRadius.x);
        if (Lib_TaperedCapsuleSeparation(out, rimPtr, &sideNormal.x, a0, a1, radiusA0, radiusA1, 1.0f) != 0u) {
            return;
        }

        Lib_Vec3SubB(&sideDir.x, &axisB.x, &taper.x);
        crossPtr = Lib_Vec3CrossB(&scratch.cross.x, &axisB.x, &radial.x);
        normalPtr = Lib_Vec3CrossB(&sideNormal.x, crossPtr, &sideDir.x);
        Vec3_Normalize(&sideNormal, (const Vec3 *)normalPtr);
        rimPtr = Lib_Vec3SubB(&scratch.rim.x, b0, &scaledRadius.x);
        if (Lib_TaperedCapsuleSeparation(out, rimPtr, &sideNormal.x, a0, a1, radiusA0, radiusA1, 1.0f) != 0u) {
            return;
        }
    }
}
