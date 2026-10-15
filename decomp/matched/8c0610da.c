#include "tc_rt.h"

void fn_8c0610da(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    /* 8c0610dc: r4 = 0x8c0fd5bc; jsr @r3 (8c0614e0) */
    args.r[0] = 0x8c0fd5bcu;
    (void)tc_call(0x8c0614e0u, &args);

    /* 8c0610e4: jsr @r2 (8c0615c0), no arguments */
    args.r[0] = 0u;
    (void)tc_call(0x8c0615c0u, &args);

    /* 8c0610ea: r4 = 0x8c0fd58c; jsr @r3 (8c0614e0) */
    args.r[0] = 0x8c0fd58cu;
    (void)tc_call(0x8c0614e0u, &args);

    /* 8c0610f2: bra 0x8c060e20 (tail call), no arguments */
    args.r[0] = 0u;
    (void)tc_call(0x8c060e20u, &args);
}
