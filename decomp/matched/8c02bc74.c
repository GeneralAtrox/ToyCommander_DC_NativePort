#include "tc_rt.h"

void fn_8c02bc74(void)
{
    u32 r13 = 0;
    u32 r11;
    u32 r10;
    u32 r9;

    /* float literal-pool constants (placeholders, to be filled in) */
    f32 ddc = 1e-4f;
    f32 de0 = 170.0f;
    f32 de4 = 300.0f;
    f32 de8 = 100.0f;
    f32 dec = 40.0f;
    f32 df0 = 600.0f;
    f32 df4 = 340.0f;
    f32 df8 = 370.0f;
    f32 be08 = 2e-4f;
    f32 be0c = 150.0f;
    f32 be10 = 45.0f;
    f32 be14 = 0.599999964f;
    f32 be20 = 295.0f;
    f32 bf30 = 2e-4f;
    f32 bf34 = 150.0f;
    f32 bf38 = 345.0f;
    f32 bf3c = 0.599999964f;
    f32 bf44 = 595.0f;
    f32 bf48 = 350.0f;
    f32 bf4c = 45.0f;
    f32 bf50 = 295.0f;
    f32 bf54 = rdf32(0x8c02bf54u);
    f32 bf58 = rdf32(0x8c02bf58u);
    f32 bf5c = rdf32(0x8c02bf5cu);
    f32 bf60 = rdf32(0x8c02bf60u);
    f32 bf64 = rdf32(0x8c02bf64u);
    f32 bf6c = rdf32(0x8c02bf6cu);
    f32 bf70 = rdf32(0x8c02bf70u);
    f32 bf74 = rdf32(0x8c02bf74u);
    f32 bf78 = rdf32(0x8c02bf78u);

    {
        TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f}, {0u}};
        (void)tc_call(0x8c02bbc2u, &a);
    }
    {
        TcArgs a = {{0x2aaau, 0u, 0u, 0u}, {0.0f}, {0u}};
        (void)tc_call(0x8c028e94u, &a);
    }

    r11 = 0xfffff448u;
    {
        TcArgs a = {{0x41u, 0x5au, r11, r13}, {0.0f}, {0u}};
        r13 += tc_call(0x8c02b8c0u, &a);
    }

    r10 = 0xbb8u;
    {
        TcArgs a = {{0xafu, 0x5au, r10, 1u}, {0.0f}, {0u}};
        r13 += tc_call(0x8c02b8c0u, &a);
    }
    {
        TcArgs a = {{0x16du, 0x5au, r11, 2u}, {0.0f}, {0u}};
        r13 += tc_call(0x8c02b8c0u, &a);
    }
    {
        TcArgs a = {{0x1dbu, 0x5au, r10, 3u}, {0.0f}, {0u}};
        r13 += tc_call(0x8c02b8c0u, &a);
    }

    r9 = 0x122u;
    {
        TcArgs a = {{0x41u, r9, r11, 4u}, {0.0f}, {0u}};
        r13 += tc_call(0x8c02b8c0u, &a);
    }
    {
        TcArgs a = {{0xafu, r9, r10, 5u}, {0.0f}, {0u}};
        r13 += tc_call(0x8c02b8c0u, &a);
    }
    {
        TcArgs a = {{0x16du, r9, r11, 6u}, {0.0f}, {0u}};
        r13 += tc_call(0x8c02b8c0u, &a);
    }
    {
        TcArgs a = {{0x1dbu, r9, r10, 7u}, {0.0f}, {0u}};
        r13 += tc_call(0x8c02b8c0u, &a);
    }

    {
        TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f}, {0u}};
        (void)tc_call(0x8c02855eu, &a);
    }

    r11 = 0x7fffffffu;
    if (r13 != 0u) {
        {
            TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f}, {0u}};
            (void)tc_call(0x8c0488b8u, &a);
        }
        {
            TcArgs a = {{r11, 0u, 0u, 0u}, {dec, de8, de4, de0, ddc}, {0u}};
            (void)tc_call(0x8c0511a2u, &a);
        }
        {
            TcArgs a = {{r11, 0u, 0u, 0u}, {df4, de8, df0, de0, ddc}, {0u}};
            (void)tc_call(0x8c0511a2u, &a);
        }
        {
            TcArgs a = {{r11, 0u, 0u, 0u}, {dec, de4, de4, df8, ddc}, {0u}};
            (void)tc_call(0x8c0511a2u, &a);
        }
        {
            TcArgs a = {{r11, 0u, 0u, 0u}, {df4, de4, df0, df8, ddc}, {0u}};
            (void)tc_call(0x8c0511a2u, &a);
        }

        r11 = 0xff11429eu;
        r10 = 0x8c09f9c4u;
        r9 = 0x8c09f9c8u;
        {
            TcArgs a = {{r10, 0u, 0u, r11}, {be14, be10, be0c, be08}, {0xff000000u, 0u}};
            (void)tc_call(0x8c02872cu, &a);
        }
        {
            TcArgs a = {{r9, 0u, 4u, r11}, {be14, be20, be0c, be08}, {0xff000000u, 0u}};
            (void)tc_call(0x8c02872cu, &a);
        }
        {
            TcArgs a = {{r10, 0u, 0u, r11}, {bf3c, bf38, bf34, bf30}, {0xff000000u, 0u}};
            (void)tc_call(0x8c02872cu, &a);
        }
        {
            TcArgs a = {{r9, 0u, 4u, r11}, {bf3c, bf44, bf34, bf30}, {0xff000000u, 0u}};
            (void)tc_call(0x8c02872cu, &a);
        }
        {
            TcArgs a = {{r10, 0u, 0u, r11}, {bf3c, bf4c, bf48, bf30}, {0xff000000u, 0u}};
            (void)tc_call(0x8c02872cu, &a);
        }
        {
            TcArgs a = {{r9, 0u, 4u, r11}, {bf3c, bf50, bf48, bf30}, {0xff000000u, 0u}};
            (void)tc_call(0x8c02872cu, &a);
        }
        {
            TcArgs a = {{r10, 0u, 0u, r11}, {bf3c, bf38, bf48, bf30}, {0xff000000u, 0u}};
            (void)tc_call(0x8c02872cu, &a);
        }
        {
            TcArgs a = {{r9, 0u, 4u, r11}, {bf3c, bf44, bf48, bf30}, {0xff000000u, 0u}};
            (void)tc_call(0x8c02872cu, &a);
        }
        return;
    }

    {
        TcArgs a = {{r11, 0u, 0u, 0u}, {bf64, bf60, bf5c, bf58, bf54}, {0u}};
        (void)tc_call(0x8c0511a2u, &a);
    }
    {
        TcArgs a = {{rd32(0x8c0d3cd4u), 0u, 0u, 0u}, {bf78, bf74, bf70, bf6c, 1.0f}, {0u}};
        (void)tc_call(0x8c047f20u, &a);
    }
}
