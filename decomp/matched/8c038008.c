#include "tc_rt.h"

void fn_8c038008(u32 param_2)
{
    TcArgs a = {0};
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r12;
    u32 r13;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    r13 = 0;
    r12 = rd32(param_2 + 264);

    if ((rd32(param_2 + 100) & 0x4000) != 0) {
        r4 = rd32(0x8c0a76c4);
        fr3 = (f32)(s32)r4;
        if ((s32)r4 < 0) {
            fr3 = fr3 + 4294967296.0f;
        }
        r0 = rd32(param_2);
        fr2 = (f32)(s32)r0;
        if ((s32)r0 < 0) {
            fr2 = fr2 + 4294967296.0f;
        }
        fr1 = rdf32(0x8c038138);
        fr2 = fr2 + fr1;
        if (!(fr3 > fr2)) {
            r0 = rd32(param_2);
            r4 = r4 - r0;
            fr3 = (f32)(s32)r4;
            if ((s32)r4 < 0) {
                fr3 = fr3 + 4294967296.0f;
            }
            fr0 = 1.0f;
            fr2 = rdf32(0x8c03813c);
            fr1 = rdf32(0x8c038140);
            r13 = 1;
            fr3 = fr3 * fr2;
            fr3 = -fr3;
            fr3 = fr3 + fr0;
            fr3 = fr3 * fr1;
            wrf32(0x8c0fc3ac, fr3);
            wr32(0x8c0fc3a8, 0x8c0d5520);
        }
    }

    r3 = rd32(r12 + 0x34);
    if (r3 == 0) {
        goto L_822e;
    }
    if ((rd32(param_2 + 100) & 0x8) == 0) {
        goto L_822e;
    }
    if ((rd32(param_2 + 100) & 0x20) != 0) {
        r4 = rd32(param_2 + 268);
        r3 = rd32(r4 + 276);
        if (r3 != 0) {
            a.r[0] = param_2;
            r0 = tc_call(0x8c040000, &a);
            if (r0 != 0) {
                r13 = 1;
                wr32(0x8c0fc3a8, 0x8c0d5554);
                r2 = rd32(0x8c0a76c4);
                a.r[0] = 100u * r2;
                fr0 = tc_callf(0x8c0611c8, &a);
                fr3 = fr0;
                fr2 = rdf32(0x8c038154);
                fr0 = fr2;
                fr2 = fr0 * fr3 + fr2;
                wrf32(0x8c0fc3ac, fr2);
            }
        }
    }

    a.r[0] = r12;
    a.r[1] = param_2 + 4;
    tc_call(0x8c039320, &a);
    a.r[0] = r12;
    r0 = tc_call(0x8c060578, &a);
    if (r0 == 0) {
        goto L_822e;
    }
    a.r[0] = param_2 + 4;
    r0 = tc_call(0x8c038e72, &a);
    if (r0 == 0) {
        goto L_822e;
    }

    r4 = rd32(param_2 + 100);
    if ((r4 & 0x01000000) != 0 && (r4 & 0x80) == 0 && r13 == 0) {
        r4 = rd32(param_2 + 268);
        r3 = rd32(r4 + 140);
        a.r[0] = r12;
        a.r[1] = (r3 == 0) ? 1u : 0u;
        tc_call(0x8c05d386, &a);
        goto L_822e;
    }

    r0 = rd32(param_2 + 100);
    if ((r0 & 0x10) != 0) {
        a.r[0] = 0;
        tc_call(0x8c053f54, &a);
        tc_call(0x8c025ca0, &a);
        a.r[0] = r12;
        a.r[1] = 2;
        tc_call(0x8c05d42c, &a);
        goto L_822e;
    }

    a.r[0] = 0;
    tc_call(0x8c053f54, &a);
    tc_call(0x8c025ca0, &a);
    a.r[0] = param_2 + 164;
    tc_call(0x8c045d54, &a);

    r6 = rd32(param_2 + 268);
    r0 = rd32(param_2 + 100);
    if ((r0 & 0x40000) != 0) {
        r13 = 1;
        r5 = 0x8c0d5588;
        fr6 = rdf32(r6 + 156);
        fr4 = rdf32(r6 + 152);
        fr5 = rdf32(r6 + 148);
        wrf32(r5 + 12, fr6);
        wrf32(r5 + 8, fr4);
        wrf32(r5 + 4, fr5);
        r3 = rd32(r5 + 4);
        r2 = rd32(r5 + 8);
        wr32(r5 + 16, r3);
        wr32(r5 + 20, r2);
        r3 = rd32(r5 + 12);
        wr32(r5 + 24, r3);
        fr3 = rdf32(r6 + 144);
        wrf32(r5 + 44, fr3);
        wr32(0x8c0fc3a8, r5);
        fr3 = rdf32(r6 + 160);
        wrf32(0x8c0fc3ac, fr3);
    }

    r3 = rd32(r6 + 140);
    r5 = 0;
    if (r3 == 0) {
        r5 = 1;
    }
    r3 = rd32(0x8c0a5ac4);
    if (r3 != 0) {
        r5 |= 2;
    } else {
        r0 = rd32(param_2 + 100);
        if ((r0 & 0x80) == 0) {
            r3 = rd32(0x8c0a5b6c);
            if (r3 == 0) {
                r5 |= 2;
            }
        }
    }
    a.r[0] = r12;
    a.r[1] = r5;
    tc_call(0x8c05d42c, &a);

L_822e:
    if (r13 != 0) {
        fr3 = 0.0f;
        wr32(0x8c0fc3a8, 0);
        wrf32(0x8c0fc3ac, fr3);
    }
}
