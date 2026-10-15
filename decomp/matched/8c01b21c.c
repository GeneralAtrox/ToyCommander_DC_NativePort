#include "tc_rt.h"

/* Calls 0x8c0147ac with r4 = r4_val, r5 = r5_val, fr4 = fr4_val. */
static void call_8c0147ac(u32 r4_val, u32 r5_val, f32 fr4_val)
{
    TcArgs args = { { r4_val, r5_val, 0u, 0u }, { fr4_val, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    tc_call(0x8c0147acu, &args);
}

static f32 fabs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* cmp/gt r5,r3 ; addc r3,r5 ; shar r5 with r3 = 0: (v + (v < 0)) >> 1 */
static u32 div2_toward_zero(u32 v)
{
    u32 carry = ((s32)v < 0) ? 1u : 0u;
    return (u32)(((s32)(v + carry)) >> 1);
}

void fn_8c01b21c(s32 param_2, s32 param_3)
{
    /* Frame base of the 8-byte local area: local_24 at frame, fStack_20 at frame + 4. */
    u32 frame = 0x8cffdfdcu;
    u32 pa = (u32)param_2 * 620u + 0x8c0d5904u;
    u32 ix = rd32((u32)param_3 + 268u);
    u32 ob = ix + 372u;
    u32 r5;
    u32 r1;
    u32 q;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    TcArgs args = { { pa, frame, frame + 4u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    tc_call(0x8c01b1b6u, &args);

    if (rd32(ix + 532u) != 0u) goto L2b8;

    /* LAB_8c01b254 */
    fr3 = 0.0f;
    fr2 = rdf32(ob + 12u);
    if (fr2 != fr3) goto L270;
    r5 = div2_toward_zero(rd32(ix + 364u));
    fr4 = 0.0f;
    goto L280;
L270:
    r5 = rd32(ix + 368u) << 1;
    fr2 = rdf32(0x8c01b2b4u);
    fr4 = rdf32(ob + 8u);
    fr4 = fr4 * fr2;
L280:
    call_8c0147ac(ob, r5, fr4);
    goto L3e0;

L2b8:
    /* r8 = 0 is set in the delay slot of bt/s, so it is always 0 here */
    if ((rd32((u32)param_3 + 100u) & 0x8000u) == 0u) goto L2dc;
    /* LAB_8c01b2c4 */
    r5 = rd32(ix + 364u);
    if ((s32)r5 < 0) r5 = r5 + 3u;
    r5 = (u32)(((s32)r5) >> 1);
    fr4 = 1.0f;
    r5 = (u32)(((s32)r5) >> 1);
    call_8c0147ac(ob, r5, fr4);
    goto L37c;

L2dc:
    fr3 = 0.0f;
    fr2 = rdf32(frame + 4u);
    if (fr2 != fr3) goto L2fc;
    fr1 = rdf32(frame);
    if (fr1 != fr3) goto L2fc;
    if (rd32(ix + 704u) != 0u) goto L2fc;
    /* LAB_8c01b2f4 */
    r5 = rd32(ix + 368u);
    fr4 = 0.0f;
    goto L3a2;

L2fc:
    fr3 = 0.0f;
    fr2 = rdf32(frame + 4u);
    if (!(fr2 > fr3)) goto L334;
    fr1 = rdf32(frame);
    if (fr1 != fr3) goto L334;
    /* LAB_8c01b30c */
    fr3 = 0.0f;
    fr2 = rdf32(ob + 8u);
    if (!(fr3 > fr2)) goto L328;
    /* LAB_8c01b318 */
    r5 = div2_toward_zero(rd32(ix + 364u));
    fr4 = 0.0f;
    goto L330;
L328:
    r5 = rd32(ix + 364u);
    fr4 = rdf32(frame + 4u);
L330:
    call_8c0147ac(ob, r5, fr4);

L334:
    fr3 = 0.0f;
    fr2 = rdf32(ob + 8u);
    if (!(fr2 > fr3)) goto L374;
    fr2 = rdf32(frame);
    if (!(fr2 > fr3)) goto L36e;
    /* LAB_8c01b344 */
    fr3 = 0.0f;
    fr2 = rdf32(frame + 4u);
    fr4 = 0.0f;
    if (fr2 != fr3) goto L35e;
    /* LAB_8c01b350 */
    r5 = div2_toward_zero(rd32(ix + 364u));
    goto L362;
L35e:
    r5 = rd32(ix + 368u);
L362:
    call_8c0147ac(ob, r5, fr4);
    wr32(ix + 704u, 1u);
    goto L3e0;
L36e:
    wr32(ix + 704u, 0u);
    goto L3e0;

L374:
    if (rd32(ix + 704u) == 0u) goto L382;
L37c:
    wr32(ix + 704u, 0u);
    goto L3e0;

L382:
    fr2 = rdf32(frame);
    if (!(fr2 > fr3)) goto L3b4;
    fr3 = 0.0f;
    fr2 = rdf32(frame + 4u);
    if (fr2 != fr3) goto L3b4;
    /* LAB_8c01b392 */
    fr4 = rdf32(frame);
    fr4 = -fr4;
    r5 = div2_toward_zero(rd32(ix + 364u));
L3a2:
    call_8c0147ac(ob, r5, fr4);
    goto L3e0;

L3b4:
    fr3 = 0.0f;
    fr2 = rdf32(ob + 8u);
    if (!(fr3 > fr2)) goto L3e0;
    fr2 = rdf32(frame);
    if (!(fr2 > fr3)) goto L3e0;
    fr2 = rdf32(frame + 4u);
    if (!(fr2 > fr3)) goto L3e0;
    /* LAB_8c01b3ce */
    fr4 = 0.0f;
    r5 = div2_toward_zero(rd32(ix + 368u));
    call_8c0147ac(ob, r5, fr4);

L3e0:
    q = rd32(pa + 528u);
    fr4 = rdf32(0x8c01b454u);
    fr3 = rdf32(q + 12u);
    fr3 = fabs_f32(fr3);
    if (!(fr4 > fr3)) goto L3fa;
    /* LAB_8c01b3f2 */
    wrf32(ix + 348u, 0.0f);
    goto L424;

L3fa:
    if (rd32(0x8c0a4140u) == 0u) goto L41c;
    fr3 = 0.0f;
    fr2 = rdf32(ob + 8u);
    if (!(fr3 > fr2)) goto L41c;
    r1 = rd32(0x8c0a72fcu);
    if (r1 != 0u) goto L41c;
    /* LAB_8c01b414 */
    fr3 = rdf32(q + 12u);
    fr3 = -fr3;
    goto L420;
L41c:
    fr3 = rdf32(q + 12u);
L420:
    wrf32(ix + 348u, fr3);

L424:
    fr3 = rdf32(q + 16u);
    fr3 = fabs_f32(fr3);
    if (!(fr4 > fr3)) goto L432;
    /* LAB_8c01b42e */
    fr3 = 0.0f;
    goto L434;
L432:
    fr3 = rdf32(q + 16u);
L434:
    wrf32(ix + 352u, fr3);
}
