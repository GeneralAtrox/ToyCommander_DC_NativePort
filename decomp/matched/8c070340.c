#include "tc_rt.h"

void fn_8c070340(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r12;
    u32 r13;
    u32 saved_r12;
    u32 saved_r13;
    TcArgs args = {0};
    union {
        u32 u;
        f32 f;
    } fr4;

    saved_r12 = sh4_r(12);
    saved_r13 = sh4_r(13);

    /* 8c070340: mov.l r13,@-r15 ; mov.l r12,@-r15 ; add #-4,r15 (local at 0x8cffdff4) */
    wr32(0x8cffdffcu, saved_r13);
    wr32(0x8cffdff8u, saved_r12);

    /* 8c070346 .. 8c070366 */
    r3 = 0x8c110df4u;
    r13 = 0x8c110de4u;
    r0 = rd32(r3);
    r12 = 0x8c110decu;
    r0 = r0 ^ 1u;
    wr32(r3, r0);
    r1 = rd32(param_2 + 4u);
    r3 = rd32(param_2);
    r2 = rd32(r13);
    wr32(r2, r3);
    wr32(r2 + 4u, r1);
    r1 = rd32(param_2 + 12u);
    r3 = rd32(param_2 + 8u);
    r4 = 0x8c110de8u;
    wr32(r2 + 8u, r3);
    wr32(r2 + 12u, r1);
    r1 = 0x8c110dacu;

    /* 8c070368 .. 8c070372 */
    r0 = rd32(r13);
    wr32(0x8cffdff4u, r0);
    r3 = rd32(r4);
    wr32(r13, r3);
    r2 = rd32(r12);
    wr32(r4, r2);
    r13 = 0x8c110db0u;

    /* 8c070376 .. 8c07038e */
    r3 = rd32(0x8cffdff4u);
    wr32(r12, r3);
    r4 = 0x8c110da8u;
    r3 = rd32(r4);
    wr32(0x8cffdff4u, r3);
    r2 = rd32(r1);
    wr32(r4, r2);
    r3 = rd32(r13);
    r2 = r1;
    wr32(r2, r3);
    r0 = rd32(0x8cffdff4u);
    r3 = r0;
    wr32(r13, r0);

    /* 8c070390 .. 8c07039a : copy param_5 block to S */
    r0 = rd32(param_5);
    r1 = rd32(param_5 + 4u);
    wr32(r3, r0);
    wr32(r3 + 4u, r1);
    r0 = rd32(param_5 + 8u);
    wr32(r3 + 8u, r0);

    /* 8c07039c .. 8c0703ac : copy param_4 and param_3 blocks into S */
    r1 = rd32(param_4);
    r3 = rd32(r13);
    r0 = rd32(param_4 + 4u);
    wr32(r3 + 12u, r1);
    wr32(r3 + 16u, r0);
    r1 = rd32(param_4 + 8u);
    wr32(r3 + 20u, r1);
    r0 = rd32(param_3 + 4u);
    r1 = rd32(param_3);
    r3 = rd32(r13);
    r5 = 0x8c110df0u;
    wr32(r3 + 24u, r1);
    wr32(r3 + 28u, r0);

    /* 8c0703b6 .. 8c0703ba : fmov fr4,@(0x20,S) */
    r0 = 0x20u;
    r3 = rd32(r13);
    wr32(r3 + r0, param_1);

    /* 8c0703bc .. 8c0703c8 */
    r3 = rd32(r12);
    r4 = rd32(r5);
    r6 = rd32(r3 + 12u);
    r4 = r4 >> 1;
    if ((s32)r6 < 0) {
        r1 = 4u;
        r4 = r4 | r1;
    }

    /* 8c0703cc .. 8c0703d4 */
    r6 = r4;
    r2 = r6;
    wr32(r5, r4);   /* delay slot of bt/s: always executed */
    if (r2 == 0u) {
        /* 8c0703de: call 8c075810 as a tail call, then return */
        r4 = rd32(r12);
        r5 = rd32(r13);
        fr4.u = param_1;
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = param_5;
        args.fr[0] = fr4.f;
        sh4_set_r(14, sh4_r(14));
        (void)tc_call(0x8c075810u, &args);
        return;
    }

    /* 8c0703d6 .. 8c0703dc : store 0x8c070540 to 0x8c0a89a0, then return */
    r2 = 0x8c0a89a0u;
    r3 = 0x8c070540u;
    wr32(r2, r3);
    return;
}
