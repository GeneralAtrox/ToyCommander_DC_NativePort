#include "tc_rt.h"

/* Argument block for one call: r4..r7, fr4..fr7, and the stack words s0 and s1. */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7,
                        f32 fr4, f32 fr5, f32 fr6, f32 fr7, u32 s0, u32 s1)
{
    TcArgs a = {{r4, r5, r6, r7},
                {fr4, fr5, fr6, fr7, 0.0f, 0.0f, 0.0f, 0.0f},
                {s0, s1, 0u, 0u, 0u, 0u, 0u, 0u}};
    return a;
}

void fn_8c02bf80(void)
{
    TcArgs a;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;

    r9 = 0xffffe700u;
    r11 = 0x8c0d35dcu;
    r12 = 0xff11429eu;
    r13 = 1u;

    /* bsr 0x8c02bbc2 */
    a = make_args(0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f, 0u, 0u);
    (void)tc_call(0x8c02bbc2u, &a);

    /* jsr 0x8c02872c: r4 = [r11+0x710], fr4 = 1.0 */
    a = make_args(rd32(r11 + 0x710u), 0u, r13, r9,
                  1.0f, rdf32(0x8c02c0f4u), rdf32(0x8c02c0f0u), rdf32(0x8c02c0ecu),
                  r12, r13);
    (void)tc_call(0x8c02872cu, &a);

    /* tst r3,r2 with r2 = [0x8c0a5a6c], r3 = 0x01000000; bt/s skips the block below when the bit is clear */
    if ((rd32(0x8c0a5a6cu) & 0x01000000u) != 0u) {
        r10 = 0xffff0000u;

        a = make_args(rd32(r11 + 0x714u), 0u, 1u, r10,
                      1.0f, rdf32(0x8c02c0f4u), rdf32(0x8c02c108u), rdf32(0x8c02c0ecu),
                      r12, r13);
        (void)tc_call(0x8c02872cu, &a);

        a = make_args(rd32(r11 + 0x718u), 0u, 1u, r10,
                      rdf32(0x8c02c110u), rdf32(0x8c02c0f4u), rdf32(0x8c02c10cu), rdf32(0x8c02c0ecu),
                      r12, r13);
        (void)tc_call(0x8c02872cu, &a);

        a = make_args(rd32(r11 + 0x71cu), 0u, 1u, r10,
                      rdf32(0x8c02c110u), rdf32(0x8c02c0f4u), rdf32(0x8c02c114u), rdf32(0x8c02c0ecu),
                      r12, r13);
        (void)tc_call(0x8c02872cu, &a);

        a = make_args(rd32(r11 + 0x720u), 0u, 1u, r10,
                      rdf32(0x8c02c110u), rdf32(0x8c02c0f4u), rdf32(0x8c02c118u), rdf32(0x8c02c0ecu),
                      r12, r13);
        (void)tc_call(0x8c02872cu, &a);

        /* jsr 0x8c02aa20 with r4 = 0, fr4 = 1.0 */
        a = make_args(0u, 0u, 1u, r10,
                      1.0f, rdf32(0x8c02c0f4u), rdf32(0x8c02c118u), rdf32(0x8c02c0ecu),
                      0u, 0u);
        (void)tc_call(0x8c02aa20u, &a);

        r10 = 0x8c0cabc0u;

        a = make_args(rd32(r11 + 0x664u), 0u, 4u, r9,
                      rdf32(0x8c02c124u),
                      (f32)(s32)(rd32(r10) + 0x32u),
                      (f32)(s32)(rd32(r10 + 4u) + 0x3cu),
                      rdf32(0x8c02c0ecu),
                      r12, r13);
        (void)tc_call(0x8c02872cu, &a);

        a = make_args(rd32(r11 + 0x668u), 0u, 0u, r9,
                      rdf32(0x8c02c124u),
                      (f32)(s32)(rd32(r10) + 0x37u),
                      (f32)(s32)(rd32(r10 + 4u) + 0x3cu),
                      rdf32(0x8c02c0ecu),
                      r12, r13);
        (void)tc_call(0x8c02872cu, &a);
    }

    /* LAB_8c02c0b6: jsr 0x8c02855e with stack word s0 = 0x7fffffff */
    a = make_args(0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f, 0x7fffffffu, 0u);
    (void)tc_call(0x8c02855eu, &a);

    /* jmp 0x8c0511a2 (tail call): r4 = [r15] = 0x7fffffff, fr4..fr8 from the literal pool */
    a = make_args(0x7fffffffu, 0u, 0u, r9,
                  rdf32(0x8c02c2e4u), rdf32(0x8c02c13cu), rdf32(0x8c02c138u), rdf32(0x8c02c134u),
                  rd32(0x8cffe000u), rd32(0x8cffe004u));
    a.fr[4] = rdf32(0x8c02c130u);
    (void)tc_call(0x8c0511a2u, &a);
}
