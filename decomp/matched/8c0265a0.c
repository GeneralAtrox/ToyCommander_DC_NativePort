#include "tc_rt.h"

/* The global pointer at 0x8c0c78a0. The original reloads it from memory at each use, so do the same. */
static u32 load_gp(void)
{
    return rd32(0x8c0c78a0);
}

void fn_8c0265a0(u32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 s;
    u32 p;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 macl;

    s = rd32(rd32(0x8c0c78a0) + 0xd4);
    r3 = rd32(s);
    if ((s32)r3 < 149) {
        /* 8c0265d0: pushes 149, *s, param_1, 0x8c09f7ac; r15 = frame - 16 at the call */
        args.r[0] = 0x8c09f79c;
        args.r[1] = 0x58;
        args.s[0] = 0x8c09f7ac;
        args.s[1] = param_1;
        args.s[2] = r3;
        args.s[3] = 149;
        tc_call(0x8c0163e6, &args);
    } else if ((s32)r3 > 149) {
        /* 8c026600: pushes param_1, 149, 0x8c09f7f8; r15 = frame - 12 at the call */
        args.r[0] = 0x8c09f79c;
        args.r[1] = 0x5d;
        args.s[0] = 0x8c09f7f8;
        args.s[1] = 149;
        args.s[2] = r3;
        args.s[3] = param_1;
        tc_call(0x8c0163e6, &args);
    }

    /* 8c026606: r15 is back at the frame, so @(0,r15) is param_1 for the calls below */
    args.s[0] = param_1;
    r2 = rd32(s + 0x4);
    p = load_gp();
    r1 = rd32(s + 0x8);
    wr32(p, r2);
    wr32(p + 0x4, r1);
    r2 = rd32(s + 0xc);
    wr32(p + 0x8, r2);
    r3 = rd32(s + 0x10);
    p = load_gp();
    wr32(p + 0x10, r3);

    /* 8c02661a */
    r3 = rd32(s + 0x14);
    p = load_gp();
    wr32(p + 0x144, r3);

    /* 8c026622 */
    p = load_gp();
    r1 = rd32(s + 0x18);
    r3 = rd32(p + 0xd4) + r1;
    wr32(p + 0x148, r3);

    /* 8c026632 */
    r3 = rd32(s + 0x1c);
    p = load_gp();
    wr32(p + 0x14c, r3);

    /* 8c02663a */
    p = load_gp();
    r1 = rd32(s + 0x20);
    r3 = rd32(p + 0xd4) + r1;
    wr32(p + 0x150, r3);

    /* 8c02664c: call 8c026570(P+0x150, P+0x14c) */
    args.r[0] = rd32(load_gp() + 0x150);
    args.r[1] = rd32(load_gp() + 0x14c);
    tc_call(0x8c026570, &args);

    /* 8c026658 */
    r3 = rd32(s + 0x24);
    p = load_gp();
    wr32(p + 0x154, r3);
    p = load_gp();
    r1 = rd32(s + 0x28);
    r3 = rd32(p + 0xd4) + r1;
    wr32(p + 0x15c, r3);

    /* 8c026670: call 8c049884() */
    tc_call(0x8c049884, &args);

    /* 8c026676 */
    r3 = rd32(s + 0x2c);
    p = load_gp();
    wr32(p + 0x160, r3);

    /* 8c02667e */
    p = load_gp();
    r1 = rd32(s + 0x30);
    r3 = rd32(p + 0xd4) + r1;
    wr32(p + 0x168, r3);

    /* 8c026690 */
    r3 = rd32(s + 0x34);
    p = load_gp();
    wr32(p + 0x164, r3);

    /* 8c026696 */
    p = load_gp();
    r1 = rd32(p + 0xdc);
    wr32(p + 0x16c, r1);

    /* 8c0266a4: call 8c04efa8(P+0x16c, P+0x168 + (P+0x160 << 2), P+0x164) */
    args.r[2] = rd32(load_gp() + 0x164);
    p = load_gp();
    r2 = rd32(p + 0x160) << 2;
    args.r[1] = rd32(p + 0x168) + r2;
    args.r[0] = rd32(load_gp() + 0x16c);
    tc_call(0x8c04efa8, &args);

    /* 8c0266c2: call 8c026588(P+0x168, P+0x160, P+0x16c) */
    args.r[2] = rd32(load_gp() + 0x16c);
    args.r[1] = rd32(load_gp() + 0x160);
    args.r[0] = rd32(load_gp() + 0x168);
    tc_call(0x8c026588, &args);

    /* 8c0266d6 */
    p = load_gp();
    r3 = rd32(p + 0x164);
    r1 = rd32(p + 0xdc) + r3;
    wr32(p + 0xdc, r1);

    /* 8c0266e8 */
    r3 = rd32(s + 0x38);
    p = load_gp();
    wr32(p + 0x170, r3);

    /* 8c0266f0 */
    p = load_gp();
    r1 = rd32(s + 0x3c);
    r3 = rd32(p + 0xd4) + r1;
    wr32(p + 0x174, r3);

    /* 8c026702: call 8c026570(P+0x174, P+0x170) */
    args.r[1] = rd32(load_gp() + 0x170);
    args.r[0] = rd32(load_gp() + 0x174);
    tc_call(0x8c026570, &args);

    /* 8c02670e */
    r3 = rd32(s + 0x40);
    p = load_gp();
    wr32(p + 0x178, r3);

    /* 8c026718 */
    p = load_gp();
    r1 = rd32(s + 0x44);
    r3 = rd32(p + 0xd4) + r1;
    wr32(p + 0x17c, r3);

    /* 8c02672c: call 8c026570(P+0x17c, P+0x178) */
    args.r[1] = rd32(load_gp() + 0x178);
    args.r[0] = rd32(load_gp() + 0x17c);
    tc_call(0x8c026570, &args);

    /* 8c026738 */
    r3 = rd32(s + 0x48);
    p = load_gp();
    wr32(p + 0xa4, r3);

    /* 8c026742 */
    p = load_gp();
    r1 = rd32(s + 0x4c);
    r3 = rd32(p + 0xd4) + r1;
    wr32(p + 0xa8, r3);

    /* 8c026756: call 8c026570(P+0xa8, P+0xa4) */
    args.r[1] = rd32(load_gp() + 0xa4);
    args.r[0] = rd32(load_gp() + 0xa8);
    tc_call(0x8c026570, &args);

    /* 8c026762 */
    r3 = rd32(s + 0x50);
    p = load_gp();
    wr32(p + 0x180, r3);

    /* 8c0267a0 */
    p = load_gp();
    r1 = rd32(s + 0x54);
    r3 = rd32(p + 0xd4) + r1;
    wr32(p + 0x184, r3);

    /* 8c0267b4: call 8c026570(P+0x184, P+0x180) */
    args.r[1] = rd32(load_gp() + 0x180);
    args.r[0] = rd32(load_gp() + 0x184);
    tc_call(0x8c026570, &args);

    /* 8c0267c0: call 8c03bde6() */
    tc_call(0x8c03bde6, &args);

    /* 8c0267c6 */
    r2 = rd32(s + 0x58);
    p = load_gp();
    wr32(p + 0x188, r2);

    /* 8c0267d0 */
    p = load_gp();
    r1 = rd32(s + 0x5c);
    r2 = rd32(p + 0xd4) + r1;
    wr32(p + 0x18c, r2);

    /* 8c0267e4: call 8c026570(P+0x18c, P+0x188) */
    args.r[1] = rd32(load_gp() + 0x188);
    args.r[0] = rd32(load_gp() + 0x18c);
    tc_call(0x8c026570, &args);

    /* 8c0267f0: call 8c0397d0() */
    tc_call(0x8c0397d0, &args);

    /* 8c0267f6 */
    p = load_gp();
    r1 = rd32(s + 0x60);
    r2 = rd32(p + 0xd4) + r1;
    wr32(p + 0xc0, r2);

    /* 8c02680c */
    p = load_gp();
    r1 = rd32(p + 0xc0) + 0x5c;
    wr32(p + 0xc4, r1);

    /* 8c02681c */
    p = load_gp();
    r1 = rd32(p + 0xc0);
    r1 = rd32(0x58 + r1);
    macl = 0x174 * r1;
    r2 = rd32(p + 0xc4);
    wr32(p + 0xc8, macl + r2);

    /* 8c02683a */
    p = load_gp();
    r1 = rd32(p + 0xdc);
    wr32(p + 0x1c8, r1);

    /* 8c026844 */
    r2 = rd32(s + 0x6c);
    p = load_gp();
    wr32(p + 0x190, r2);

    /* 8c02684e */
    r2 = rd32(s + 0x68);
    p = load_gp();
    wr32(p + 0x194, r2);

    /* 8c026858 */
    r2 = rd32(s + 0x70);
    p = load_gp();
    wr32(p + 0x198, r2);

    /* 8c026862 */
    r2 = rd32(s + 0x74);
    p = load_gp();
    wr32(p + 0x1a4, r2);

    /* 8c02686c */
    r2 = rd32(s + 0x78);
    p = load_gp();
    wr32(p + 0x1a8, r2);

    /* 8c026876 */
    r2 = rd32(s + 0x7c);
    p = load_gp();
    wr32(p + 0x19c, r2);

    /* 8c026880 */
    r2 = rd32(s + 0x80);
    p = load_gp();
    wr32(p + 0x1a0, r2);

    /* 8c02688a */
    r2 = rd32(s + 0x84);
    p = load_gp();
    wr32(p + 0x1ac, r2);
}
