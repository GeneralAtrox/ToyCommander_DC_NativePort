#include "game.h"

/* Fills fog->table with the fog factor at each of its FOG_TABLE_SIZE depths, from 0 up to 1. */
void Lib_FogComputeTable(LibFogParams *fog, f32 unknownModeValue)
{
    /* The working values, laid out as the original's stack spills (the stores below match its frame). */
    struct {
        f32 depth;
        f32 nearZ;
        f32 density;
        f32 farZ;
        f32 fogAmount;
        f32 step;
        f32 span;
    } frame;
    f32 factor = unknownModeValue; /* kept from one entry to the next when the mode is unknown */
    f32 t;
    f32 ret;
    s32 i;

    frame.nearZ = fog->nearZ;
    frame.farZ = fog->farZ;
    if (!(frame.nearZ > 0.0f)) {
        frame.nearZ = 0.01f;
    }
    if (frame.nearZ > frame.farZ) {
        frame.farZ = frame.nearZ + 1.0f;
    }

    frame.density = fog->density;
    if (0.0f > frame.density) {
        frame.density = 1.0f;
    }

    frame.depth = 0.0f;
    frame.step = 0.0078125f; /* 1 / FOG_TABLE_SIZE */
    frame.span = frame.farZ - frame.nearZ;

    for (i = 0; i < FOG_TABLE_SIZE; i++) {
        if (frame.nearZ > frame.depth) {
            factor = frame.density;
        } else if (frame.depth > frame.farZ) {
            factor = 0.0f;
        } else {
            frame.fogAmount = frame.density * frame.depth;
            switch (fog->mode) {
            case LIB_FOG_NONE:
                factor = 0.0f;
                break;
            case LIB_FOG_LINEAR:
                t = (frame.depth - frame.nearZ) / frame.span;
                factor = 1.0f - t;
                factor = factor * frame.density;
                break;
            case LIB_FOG_EXP:
                ret = powf(2.7182798f, frame.fogAmount);
                factor = 1.0f / ret;
                break;
            case LIB_FOG_EXP2:
                ret = powf(2.7182798f, frame.fogAmount);
                ret = powf(ret, 2.0f);
                factor = 1.0f / ret;
                break;
            default:
                break;
            }

            if (factor > 1.0f) {
                factor = 1.0f;
            }
            if (0.0f > factor) {
                factor = 0.0f;
            }
        }

        fog->table[i] = factor;
        frame.depth = frame.depth + frame.step;
    }
}
