#include "tc_rt.h"

void fn_8c046f24(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    /* r15 is 0x8cffe000 at entry; the frame base is below the 0x10-byte save area
       (r13, r12, r11, PR) and the 0x18-byte locals area. The saved-register words
       themselves are not written here: they hold the caller's values, which are not
       inputs of this function. */
    u32 frame = 0x8cffe000u - 0x28u;
    u32 global_ptr = 0x8c0c78a0u;
    u32 obj;
    u32 cnt;
    u32 r_obj;
    u32 t_val;
    u32 w0;
    u32 w1;
    u32 w2;
    u32 x0;
    u32 x1;
    u32 x2;
    f32 fa;
    f32 fb;
    f32 fc;
    TcArgs a1 = {0};
    TcArgs a2 = {0};
    TcArgs a3 = {0};
    TcArgs a4 = {0};

    /* 8c046f36..8c046f3e: spill param_3, param_4, param_5 */
    wr32(frame + 0x14u, param_3);
    wr32(frame + 0x04u, param_4);
    wr32(frame + 0x10u, param_5);

    /* 8c046f3c..8c046f48: ++*(u32 *)(*(u32 *)(*0x8c0c78a0 + 204)) */
    obj = rd32(global_ptr);
    cnt = rd32(obj + 0xccu);
    wr32(frame + 0x0cu, cnt);
    wr32(cnt, rd32(cnt) + 1u);

    /* 8c046f4a..8c046f52: call 8c044840(param_2 + 16, param_5, param_4) */
    a1.r[0] = param_2 + 0x10u;
    a1.r[1] = param_5;
    a1.r[2] = param_4;
    tc_call(0x8c044840u, &a1);

    /* 8c046f54..8c046f5c: fa = call 8c0612e4(param_2 + 16); spill fa */
    a2.r[0] = param_2 + 0x10u;
    fa = tc_callf(0x8c0612e4u, &a2);
    wrf32(frame, fa);

    /* 8c046f5e..8c046f6a: fb = fsrra(fa); spill fb at frame+8 */
    fb = sh4_fsrra(fa);
    wrf32(frame + 0x08u, fb);

    /* 8c046f6c..8c046f70: call 8c044806(param_2 + 16, param_2 + 16, fr4 = fb) */
    a3.r[0] = param_2 + 0x10u;
    a3.r[1] = param_2 + 0x10u;
    a3.fr[0] = fb;
    tc_call(0x8c044806u, &a3);

    /* 8c046f74..8c046f8a: *param_2 = param_3; copy 3 words from param_4 to param_2+4..+12 */
    wr32(param_2, param_3);
    x0 = rd32(param_4);
    x1 = rd32(param_4 + 4u);
    wr32(param_2 + 4u, x0);
    wr32(param_2 + 8u, x1);
    x2 = rd32(param_4 + 8u);
    wr32(param_2 + 12u, x2);

    /* 8c046f8c..8c046f9e: fc = fa * fb; store fc at +28 and +32; zero at +48 */
    fa = rdf32(frame);
    fb = rdf32(frame + 0x08u);
    fc = fa * fb;
    wrf32(param_2 + 0x1cu, fc);
    wrf32(param_2 + 0x20u, fc);
    wr32(param_2 + 0x30u, 0u);

    /* 8c046fa0..8c046faa: ++*(u32 *)(*(u32 *)(*0x8c0c78a0 + 204)) */
    obj = rd32(global_ptr);
    cnt = rd32(obj + 0xccu);
    wr32(cnt, rd32(cnt) + 1u);

    /* 8c046faa..8c046fac: r_obj = *(u32 *)(*0x8c0c78a0 + 204) */
    obj = rd32(global_ptr);
    r_obj = rd32(obj + 0xccu);

    /* 8c046fae..8c046fb0: stack pushes of r12 (= param_2) and r5 (= 0x8c046b2a) */
    wr32(frame - 4u, param_2);
    wr32(frame - 8u, 0x8c046b2au);

    /* 8c046fb2..8c046fbe: t_val = *(u32 *)(r_obj + 0x44); pushed as stack arg */
    t_val = rd32(r_obj + 0x44u);
    wr32(frame - 12u, t_val);

    /* 8c046fc4..8c046fd8: outgoing stack words built from param_2 */
    x0 = rd32(param_2 + 16u);
    x1 = rd32(param_2 + 20u);
    wr32(frame - 24u, x0);
    wr32(frame - 20u, x1);
    x2 = rd32(param_2 + 24u);
    wr32(frame - 16u, x2);

    /* 8c046fd4..8c046fdc: more outgoing stack words built from param_2 */
    w0 = rd32(param_2 + 4u);
    w1 = rd32(param_2 + 8u);
    wr32(frame - 36u, w0);
    wr32(frame - 32u, w1);
    w2 = rd32(param_2 + 12u);
    wr32(frame - 28u, w2);

    /* 8c046fe0: fr4 = *(f32 *)(param_2 + 28) */
    fc = rdf32(param_2 + 0x1cu);

    /* 8c046fe6..8c046fec: call 8c060808(r_obj + 12, r_obj + 48, r6, r7, s0..s7, fr4) */
    a4.r[0] = r_obj + 12u;
    a4.r[1] = r_obj + 48u;
    a4.r[2] = rd32(r_obj + 0x3cu);
    a4.r[3] = rd32(r_obj + 0x40u);
    a4.fr[0] = fc;
    a4.s[0] = w0;
    a4.s[1] = w1;
    a4.s[2] = w2;
    a4.s[3] = x0;
    a4.s[4] = x1;
    a4.s[5] = x2;
    a4.s[6] = t_val;
    a4.s[7] = 0x8c046b2au;
    tc_call(0x8c060808u, &a4);
}
