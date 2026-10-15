#include "tc_rt.h"

/* Reference (positive control): fade an object's alpha byte down over time. */
u32 fn_8c051f30(u32 param_1)
{
    u32 obj = param_1;
    u32 timer = 0x8c0a76c4;
    s32 delta;
    f32 elapsed;
    s32 step;
    s32 alpha;
    TcArgs args = {0};

    if (rd32(obj + 0x18) & 1) {
        return 1;
    }
    if ((rd32(obj + 0x18) & 4) == 0) {
        wr32(obj + 0x18, 4);
        wr32(obj, rd32(timer));
        wr32(obj + 0x14, rd32(obj + 8) >> 24);
    }
    delta = (s32)(rd32(timer) - rd32(obj));
    elapsed = (f32)delta;
    if (delta < 0) {
        elapsed = elapsed + 4294967296.0f;
    }
    step = sh4_ftrc(rdf32(obj + 0x10) * elapsed);
    if (step > 0) {
        alpha = (s32)(rd32(obj + 8) >> 24) - step;
        if (alpha < 0) {
            alpha = 0;
        }
        wr32(obj + 8, ((u32)(alpha & 0xff) << 24) | (rd32(obj + 8) & 0x00ffffff));
        wr32(obj, rd32(timer));
    }
    args.r[0] = obj;
    tc_call(0x8c051fd8, &args);
    if ((rd32(obj + 8) >> 24) != 0) {
        return 0;
    }
    wr32(obj + 0x18, 1);
    return 1;
}
