#include "tc_rt.h"

static f32 fabs_f32(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    if (x == 0.0f) {
        return 0.0f;
    }
    return x;
}

f32 fn_8c04b4ac(s32 param_r4)
{
    /* r15 is 0x8cffe000 at entry; the prologue (mov.l r13,@-r15; sts.l PR,@-r15; add #-0xc,r15)
       leaves it at 0x8cffdfec. Locals: @(0,r15) = r15, @(4,r15) = r15+4, @(8,r15) = r15+8.
       The saved r13 and PR slots are not written: their entry values are not visible here. */
    u32 r13 = (u32)param_r4;
    u32 r15 = 0x8cffdfec;
    TcArgs args = {0};
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e1;
    f32 e2;
    f32 e3;
    f32 k;
    f32 m;
    f32 t;

    wrf32(r15 + 8, 0.0f);
    if (rd32(r13 + 0x10) != 0) {
        b = rdf32(r13 + 0x14);
        wrf32(r15, b);
        if (rdf32(r15) > rdf32(0x8c04b5b4)) {
            args.r[0] = r13 + 0x3c;
            (void)tc_call(0x8c063588, &args);

            d = rdf32(r15);
            a = rdf32(0x8c0a7554);
            a = a / d;
            wrf32(r15, a);

            args.r[0] = r13 + 0x24;
            e1 = tc_callf(0x8c061270, &args);

            d = rdf32(r15);
            c = rdf32(0x8c04b5c0);
            t = e1 * d;
            t = -t;
            t = t + c;
            wrf32(r15 + 4, t);

            k = rdf32(0x8c04b5c4);
            if (t > k) {
                args.r[0] = 0x8c0df1b4;
                e2 = tc_callf(0x8c061270, &args);

                d = rdf32(r15);
                c = rdf32(0x8c04b5c0);
                t = d * e2;
                c = t + c;

                a = rdf32(r15 + 4);
                k = rdf32(0x8c04b5cc);
                c = c / a;
                c = fabs_f32(c);
                m = c;
                if (k > m) {
                    m = k;
                } else {
                    k = rdf32(0x8c04b5d0);
                    if (m > k) {
                        m = k;
                    }
                }

                b = 1.0f;
                c = m;
                b = -b;
                c = c + b;
                k = rdf32(0x8c04b5d4);
                c = fabs_f32(c);
                if (c > k) {
                    args.fr[0] = m;
                    e3 = tc_callf(0x8c082bbc, &args);
                    k = rdf32(0x8c04b5dc);
                    e3 = e3 * k;
                    wrf32(r15 + 8, e3);
                } else {
                    wrf32(r15 + 8, 0.0f);
                }
            }
        }
    }

    return rdf32(r15 + 8);
}
