#include "tc_rt.h"

void fn_8c0563a8(void)
{
    TcArgs args = { { 0x8c0a784cu, 0u, 0u, 0u }, { 0.0f } };

    if (rd32(0x8c0a786cu) == 0u) {
        (void)tc_call(0x8c06ea9au, &args);
    }
}
