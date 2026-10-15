#include "tc_rt.h"

void fn_8c03fdbe(s32 param_1)
{
    /* r15 is 0x8cffe000 at entry; the locals sit 0x1c bytes below it */
    u32 frame = 0x8cffdfe4u;
    u32 r13;
    u32 r12;
    u32 r11;
    u32 r4;
    u32 r0;
    u32 flag;
    u32 idx;
    u32 g;
    f32 slot0;
    f32 slot4;
    f32 fr0;
    TcArgs args = {0};

    r13 = (u32)param_1 * 620u + 0x8c0d5904u;
    wr32(frame + 8u, (u32)param_1);

    r11 = rd32(r13 + 0x84u);
    if (r11 == 0u) {
        return;
    }
    r12 = rd32(r11 + 0x10cu);
    if (rd32(r12 + 0x20cu) == 0u) {
        return;
    }

    args.r[0] = r11;
    r0 = tc_call(0x8c03b8baU, &args);
    if (r0 == 0u) {
        slot4 = rdf32(r13 + 0x74u);
        wrf32(frame + 4u, slot4);
        slot0 = rdf32(r13 + 0x80u);
        wrf32(frame, slot0);

        r4 = r12 + 0x244u;
        if (rd32(r4 + 0x18u) != 0u) {
            args.r[0] = r4;
            args.r[1] = 0u;
            args.fr[0] = slot4;
            args.fr[1] = slot0;
            fr0 = tc_callf(0x8c03efc4U, &args);
            wrf32(frame + 4u, fr0);
            slot4 = fr0;
        }

        idx = rd32(r12 + 0x240u);
        if (idx != 0xffffffffu) {
            r4 = r12 + 0x244u + idx * 28u;
            if (rd32(r4 + 0x18u) != 0u) {
                if ((rd32(r11 + 0x64u) & 0x08000000u) == 0u || idx != 1u) {
                    flag = 1u;
                } else {
                    flag = 0u;
                }
                args.r[0] = r4;
                args.r[1] = flag;
                args.fr[0] = slot4;
                args.fr[1] = slot0;
                fr0 = tc_callf(0x8c03efc4U, &args);
            }
        }
    } else {
        if (rd32(0x8c0a5ac4u) == 0u) {
            args.r[0] = r13;
            args.r[1] = r11;
            (void)tc_call(0x8c03bd02U, &args);
        }
    }

    if (rd32(0x8c0a5ac4u) != 0u) {
        args.r[0] = r13;
        (void)tc_call(0x8c03f0e8U, &args);
        args.r[0] = r13;
        (void)tc_call(0x8c03f9deU, &args);
    } else {
        g = rd32(0x8c0c78a0u);
        if (rd32(g + 0x74u) != 0u && rd32(g + 0x7cu) != 0u) {
            args.r[0] = r13;
            (void)tc_call(0x8c03fa54U, &args);
        }
        args.r[0] = r13;
        (void)tc_call(0x8c03abd2U, &args);
        if (rd32(0x8c0a72fcu) != 2u) {
            args.r[0] = r13;
            (void)tc_call(0x8c03adbcU, &args);
        }
    }

    args.r[0] = r13;
    (void)tc_call(0x8c03ad30U, &args);

    /* tail call: jmp @r3 with r4 = the original param_1 */
    args.r[0] = (u32)param_1;
    (void)tc_call(0x8c028bf8U, &args);
}
