#include "tc_rt.h"

void fn_8c028ab8(void)
{
    /* r15 after the prologue: entry r15 0x8cffe000, 7 saved words (0x1c), then add #-0x18 */
    u32 sp = 0x8cffdfcc;
    u32 ret;
    u32 r12;

    /* 8 bytes of global 0x8c09f958 copied to @(0x10,r15) */
    wr32(sp + 0x10, rd32(0x8c09f958));
    wr32(sp + 0x14, rd32(0x8c09f95c));

    /* call 0x8c017e20: r4 = 0, r5 = 0xff000000, r6 = 300 */
    {
        TcArgs a = {{0, 0xff000000u, 300, 0}, {0}, {0}};
        (void)tc_call(0x8c017e20, &a);
    }

    wr32(sp, 0x8c0d3754);

    do {
        /* poll through the pointer at 0x8c0fc460 until it returns non-zero */
        do {
            TcArgs none = {{0}, {0}, {0}};
            ret = tc_call(rd32(0x8c0fc460), &none);
        } while (ret == 0);

        /* call 0x8c04f42e */
        {
            TcArgs none = {{0}, {0}, {0}};
            (void)tc_call(0x8c04f42e, &none);
        }

        wr32(sp + 4, 0xffb9bcdc);
        wrf32(sp + 0xc, rdf32(0x8c028bc8));
        /* delay slot of jsr 0x8c0553fc: stored before the call */
        wrf32(sp + 8, rdf32(0x8c028bcc));

        /* call 0x8c0553fc: r4 = 0x8c0fc4ec */
        {
            TcArgs a = {{0x8c0fc4ecu, 0, 0, 0}, {0}, {0}};
            (void)tc_call(0x8c0553fc, &a);
        }

        /* call 0x8c029034: r4 = &local_24, r5 = @(4,r15), r6, r7, fr4 = @(8), fr5 = @(0xc) */
        {
            TcArgs a = {{sp + 0x10, rd32(sp + 4), 0xff1031c9u, 0xff04192eu},
                        {rdf32(sp + 8), rdf32(sp + 0xc)},
                        {0}};
            (void)tc_call(0x8c029034, &a);
        }

        /* two stack pushes: 1, then 0xffff6600 (s1 = 1, s0 = 0xffff6600) */
        wr32(sp - 4, 1);
        wr32(sp - 8, 0xffff6600u);

        /* call 0x8c02872c: r4 = *(*(sp)), r5 = 0, r6 = 1, r7 = 0xffffe700 */
        {
            TcArgs a = {{rd32(rd32(sp)), 0, 1, 0xffffe700u},
                        {1.0f, rdf32(0x8c028be0), rdf32(0x8c028bdc), rdf32(0x8c028bd8)},
                        {0xffff6600u, 1, 0, 0, 0, 0, 0, 0}};
            (void)tc_call(0x8c02872c, &a);
        }

        /* call 0x8c029308: r4 = 0x8c0d20ac, r5 = @(0x10,r13), r6 = -1, r7 = 0 */
        {
            TcArgs a = {{0x8c0d20acu, rd32(0x8c0d20bc), 0xffffffffu, 0},
                        {rdf32(0x8c028bec), 0.0f, rdf32(0x8c028be8), rdf32(0x8c028be4), rdf32(0x8c028bd8)},
                        {0}};
            (void)tc_call(0x8c029308, &a);
        }

        /* call 0x8c017e88, then call through the pointer at 0x8c0fc464 */
        {
            TcArgs none = {{0}, {0}, {0}};
            r12 = tc_call(0x8c017e88, &none);
            (void)tc_call(rd32(0x8c0fc464), &none);
        }
    } while (r12 != 1);
}
