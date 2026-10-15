#include "tc_rt.h"

/* Stack words the callee sees at @(0,r15)..@(28,r15) when the call is made. */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 n;

    for (n = 0; n < 8; n++) {
        args->s[n] = rd32(sp + 4 * n);
    }
}

u32 fn_8c033026(void)
{
    /* r15 = 0x8cffe000 at entry; after the pushes, add #-0x10 leaves r15 = 0x8cffdfe0. */
    u32 sp = 0x8cffdfe0u;
    u32 base = 0x8c0d5298u;
    u32 dst = 0x8c0c902cu;
    TcArgs args = {0};
    u32 size;
    u32 ret;
    u32 flag;
    u32 i;
    u32 j;
    u32 k;
    u32 m;
    u32 p;
    u32 q;

    wr32(0x8c0a72acu, 0);

    /* Copy the 10-byte "TOY_COMM." string onto the frame. */
    wr32(sp + 0, rd32(0x8c09fb08u));
    wr32(sp + 4, rd32(0x8c09fb0cu));
    wr16(sp + 8, rd16(0x8c09fb10u));

    args.r[0] = sp;
    args.r[1] = 0x8c0a72a4u;
    set_stack_args(&args, sp);
    tc_call(0x8c0682e4u, &args);

    size = (rd32(0x8c0d644cu) + 3u) & 0xfffffffcu;

    wr32(sp - 4u, 0);   /* mov.l r12,@-r15 */
    args.r[0] = rd32(0x8c0a7298u);
    args.r[1] = sp;
    args.r[2] = size;
    args.r[3] = 0;
    set_stack_args(&args, sp - 4u);
    ret = tc_call(0x8c06784cu, &args);

    if (ret != 1024u) {
        return 0;
    }

    args.r[0] = size;
    set_stack_args(&args, sp);
    ret = tc_call(0x8c067bd8u, &args);

    args.r[0] = base;
    args.r[1] = ret;
    args.r[2] = 0x180u;
    set_stack_args(&args, sp);
    tc_call(0x8c04efa8u, &args);

    wr16(0x8c0a5a5cu, rd16(base + 220u));

    args.r[0] = 0x8c0c7dc4u;
    args.r[1] = base + 204u;
    args.r[2] = 16u;
    set_stack_args(&args, sp);
    tc_call(0x8c04efa8u, &args);

    flag = rd8(base + 222u);
    wr32(0x8c0a6018u, flag);
    wr32(0x8c0a6014u, flag);
    wr32(0x8c0a5b04u, rd8(base + 223u));
    wr32(0x8c0a4138u, rd8(base + 224u));
    wr32(0x8c0a413cu, rd8(base + 225u));
    wr32(0x8c0a4140u, rd8(base + 226u));

    args.r[0] = rd32(0x8c0a6018u);
    set_stack_args(&args, sp);
    tc_call(0x8c03d84cu, &args);

    /* 7x7 copy: dst[80*k + 0x20] = base[28*i + 4*j], k = 8*(i+1) + j. */
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            k = 8u * (i + 1u) + j;
            wr32(dst + 80u * k + 0x20u, rd32(base + 28u * i + 4u * j));
        }
    }

    /* Two more entries, two per iteration: p advances by 2, q by 8. */
    p = 64u;
    q = 196u;
    m = 0;
    do {
        wr32(dst + 80u * p + 0x20u, rd32(base + q));
        wr32(dst + 80u * (p + 1u) + 0x20u, rd32(base + q + 4u));
        m += 2u;
        p += 2u;
        q += 8u;
    } while (m < 2u);

    flag = rd8(base + 227u);
    if (flag >= 1u) {
        wr32(0x8c0a5a60u, rd32(base + 240u));
        wr32(0x8c0a603cu, rd32(base + 228u));
    } else {
        wr32(0x8c0a5a60u, 0);
        wr32(0x8c0a603cu, 0);
    }

    wr32(0x8c0a6040u, 0xfffffff6u);
    wr32(0x8c0a6044u, 0xfffffff6u);
    return 1;
}
