#include "tc_rt.h"

/* Fill the callee stack-argument words from the caller's frame (r15 = frame at every call). */
static void fill_stack_args(TcArgs *a, u32 frame)
{
    u32 i;
    for (i = 0u; i < 8u; i++) {
        a->s[i] = rd32(frame + 4u * i);
    }
}

void fn_8c08ebdc(s32 param_1, u32 param_2)
{
    u32 r14;
    u32 r5;
    u32 r13;
    u32 r12;
    u32 r3;
    u32 r2;
    u32 r7;
    u32 r0;
    u32 frame;

    /* frame = r15 after the prologue (0x8cffe000 - 20) */
    frame = 0x8cffdfecu;

    r14 = (u32)param_1;
    r5 = param_2;
    r13 = rd32(r5 + 0x8u); /* delay slot of bf/s: always executed */
    if (r14 != 0u) {
        goto L_ec0c;
    }
    /* 8c08ebee */
    if (r5 == 0u) {
        goto L_end;
    }
    /* 8c08ebf2: r14 == 0 here, bf not taken */
    r14 = rd32(r5); /* delay slot of bra */
    goto L_ec14;

L_ec0c:
    /* 8c08ec0c */
    if (r5 != 0u) {
        goto L_ec14;
    }
    r5 = rd32(r14 + 0xc0u);

L_ec14:
    /* 8c08ec14 */
    if (r5 == 0u) {
        goto L_end;
    }
    /* 8c08ec18 */
    if (r14 == 0u) {
        goto L_end;
    }
    /* 8c08ec1c */
    wr32(r14 + 0xc0u, r5);
    wr32(r5, r14);
    r3 = rd32(r14 + 0xc0u);
    r2 = rd32(r3 + 0x44u);
    if (r2 == 0u) {
        /* 8c08ec2c: call 8c098cb4(r4, r13, r6) */
        r0 = rd32(r14 + 0xc0u);
        {
            TcArgs b = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                        {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
            b.r[0] = r0;
            b.r[1] = r13;
            b.r[2] = rd32(r14 + 0xc8u);
            fill_stack_args(&b, frame);
            (void)tc_call(0x8c098cb4u, &b);
        }
    }

    /* 8c08ec3a */
    r2 = rd32(r14 + 0xc4u);
    if (r2 != 0u) {
        goto L_end;
    }
    /* 8c08ec42 */
    r12 = 0x4000u;

L_ec44:
    /* 8c08ec44: call 8c08ea7c(r14, frame, r13, r12) */
    {
        TcArgs b = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                    {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
        b.r[0] = r14;
        b.r[1] = frame;
        b.r[2] = r13;
        b.r[3] = r12;
        fill_stack_args(&b, frame);
        r0 = tc_call(0x8c08ea7cu, &b);
    }
    /* 8c08ec4e */
    r7 = r0;
    if (r7 == 0u) {
        goto L_end;
    }
    /* 8c08ec54: call 8c08e6ea(r14, [frame], r13, r7) */
    r5 = rd32(frame);
    {
        TcArgs b = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                    {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
        b.r[0] = r14;
        b.r[1] = r5;
        b.r[2] = r13;
        b.r[3] = r7;
        fill_stack_args(&b, frame);
        r0 = tc_call(0x8c08e6eau, &b);
    }
    /* 8c08ec5c */
    if (r0 == 0u) {
        goto L_ec44;
    }

L_end:
    /* 8c08ec60 */
    return;
}
