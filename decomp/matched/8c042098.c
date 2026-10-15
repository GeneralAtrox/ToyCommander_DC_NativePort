#include "tc_rt.h"

u32 fn_8c042098(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, s32 param_6, u32 param_7)
{
    /* r15 is 0x8cffe000 at entry; 3 pushes and add #-0x10 leave r15 = frame */
    u32 frame = 0x8cffdfe4u;
    TcArgs args = {0};
    u32 r13 = (u32)param_1;
    u32 flags;
    u32 obj;
    u32 ptr;
    u32 t0;
    u32 t1;
    u32 ret1;
    u32 ret2;
    s32 iv;
    f32 val;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    /* spill r5, r6, r7 into the frame */
    wr32(frame + 0xcu, param_2);
    wr32(frame + 0x8u, param_3);
    wr32(frame + 0x4u, param_4);

    flags = rd32(r13 + 0x64u);
    if ((flags & 0x2u) != 0) {
        return 0;
    }

    if (rd32(0x8c0a7304u) == 0) {
        wrf32(param_7, 1.0f);
    } else {
        wrf32(param_7, 0.0f);
    }

    args.r[0] = r13;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = param_4;
    ret1 = tc_call(0x8c041cd8u, &args);
    wr32(param_5, ret1);

    obj = rd32(r13 + 0x108u);
    t0 = rd32(obj + 0x24u);
    t1 = rd32(obj + 0x28u);
    wr32(param_2, t0);
    wr32(param_2 + 0x4u, t1);
    wr32(param_2 + 0x8u, rd32(obj + 0x2cu));

    ptr = obj + 0xa8u;
    t0 = rd32(ptr);
    t1 = rd32(ptr + 0x4u);
    wr32(param_3, t0);
    wr32(param_3 + 0x4u, t1);
    wr32(param_3 + 0x8u, rd32(ptr + 0x8u));

    if (param_6 != 0) {
        if ((s32)rd32(rd32(r13 + 0x100u)) > 9) {
            obj = rd32(r13 + 0x10cu);
            val = rdf32(obj + 0x17cu);
            wrf32(frame, val);
            fr2 = val;
            fr3 = 0.0f;
            if (fr3 > fr2) {
                fr0 = val;
                fr1 = rdf32(0x8c04215cu);
                fr0 = fr0 * fr1;
                val = fr0;
                wrf32(frame, val);
            }

            if ((rd32(r13 + 0x64u) & 0x10001u) == 0x10001u) {
                args.r[0] = 0x10001u;
                args.r[1] = param_2;
                args.r[2] = param_3;
                args.r[3] = param_4;
                if (rd32(rd32(r13 + 0x100u)) == 0xcu) {
                    ret1 = tc_call(0x8c068220u, &args);
                    args.rlo[0] = 0x50u;
                    args.rlo[1] = ret1;
                    ret2 = tc_call(0x8c067dc0u, &args);
                    iv = (s32)(ret2 - 0x28u);
                } else {
                    ret1 = tc_call(0x8c068220u, &args);
                    args.rlo[0] = 0x32u;
                    args.rlo[1] = ret1;
                    ret2 = tc_call(0x8c067dc0u, &args);
                    iv = (s32)(ret2 - 0x19u);
                }

                fr0 = rdf32(0x8c042290u);
                fr2 = val;
                fr3 = (f32)iv;
                fr2 = fr0 * fr3 + fr2;
                fr3 = 1.0f;
                val = fr2;
                wrf32(frame, val);
                if (fr2 > fr3) {
                    val = fr3;
                    wrf32(frame, val);
                } else {
                    fr1 = 0.0f;
                    if (fr1 > fr2) {
                        fr2 = 0.0f;
                        val = fr2;
                        wrf32(frame, val);
                    }
                }
            }

            wrf32(param_4, val);
        } else {
            wrf32(param_4, 0.0f);
        }
    }

    return 1;
}
