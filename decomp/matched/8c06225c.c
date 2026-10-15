#include "tc_rt.h"

/* fmov.s FRa,@-Rn three times: stores a, b, c at descending addresses and returns the new Rn. */
static u32 store_desc3(u32 addr, f32 a, f32 b, f32 c)
{
    addr -= 4;
    wrf32(addr, a);
    addr -= 4;
    wrf32(addr, b);
    addr -= 4;
    wrf32(addr, c);
    return addr;
}

void fn_8c06225c(u32 param_1, u32 param_2, s32 param_3)
{
    u32 r0;
    u32 r1;
    u32 r6;
    f32 fr[8] = {0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f};

    r6 = (u32)param_3;
    if (r6 == 0) {
        return;
    }

    r0 = rd32(param_1);
    r1 = rd32(param_2);
    fr[2] = rdf32(r1);
    r1 += 4;
    fr[1] = rdf32(r1);
    r1 += 4;
    r0 += 12;
    fr[0] = rdf32(r1);
    r1 += 4;
    r6 -= 1;
    sh4_ftrv(&fr[0]);

    if (r6 == 0) {
        r0 = store_desc3(r0, fr[0], fr[1], fr[2]);
    } else {
        for (;;) {
            fr[6] = rdf32(r1);
            r1 += 4;
            fr[5] = rdf32(r1);
            r1 += 4;
            fr[4] = rdf32(r1);
            r1 += 4;
            sh4_ftrv(&fr[4]);
            r0 = store_desc3(r0, fr[0], fr[1], fr[2]);
            r0 += 24;
            r6 -= 1;
            if (r6 == 0) {
                r0 = store_desc3(r0, fr[4], fr[5], fr[6]);
                break;
            }

            fr[2] = rdf32(r1);
            r1 += 4;
            fr[1] = rdf32(r1);
            r1 += 4;
            fr[0] = rdf32(r1);
            r1 += 4;
            sh4_ftrv(&fr[0]);
            r0 = store_desc3(r0, fr[4], fr[5], fr[6]);
            r0 += 24;
            r6 -= 1;
            if (r6 == 0) {
                r0 = store_desc3(r0, fr[0], fr[1], fr[2]);
                break;
            }
        }
    }

    r0 += 12;
    wr32(param_2, r1);
    wr32(param_1, r0);
}
