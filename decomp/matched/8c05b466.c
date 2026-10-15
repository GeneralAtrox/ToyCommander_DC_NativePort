#include "tc_rt.h"

static void call_3(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs args = { { r4, r5, r6, 0 } };
    (void)tc_call(target, &args);
}

static void call_2(u32 target, u32 r4, u32 r5)
{
    TcArgs args = { { r4, r5, 0, 0 } };
    (void)tc_call(target, &args);
}

static void call_f(u32 target, u32 r4)
{
    TcArgs args = { { r4, 0, 0, 0 } };
    (void)tc_callf(target, &args);
}

void fn_8c05b466(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4)
{
    u32 cmd_ptr = rd32(param_r5);
    u32 cmd = rd8(cmd_ptr);
    u32 q = rd32(param_r4);

    wr16(q, rd16(cmd_ptr));
    wr16(q + 2, rd16(cmd_ptr + 2));
    wr32(param_r4, rd32(param_r4) + 4);
    wr32(param_r5, rd32(param_r5) + 4);

    if (cmd == 0) {
        u32 dst = rd32(param_r4);
        u32 src = rd32(param_r5);
        f32 f5;
        f32 f6;
        f32 f4;

        call_3(0x8c063198, dst, param_r6, src);
        wrf32(dst + 0xc, rdf32(src + 0xc) * param_fr4);
        call_3(0x8c063198, dst + 0x10, param_r6, src + 0x10);
        call_f(0x8c0613cc, param_r7);
        call_2(0x8c061bc8, dst + 0x1c, src + 0x1c);
        call_2(0x8c061bc8, dst + 0x28, src + 0x28);
        call_2(0x8c061bc8, dst + 0x34, src + 0x34);
        f5 = rdf32(src + 0x40) * param_fr4;
        f6 = rdf32(src + 0x44) * param_fr4;
        f4 = rdf32(src + 0x48) * param_fr4;
        wrf32(dst + 0x48, f4);
        wrf32(dst + 0x44, f6);
        wrf32(dst + 0x40, f5);
        wr32(param_r4, dst + 0x4c);
        wr32(param_r5, src + 0x4c);
    } else if (cmd == 1) {
        u32 src = rd32(param_r5);
        u32 dst = rd32(param_r4);

        call_3(0x8c063198, dst, param_r6, src);
        wrf32(dst + 0xc, rdf32(src + 0xc) * param_fr4);
        wr32(param_r4, dst + 0x10);
        wr32(param_r5, src + 0x10);
    } else if (cmd == 2) {
        u32 src = rd32(param_r5);
        u32 dst = rd32(param_r4);

        call_3(0x8c063198, dst, param_r6, src);
        wrf32(dst + 0xc, rdf32(src + 0xc) * param_fr4);
        call_f(0x8c061498, param_r6);
        call_2(0x8c061bbc, dst + 0x10, src + 0x10);
        call_2(0x8c061bbc, dst + 0x1c, src + 0x1c);
        wrf32(dst + 0x28, rdf32(src + 0x28) * param_fr4);
        wrf32(dst + 0x2c, rdf32(src + 0x2c) * param_fr4);
        wr32(param_r4, dst + 0x30);
        wr32(param_r5, src + 0x30);
    } else if (cmd == 3) {
        u32 src = rd32(param_r5);
        u32 dst = rd32(param_r4);
        u32 off;

        call_3(0x8c063198, dst, param_r6, src);
        wrf32(dst + 0xc, rdf32(src + 0xc) * param_fr4);
        call_f(0x8c061498, param_r6);

        off = 0;
        do {
            call_2(0x8c061bbc, dst + 0x10 + off, src + 0x10 + off);
            off += 0xc;
            call_2(0x8c061bbc, dst + 0x10 + off, src + 0x10 + off);
            off += 0xc;
        } while (off < 0x60);

        call_f(0x8c0613cc, param_r7);

        off = 0;
        do {
            call_2(0x8c061bc8, dst + 0x70 + off, src + 0x70 + off);
            off += 0xc;
            call_2(0x8c061bc8, dst + 0x70 + off, src + 0x70 + off);
            off += 0xc;
            call_2(0x8c061bc8, dst + 0x70 + off, src + 0x70 + off);
            off += 0xc;
        } while (off < 0x48);

        wr32(param_r4, dst + 0xb8);
        wr32(param_r5, src + 0xb8);
    }
}
