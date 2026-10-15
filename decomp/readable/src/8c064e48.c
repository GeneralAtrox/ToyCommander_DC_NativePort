#include "game.h"

/* Pool items, effect data and draw nodes are read and written by byte offset: their structs are only partly
 * declared (SpriteSlotA holds the active count and the list head; the rest is by offset). */
static u32 load_u32(const void *base, u32 offset)
{
    return *(const u32 *)((const u8 *)base + offset);
}

static f32 load_f32(const void *base, u32 offset)
{
    return *(const f32 *)((const u8 *)base + offset);
}

static void *load_ptr(const void *base, u32 offset)
{
    return *(void *const *)((const u8 *)base + offset);
}

static void store_u32(void *base, u32 offset, u32 value)
{
    *(u32 *)((u8 *)base + offset) = value;
}

static void store_f32(void *base, u32 offset, f32 value)
{
    *(f32 *)((u8 *)base + offset) = value;
}

/* A time difference as a float; a wrapped (negative) difference is read as unsigned, i.e. plus 2^32. */
static f32 time_delta_f32(u32 delta)
{
    s32 signed_delta = (s32)delta;
    f32 result = (f32)signed_delta;

    if (signed_delta < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Scale of the item's sprites: 1 without bit 0x10; the effect's value at 0x38 unless bit 0x4000 keeps the old one. */
static f32 item_scale_b(u32 flags, const u8 *effect, f32 current)
{
    if ((flags & 0x10u) == 0u) {
        return 1.0f;
    }
    if ((flags & 0x4000u) == 0u) {
        return load_f32(effect, 0x38);
    }
    return current;
}

/* Alpha of the item: 1 without bit 0x8; the effect's value at 0x60 unless bit 0x2000 keeps the old one. */
static f32 item_alpha(u32 flags, const u8 *effect, f32 current)
{
    if ((flags & 0x8u) == 0u) {
        return 1.0f;
    }
    if ((flags & 0x2000u) == 0u) {
        return load_f32(effect, 0x60);
    }
    return current;
}

/* A draw node's animation counter moves by its rate times the time since its start: added when node bit 0x20 is
 * set, subtracted otherwise. */
static u32 step_counter(u32 counter, const u8 *node, u32 node_flags, u32 time)
{
    f32 elapsed = time_delta_f32(time - load_u32(node, 0x20));
    u32 ticks = (u32)sh4_ftrc(load_f32(node, 0x3c) * elapsed);

    if (node_flags & 0x20u) {
        return counter + ticks;
    }
    return counter - ticks;
}

/* Draws the sprite effects of the active pool items. Each item's draw nodes move, expire or emit their vertices;
 * the item's mode picks the strip end that closes it. */
void Effects_Draw(u32 time, f32 unused_fr4)
{
    /* the vertex cursor the emitters write through (r14) */
    u32 vtx_cursor = sh4_r(14);
    /* the float value the original leaves in fr4: Lib_ClipStripEndTex takes it */
    f32 fr4_last = unused_fr4;
    SpriteSlotA *pool_item = g_spritePoolA;
    s32 pool_left = g_spritePoolCountA;

    /* Working values that persist from one pool item to the next, as the original's frame does. The mesh node
     * (0x4c bytes) also holds the scratch words 0x3c..0x48 the rotation and the UV code write. */
    u8 mesh[0x4c] = {0};
    Transform xf = {0};
    Vec3 pos_vec = {0};
    Vec3 vert_offset = {0};
    Vec3 rot_vel = {0};
    Vec3 view_pos = {0};
    Vec3 scale_vec = {0};
    Vec3 rgb_zero = {0};
    ScreenPoint scr = {0};
    ScreenPoint scr2 = {0};
    UvRect *uv_rect;
    f32 alpha = 0.0f;
    f32 scale_b = 0.0f;
    f32 inv_tex_w = 0.0f;
    f32 inv_tex_h = 0.0f;
    f32 uv_u0 = 0.0f;
    f32 uv_v0 = 0.0f;
    f32 inv_frame_w = 0.0f;
    f32 inv_frame_h = 0.0f;
    s32 frame_w = 0;
    s32 frame_h = 0;
    u32 frame_index = 0u;

    for (; pool_left > 0; pool_left--, pool_item++) {
        u8 *item = (u8 *)pool_item;
        u8 *effect;
        u32 flags;
        u32 mode = 1u;
        u8 *node;
        u8 *prev;

        if ((s32)pool_item->active <= 0) {
            continue;
        }
        effect = (u8 *)load_ptr(item, 0x1c);
        flags = load_u32(effect, 0);
        alpha = 1.0f;

        if (flags & 0x4u) {
            /* the header is submitted; scale and alpha come from the item only */
            sh4_set_r(14, vtx_cursor);
            PvrHeader_Submit((PvrPolyHeader *)(item + 0x0c));
            if ((flags & 0x40u) == 0u) {
                scale_vec.x = 1.0f;
                scale_vec.y = 1.0f;
                scale_vec.z = 1.0f;
                fr4_last = 1.0f;
            } else if ((flags & 0x10000u) == 0u) {
                scale_vec = *(const Vec3 *)(effect + 0x40);
            }
            alpha = item_alpha(flags, effect, alpha);
        } else if (flags & 0x1u) {
            /* the UV rectangle of the frame is set up from the texture and the frame size */
            SpriteTexture *texture = (SpriteTexture *)load_ptr(effect, 0x70);
            f32 tex_w = 0.0f;
            f32 tex_h = 0.0f;

            if (texture != NULL) {
                tex_w = texture->width;
                tex_h = texture->height;
            }
            sh4_set_r(14, vtx_cursor);
            PvrHeader_Submit((PvrPolyHeader *)(item + 0x0c));
            frame_w = (s32)load_u32(effect, 0x78);
            frame_h = (s32)load_u32(effect, 0x7c);
            inv_tex_w = 1.0f / tex_w;
            inv_tex_h = 1.0f / tex_h;
            fr4_last = tex_h;
            uv_u0 = inv_tex_w * 0.5f;
            uv_v0 = inv_tex_h * 0.5f;
            inv_frame_w = 1.0f / (f32)frame_w;
            inv_frame_h = 1.0f / (f32)frame_h;
            if ((flags & 0x8000u) == 0u) {
                frame_index = load_u32(effect, 0x80);
            }
            if ((flags & 0x40u) == 0u) {
                scale_vec.x = 1.0f;
                scale_vec.y = 1.0f;
                scale_vec.z = 1.0f;
                fr4_last = 1.0f;
            } else if ((flags & 0x10000u) == 0u) {
                scale_vec = *(const Vec3 *)(effect + 0x40);
            }
            scale_b = item_scale_b(flags, effect, scale_b);
            alpha = item_alpha(flags, effect, alpha);
        } else {
            if (flags & 0x2u) {
                if (flags & 0x80000000u) {
                    /* the shared state block the strip reads */
                    u8 *state = (u8 *)g_spriteSysState;

                    if (load_f32(effect, 0x64) == 1.0f) {
                        store_u32(state, 0, 8u);
                    } else {
                        store_u32(state, 0, 0x1bu);
                        *(Vec3 *)(state + 0x4) = *(const Vec3 *)(effect + 0x40);
                        *(Vec3 *)(state + 0x10) = *(const Vec3 *)(effect + 0x40);
                    }
                    store_f32(state, 0x30, load_f32(effect, 0x64));
                    store_f32(state, 0x2c, load_f32(effect, 0x60));
                }
                scale_b = item_scale_b(flags, effect, scale_b);
            } else if (flags & 0x20000000u) {
                if ((flags & 0x40u) != 0u && (flags & 0x10000u) == 0u) {
                    scale_vec = *(const Vec3 *)(effect + 0x40);
                }
                scale_b = item_scale_b(flags, effect, scale_b);
                if ((s32)pool_item->active > 1) {
                    sh4_set_r(14, vtx_cursor);
                    PvrHeader_Submit((PvrPolyHeader *)(item + 0x0c));
                    rgb_zero.x = 0.0f;
                    rgb_zero.y = 0.0f;
                    rgb_zero.z = 0.0f;
                    fr4_last = 0.0f;
                    if (load_ptr(effect, 0x70) != NULL) {
                        mode = 2u;
                    }
                } else {
                    mode = 0u;
                }
            }
        }

        /* the item's draw nodes */
        node = (u8 *)load_ptr(item, 0x4);
        prev = node;
        while (node != NULL) {
            u8 *next_node = (u8 *)load_ptr(node, 0x4);
            u32 node_start = load_u32(node, 0x20);
            u32 node_end = load_u32(node, 0x24);
            u32 node_flags = load_u32(node, 0);
            u32 anim_count = 0u;
            int removed = 0;
            int skip = 0;

            if (time < node_start) {
                /* not started: kept for later */
            } else if (time > node_end) {
                removed = 1;
            } else {
                u32 step = Shc_DivU32(20u, time - node_start);

                /* where the node's position and offsets come from */
                if (node_flags & 0x6u) {
                    /* the item's update callback moves xf; a zero result removes the node */
                    u32 alive = ((u32 (*)(void *, void *))(uintptr_t)load_u32(item, 0x5c))((void *)&xf, (void *)(item + 0x50));

                    if (alive == 0u) {
                        removed = 1;
                    } else {
                        pos_vec = xf.pos;
                        vert_offset = *(const Vec3 *)(node + 0x8);
                        rot_vel = *(const Vec3 *)(node + 0x30);
                        if (node_flags & 0x4u) {
                            *(Vec3 *)(node + 0x14) = pos_vec;
                            *(Vec3 *)(node + 0x30) = rot_vel;
                            node_flags = node_flags & ~0x4u;
                            store_u32(node, 0, node_flags);
                        }
                    }
                } else {
                    xf = *(const Transform *)(item + 0x20);
                    pos_vec = *(const Vec3 *)(node + 0x14);
                    vert_offset = *(const Vec3 *)(node + 0x8);
                    rot_vel = *(const Vec3 *)(node + 0x30);
                }

                if (!removed) {
                    if (node_flags & 0x40u) {
                        Mat3_MulVec3(&rot_vel, &xf.rot, (const Vec3 *)(node + 0x30));
                    }

                    if ((node_flags & 0x8u) == 0u) {
                        f32 step_f = (f32)(s32)step;
                        f32 spin_term;

                        fr4_last = step_f;
                        vert_offset.x = vert_offset.x + step_f * rot_vel.x;
                        spin_term = rot_vel.y * step_f - load_f32(node, 0x28) * step_f * step_f * 0.00390625f;
                        vert_offset.y = vert_offset.y + spin_term;
                        vert_offset.z = vert_offset.z + step_f * rot_vel.z;

                        if (flags & 0x200000u) {
                            /* the offset in x/z turns about y by an angle from the time and the spin */
                            u32 total = Shc_DivU32(20u, load_u32(node, 0x24) - load_u32(node, 0x20));
                            u32 remaining = total - step;
                            f32 a = vert_offset.x - load_f32(node, 0x8);
                            f32 b = vert_offset.z - load_f32(node, 0x10);
                            u32 spin = (u32)sh4_ftrc(rot_vel.y);
                            u32 angle = remaining * 1023u + spin * 2047u;
                            f32 sin_v;
                            f32 cos_v;

                            sh4_fsca(angle, &sin_v, &cos_v);
                            store_f32(mesh, 0x40, sin_v);
                            store_f32(mesh, 0x3c, cos_v);
                            store_f32(mesh, 0x34, a);
                            store_f32(mesh, 0x38, b);
                            store_f32(mesh, 0x44, cos_v * a - sin_v * b);
                            store_f32(mesh, 0x48, sin_v * a + b * cos_v);
                            fr4_last = sin_v * a + b * cos_v;
                        }
                    }

                    if ((flags & 0x20000000u) == 0u) {
                        pos_vec.x = pos_vec.x + vert_offset.x;
                        pos_vec.y = pos_vec.y + vert_offset.y;
                        pos_vec.z = pos_vec.z + vert_offset.z;
                        fr4_last = vert_offset.z;
                    }

                    anim_count = (flags & 0x01000000u) != 0u ? load_u32(node, 0x2c) : 0u;

                    if (flags & 0x8001e000u) {
                        /* the node's own interval: scale, material weight, alpha, fade and frame index */
                        u32 elapsed = time - node_start;
                        u32 duration = node_end - node_start;
                        f32 elapsed_f = (f32)(s32)elapsed;
                        f32 duration_f = (f32)(s32)duration;

                        if (flags & 0x10000u) {
                            if ((s32)elapsed < (s32)duration) {
                                if (duration_f > 0.0f) {
                                    Vec3 from = *(const Vec3 *)(node + 0x40);
                                    Vec3 to = *(const Vec3 *)(node + 0x4c);
                                    f32 t = elapsed_f / duration_f;
                                    f32 dx = to.x - from.x;
                                    f32 dy = to.y - from.y;
                                    f32 dz = to.z - from.z;

                                    scale_vec.x = from.x + t * dx;
                                    scale_vec.y = from.y + t * dy;
                                    scale_vec.z = from.z + t * dz;
                                    fr4_last = dz;
                                } else {
                                    scale_vec = *(const Vec3 *)(node + 0x40);
                                }
                            } else {
                                scale_vec = *(const Vec3 *)(effect + 0x50);
                            }
                        }

                        if ((flags & 0x80000000u) != 0u && (flags & 0x2u) != 0u) {
                            g_materialOverride = (const Material *)(void *)g_spriteSysState;
                            if ((s32)elapsed >= (s32)duration) {
                                g_materialOverrideWeight = load_f32(effect, 0x5c);
                            } else {
                                fr4_last = load_f32(effect, 0x4c);
                                g_materialOverrideWeight = Math_LerpRatio(load_f32(effect, 0x4c), load_f32(effect, 0x5c), duration_f, elapsed_f);
                            }
                        }

                        if ((flags & 0x2000u) != 0u) {
                            if ((s32)elapsed >= (s32)duration) {
                                alpha = load_f32(effect, 0x64);
                            } else {
                                fr4_last = load_f32(effect, 0x60);
                                alpha = Math_LerpRatio(load_f32(effect, 0x60), load_f32(effect, 0x64), duration_f, elapsed_f);
                            }
                            fr4_last = 0.0039f;
                            if (0.0039f > alpha) {
                                skip = 1;
                            }
                        }

                        if (!skip && (flags & 0x4000u) != 0u) {
                            if ((s32)elapsed >= (s32)duration) {
                                scale_b = load_f32(effect, 0x3c);
                            } else {
                                fr4_last = load_f32(effect, 0x38);
                                scale_b = Math_LerpRatio(load_f32(effect, 0x38), load_f32(effect, 0x3c), duration_f, elapsed_f);
                            }
                        }

                        if (!skip && (flags & 0x8000u) != 0u) {
                            s32 period = (s32)load_u32(effect, 0x88);
                            u32 x_val;
                            u32 y_val;

                            if (period > 0) {
                                x_val = (u32)Shc_ModS32(period, (s32)elapsed);
                                y_val = (u32)period;
                            } else {
                                y_val = duration;
                                x_val = elapsed;
                            }
                            if ((s32)x_val >= (s32)y_val) {
                                frame_index = load_u32(effect, 0x84);
                            } else {
                                f32 ratio;

                                fr4_last = (f32)(s32)load_u32(effect, 0x80);
                                ratio = Math_LerpRatio((f32)(s32)load_u32(effect, 0x80), (f32)(s32)(load_u32(effect, 0x84) + 1u), (f32)(s32)y_val, (f32)(s32)x_val);
                                frame_index = (u32)sh4_ftrc(ratio);
                            }
                        }
                    }

                    if (!skip) {
                        if (flags & 0x4u) {
                            /* visible: emit the four corners of the sprite */
                            Vec3_Transform(&view_pos, &g_viewTransform, &pos_vec);
                            if (Camera_ProjectPoint(&scr, &view_pos) != 0) {
                                f32 *scr_f = (f32 *)&scr;

                                g_spriteParamB = alpha;
                                sh4_set_r(14, vtx_cursor);
                                Lib_VtxEmitColorF((const f32 *)&scr, (const f32 *)&scale_vec);
                                scr_f[1] = scr_f[1] + 1.0f;
                                sh4_set_r(14, vtx_cursor);
                                Lib_VtxEmitColorF((const f32 *)&scr, (const f32 *)&scale_vec);
                                scr_f[1] = scr_f[1] - 1.0f;
                                scr_f[2] = scr_f[2] + 1.0f;
                                sh4_set_r(14, vtx_cursor);
                                Lib_VtxEmitColorF((const f32 *)&scr, (const f32 *)&scale_vec);
                                scr_f[1] = scr_f[1] + 1.0f;
                                sh4_set_r(14, vtx_cursor);
                                Lib_VtxEmitColorF((const f32 *)&scr, (const f32 *)&scale_vec);
                                *(u32 *)(uintptr_t)(vtx_cursor - 0x20u) = PVR_PCW_VERTEX_END;
                            }
                        } else if (flags & 0x1u) {
                            /* a textured sprite with its UV rectangle */
                            fr4_last = 0.0001f;
                            if (!(0.0001f > scale_b)) {
                                Vec3_Transform(&view_pos, &g_viewTransform, &pos_vec);
                                if (Camera_ProjectPoint(&scr, &view_pos) != 0) {
                                    s32 mod_val;
                                    s32 div_val;

                                    uv_rect = g_spriteUvRect;
                                    mod_val = (s32)(u32)Shc_ModS32(frame_w, (s32)frame_index);
                                    uv_rect->u0 = uv_u0 + inv_frame_w * (f32)mod_val;
                                    div_val = Shc_DivS32(frame_h, (s32)frame_index);
                                    uv_rect->v0 = uv_v0 + inv_frame_h * (f32)div_val;
                                    uv_rect->u1 = uv_rect->u0 + inv_frame_w - inv_tex_w;
                                    uv_rect->v1 = uv_rect->v0 + inv_frame_h - inv_tex_h;

                                    if (node_flags & 0x10u) {
                                        anim_count = step_counter(anim_count, node, node_flags, time);
                                    }
                                    sh4_set_r(14, vtx_cursor);
                                    fr4_last = load_f32(effect, 0x74);
                                    Sprite_DrawQuadRotated((const SpriteInst *)&scr, uv_rect, (s32)anim_count,
                                                           (ColorRgbF *)&scale_vec, load_f32(effect, 0x74), scale_b, alpha);
                                }
                            }
                        } else if (flags & 0x2u) {
                            /* a mesh placed by the item's angles and the texture */
                            fr4_last = 0.099999994f;
                            if (scale_b > 0.099999994f) {
                                u32 angle_old = anim_count;
                                s32 angle_x;
                                s32 angle_y;
                                s32 angle_z;

                                if (node_flags & 0x10u) {
                                    anim_count = step_counter(anim_count, node, node_flags, time);
                                }
                                angle_x = (flags & 0x100u) != 0u ? (s32)anim_count : (s32)angle_old;
                                angle_y = (flags & 0x200u) != 0u ? (s32)anim_count : (s32)angle_old;
                                angle_z = (flags & 0x400u) != 0u ? (s32)anim_count : (s32)angle_old;
                                store_u32(mesh, 0x30, 2u);
                                store_u32(mesh, 0x34, (u32)(uintptr_t)load_ptr(effect, 0x70));
                                sh4_set_r(14, vtx_cursor);
                                Mat3_FromEuler((Mat3 *)mesh, angle_x, angle_y, angle_z);
                                fr4_last = scale_b;
                                Mat3_Scale((Mat3 *)mesh, (const Mat3 *)mesh, scale_b);
                                if (node_flags & 0x40u) {
                                    Xmtrx_LoadMat3((const Mat3 *)mesh);
                                    Xmtrx_MulMat3(&xf.rot);
                                    Xmtrx_StoreMat3((Mat3 *)mesh);
                                }
                                *(Vec3 *)(mesh + 0x24) = pos_vec;
                                Scratch_Mark();
                                MeshNode_Update((MeshNode *)mesh, 0u, MESH_UPDATE_ALL);
                                sh4_set_r(14, vtx_cursor);
                                MeshNode_Draw((MeshNode *)mesh, 0u);
                                Scratch_Release();
                            }
                            g_materialOverride = NULL;
                            g_materialOverrideWeight = 0.0f;
                        } else if (flags & 0x20000000u) {
                            /* a strip of two vertex pairs, pulled towards the node's offset */
                            if (mode != 0u) {
                                if (scale_b != 1.0f) {
                                    Vec3 delta;

                                    delta.x = vert_offset.x - pos_vec.x;
                                    delta.y = vert_offset.y - pos_vec.y;
                                    delta.z = vert_offset.z - pos_vec.z;
                                    if (flags & 0x800u) {
                                        f32 half_rest = (1.0f - scale_b) * 0.5f;

                                        delta.x = delta.x * half_rest;
                                        delta.y = delta.y * half_rest;
                                        delta.z = delta.z * half_rest;
                                        pos_vec.x = pos_vec.x + delta.x;
                                        pos_vec.y = pos_vec.y + delta.y;
                                        pos_vec.z = pos_vec.z + delta.z;
                                        vert_offset.x = vert_offset.x - delta.x;
                                        vert_offset.y = vert_offset.y - delta.y;
                                        vert_offset.z = vert_offset.z - delta.z;
                                        fr4_last = delta.z;
                                    } else {
                                        delta.x = delta.x * scale_b;
                                        delta.y = delta.y * scale_b;
                                        delta.z = delta.z * scale_b;
                                        vert_offset = pos_vec;
                                        vert_offset.x = vert_offset.x + delta.x;
                                        vert_offset.y = vert_offset.y + delta.y;
                                        vert_offset.z = vert_offset.z + delta.z;
                                        fr4_last = delta.z;
                                    }
                                }

                                Xmtrx_LoadTransform(&g_viewTransform);
                                Xmtrx_TransformPoint(&view_pos, &pos_vec);
                                Camera_ProjectPoint(&scr, &view_pos);
                                Xmtrx_TransformPoint(&view_pos, &vert_offset);
                                Camera_ProjectPoint(&scr2, &view_pos);

                                if (mode == 2u) {
                                    f32 ratio = time_delta_f32(time - node_start) / (f32)(s32)load_u32(effect, 0x10);

                                    store_f32(mesh, 0x3c, ratio);
                                    store_f32(mesh, 0x40, 0.0f);
                                    store_f32(mesh, 0x44, ratio);
                                    store_f32(mesh, 0x48, 1.0f);
                                    fr4_last = alpha;
                                    g_clipVertexTexFn((const f32 *)&scr, (const f32 *)(mesh + 0x44),
                                                      (const f32 *)&scale_vec, (const f32 *)&rgb_zero, alpha);
                                    fr4_last = alpha;
                                    g_clipVertexTexFn((const f32 *)&scr2, (const f32 *)(mesh + 0x3c),
                                                      (const f32 *)&scale_vec, (const f32 *)&rgb_zero, alpha);
                                } else {
                                    fr4_last = alpha;
                                    g_clipVertexColorFn((const f32 *)&scr, (const f32 *)&scale_vec, alpha);
                                    fr4_last = alpha;
                                    g_clipVertexColorFn((const f32 *)&scr2, (const f32 *)&scale_vec, alpha);
                                }
                            }
                        }
                    }
                }
            }

            if (removed) {
                /* free the node and unlink it; the item's count goes down */
                store_u32(node, 0, 0u);
                if (load_u32(item, 0) != 0u) {
                    if (load_ptr(item, 0x4) == (void *)node) {
                        store_u32(item, 0x4, (u32)(uintptr_t)next_node);
                        prev = (u8 *)load_ptr(item, 0x4);
                    } else {
                        store_u32(prev, 0x4, (u32)(uintptr_t)next_node);
                    }
                }
                store_u32(item, 0, load_u32(item, 0) - 1u);
            } else {
                prev = node;
            }
            node = next_node;
        }

        if (flags & 0x20000000u) {
            if (mode == 1u) {
                sh4_set_r(14, vtx_cursor);
                Lib_ClipStripEndColor();
            } else if (mode == 2u) {
                sh4_set_r(14, vtx_cursor);
                Lib_ClipStripEndTex(fr4_last);
            }
        }
    }
}
