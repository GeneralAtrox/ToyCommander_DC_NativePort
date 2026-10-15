#include "tc_rt.h"

void fn_8c06366c(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
    f32 result;

    args.fr[0] = sh4_fr(14);
    result = tc_callf(0x8c068140u, &args);
    sh4_set_fr(14, result);

    args.fr[0] = sh4_fr(13);
    result = tc_callf(0x8c068140u, &args);
    sh4_set_fr(13, result);

    args.fr[0] = sh4_fr(12);
    result = tc_callf(0x8c068140u, &args);
    sh4_set_fr(12, result);
}
