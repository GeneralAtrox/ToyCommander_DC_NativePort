#include "tc_rt.h"

void fn_8c0579ce(void)
{
    TcArgs args = {0};
    u32 save;
    u32 obj;
    u32 w;
    u32 y;

    save = rd32(0x8c1128a8u);
    wr32(save, sh4_r(14));
    (void)tc_call(0x8c0579a2u, &args);

    obj = rd32(0x8c0fce60u);
    w = rd32(0x8c0fce08u) & 0x03ffffffu;
    wr32(obj + 8u, (rd32(obj + 8u) & 0xfc000000u) | w);

    obj = rd32(0x8c0fce60u);
    w = rd32(0x8c0fce04u) & 0x03ffffffu;
    wr32(obj, (rd32(obj) & 0xfc000000u) | w);

    obj = rd32(0x8c0fce60u);
    w = rd32(0x8c0fce0cu) & 0x03ffffffu;
    wr32(obj + 0x10u, (rd32(obj + 0x10u) & 0xfc000000u) | w);

    y = rd32(0x8c0a77f0u);
    if (rd32(y + 0x34u) != 0u) {
        obj = rd32(0x8c0fce60u);
        w = rd32(0x8c0fce10u) & 0x03ffffffu;
        wr32(obj + 4u, (rd32(obj + 4u) & 0xfc000000u) | w);
    }

    y = rd32(0x8c0a77f0u);
    if (rd32(y + 0x38u) != 0u) {
        obj = rd32(0x8c0fce60u);
        w = rd32(0x8c0fce14u) & 0x03ffffffu;
        wr32(obj + 0xcu, (rd32(obj + 0xcu) & 0xfc000000u) | w);
    }

    args.r[0] = 0x8c0fce60u;
    (void)tc_call(0x8c06c444u, &args);

    wr8(0x8c0a787cu, 0);
}
