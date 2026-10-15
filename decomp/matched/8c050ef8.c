#include "tc_rt.h"

void fn_8c050ef8(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    /* r15 is 0x8cffe000 at entry; the 0x18-byte frame sits 0x1c below it
       (the saved r13 is at 0x8cffe000 - 4). */
    u32 frame = 0x8cffe000u - 0x1cu;
    u32 a = param_r4;
    u32 b = param_r5;
    u32 c = param_r6;
    f32 s = param_fr4;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 u0;
    f32 u1;
    f32 u2;
    f32 f;
    s32 x;
    s32 y;

    t0 = s * rdf32(c);
    t1 = s * rdf32(c + 4);
    t2 = s * rdf32(c + 8);
    wrf32(frame + 0x14, t2);
    wrf32(frame + 0x10, t1);
    wrf32(frame + 0xc, t0);
    wr32(frame, frame + 0xc);

    u0 = rdf32(b) + t0;
    u1 = rdf32(b + 4) + t1;
    u2 = rdf32(b + 8) + t2;
    wrf32(a + 8, u2);
    wrf32(a + 4, u1);
    wrf32(a, u0);

    f = s * (f32)(s32)(s16)rd16(c + 12);
    wr16(frame + 4, (u16)sh4_ftrc(f));
    f = s * (f32)(s32)(s16)rd16(c + 14);
    wr16(frame + 6, (u16)sh4_ftrc(f));
    f = s * (f32)(s32)(s16)rd16(c + 16);
    wr16(frame + 8, (u16)sh4_ftrc(f));

    x = (s32)(s16)rd16(b + 12);
    y = (s32)(s16)rd16(frame + 4);
    wr16(a + 12, (u16)(x + y));

    x = (s32)(s16)rd16(frame + 6);
    y = (s32)(s16)rd16(b + 14);
    wr16(a + 14, (u16)(y + x));

    x = (s32)(s16)rd16(frame + 8);
    y = (s32)(s16)rd16(b + 16);
    wr16(a + 16, (u16)(x + y));
}
