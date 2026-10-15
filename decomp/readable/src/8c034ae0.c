#include "game.h"

/* SH-4 shad Rn,Rm: left shift for a non-negative count, arithmetic right shift otherwise. */
static u32 shad_u32(u32 value, u32 amount)
{
    u32 n;
    if ((s32)amount >= 0) {
        return value << (amount & 31u);
    }
    n = ((~amount) & 31u) + 1u;
    if (n == 32u) {
        return ((s32)value < 0) ? 0xffffffffu : 0u;
    }
    return (u32)(((s32)value) >> n);
}

/* Resets the entity's grid node and frame functions, then sets up each of its layers by kind: kind data,
 * frame functions, grid node callbacks and the world list the kind belongs to. Returns the memory pointer
 * (kind 9 units take slot storage from it). */
u8 *Entity_InitKinds(Entity *e, u8 *mem, f32 pass_fr5, f32 pass_fr6, f32 pass_fr7, f32 pass_fr8)
{
    /* Float arguments the calls below pass on; a kind 7 layer overwrites fr5 and fr6 for the layers after it. */
    f32 fr5 = pass_fr5;
    f32 fr6 = pass_fr6;
    f32 fr7 = pass_fr7;
    f32 fr8 = pass_fr8;
    GameWorld *world;
    EntityLayer *layer;
    s32 layer_count;
    s32 layer_index;
    s32 slot_index;

    e->kind_fn = NULL;
    e->frame_fn = NULL;
    e->grid_stamp = 0;
    e->unknown_70 = 0;
    e->grid.type = 0;
    e->grid.owner = e;
    e->grid.xf = NULL;
    e->grid.insert = NULL;
    e->grid.remove = NULL;
    e->grid.cached_xf[9] = 0.0f;
    e->grid.cached_xf[10] = 0.0f;
    e->grid.cached_xf[11] = 0.0f;
    Mat3_SetScale((Mat3 *)e->grid.cached_xf, 1.0f);

    layer_count = e->desc->layer_count;
    layer = ENTITY_LAYERS(e);
    for (layer_index = 0; layer_index < layer_count; layer_index++, layer++) {
        f32 fr4 = 0.00019999997f;

        switch (layer->kind) {
        case ENTITY_KIND_HOOK: {
            EntityExtBase *ext = e->ext.base;
            Entity_InitKind1(e);
            world = g_world;
            *world->hook_tail = e;
            ext->hook_next = NULL;
            world->hook_count++;
            world->hook_tail = &ext->hook_next;
            e->kind_fn = FrontEnd_KindFn;
            e->frame_fn = FrontEnd_FrameFn;
            break;
        }

        case ENTITY_KIND_XFORM: {
            RigidBody *body = e->body;
            u8 *data = (u8 *)e->ext.base;
            e->grid.xf = &body->xform;
            body->xform.pos = *(Vec3 *)data;
            Mat3_FromEuler(&body->xform.rot, *(s32 *)(data + 0xc), *(s32 *)(data + 0x10),
                           *(s32 *)(data + 0x14));
            Mem_Copy(ENTITY_SAFE_XF(e), body, 0x30);
            ENTITY_MOTION(e)->flags = 0;
            ENTITY_MOTION(e)->weight_a = 0.0f;
            ENTITY_MOTION(e)->weight_b = 0.0f;
            break;
        }

        case ENTITY_KIND_LIGHT: {
            Light *light = (Light *)e->body;
            u8 *ext = (u8 *)e->ext.base;
            Light_SetupFromKind(light, (const LightExt *)ext);
            world = g_world;
            *world->grid_list_tail = e;
            ENTITY_EXT_GRID_NEXT(ext) = NULL;
            world->grid_list_on++;
            world->grid_list_tail = &ENTITY_EXT_GRID_NEXT(ext);
            light->color.r = *(f32 *)(ext + 0x5c);
            light->color.g = *(f32 *)(ext + 0x60);
            light->color.b = *(f32 *)(ext + 0x64);
            e->grid.type = GRID_NODE_LIGHT;
            e->kind_fn = NULL;
            e->frame_fn = NULL;
            e->grid.insert = GridNode_InsertLightLinks;
            e->grid.remove = GridNode_RemoveLightLinks;
            break;
        }

        case ENTITY_KIND_CALLBACK:
            e->state_flags |= ENTITY_STATE_FRAME_FN;
            e->kind_fn = Entity_FrameKind4;
            e->frame_fn = NULL;
            break;

        case ENTITY_KIND_STATIC: {
            EntityExtMesh *mesh = e->ext.mesh;
            u8 *ext = (u8 *)mesh;
            RigidBody *body = e->body;
            if (*(u32 *)(ext + 0x80) != 0) {
                e->state_flags |= ENTITY_STATE_BLOCKING;
            }
            if (*(u32 *)(ext + 0x84) != 0) {
                e->state_flags |= ENTITY_STATE_ACTIVE;
            }
            if (*(u32 *)(ext + 0x7c) != 0) {
                e->state_flags |= ENTITY_STATE_FRAME_FN;
            }
            if (*(u32 *)(ext + 0x88) != 0) {
                e->state_flags |= ENTITY_STATE_FLAG_800000;
            }
            body->restitution = *(f32 *)(ext + 0xa4);
            body->friction = *(f32 *)(ext + 0xa8);
            *(s32 *)(ext + 0x54) = 0;
            if (mesh->mesh_ids[0] != 0) {
                s32 mesh_id = mesh->mesh_ids[0];
                *(s32 *)(ext + 0x54) = mesh_id;
                body->model = (BodyModel *)World_GetMesh(mesh_id);
                body->node_flags = 2u;
            }
            body->control = NULL;
            if (e->desc->kind < ENTITY_KIND_UNIT) {
                Entity_InitAnimCtrl(e);
            }
            world = g_world;
            *world->mesh_tail = e;
            mesh->next = NULL;
            world->mesh_list_on++;
            world->mesh_tail = &mesh->next;
            e->grid.type = GRID_NODE_ENTITY;
            if (e->desc->kind == ENTITY_KIND_STATIC && *(u32 *)(ext + 0x18) == 0 &&
                *(u32 *)(ext + 0x6c) == 0) {
                e->kind_fn = Entity_FrameKind5Static;
            } else {
                e->kind_fn = Entity_FrameKind5;
            }
            e->frame_fn = Entity_DrawBody;
            e->grid.insert = GridNode_InsertLinks;
            e->grid.remove = GridNode_RemoveLinks;
            break;
        }

        case ENTITY_KIND_PICKUP: {
            u8 *ext = (u8 *)e->ext.base;
            e->state_flags |= 0x40u;
            world = g_world;
            *world->pickup_tail = e;
            *(struct Entity **)(ext + 0xd4) = NULL;
            world->pickup_count++;
            world->pickup_tail = (struct Entity **)(ext + 0xd4);
            e->grid.type = GRID_NODE_ENTITY_3;
            e->kind_fn = Entity_FrameKind6;
            e->frame_fn = Entity_DrawPickup;
            break;
        }

        case ENTITY_KIND_PHYSICS: {
            RigidBody *body = e->body;
            EntityExtA *a = e->ext.a;
            u8 *ext = (u8 *)a;
            Vec3 offset_world;
            e->state_flags |= ENTITY_STATE_MOTION_BODY;
            *(u32 *)(ext + 0x100) = *(u32 *)(ext + 0xfc);
            body->dyn.mass = *(f32 *)(ext + 0xc4);
            *(u32 *)(ext + 0x114) = *(u32 *)(ext + 0x110);
            *(Vec3 *)(ext + 0xd8) = *(Vec3 *)(ext + 0xc8);
            *(f32 *)(ext + 0xe4) = *(f32 *)(ext + 0xd4) * fr4;
            *(s32 *)(ext + 0xe8) = 0;
            if (*(s32 *)(ext + 0x104) != 0) {
                body->flags |= RIGID_HELD;
            }
            if (*(s32 *)(ext + 0x108) != 0) {
                body->flags |= RIGID_ASLEEP;
            }
            if (*(s32 *)(ext + 0x10c) != 0) {
                e->state_flags |= ENTITY_STATE_FLAG_200;
            }
            body->dyn.unknown_88 = (u32)(uintptr_t)e;
            body->dyn.pre_step = Physics_PreStepA;
            body->dyn.post_step = NULL;
            if (body->model != NULL && (body->node_flags & MESH_NODE_POS_SET) == 0) {
                Mat3_MulVec3(&offset_world, &body->xform.rot, &MESH_OFFSET(body->model));
                fr6 = body->xform.pos.x + offset_world.x;
                fr5 = body->xform.pos.z + offset_world.z;
                fr7 = body->xform.pos.y + offset_world.y;
                fr8 = offset_world.x;
                body->xform.pos.x = fr6;
                body->xform.pos.y = fr7;
                body->xform.pos.z = fr5;
                body->node_flags |= MESH_NODE_POS_SET;
            }
            Mem_Copy(ENTITY_SAFE_XF(e), body, 0x30);
            world = g_world;
            *world->list_a_tail = e;
            a->next = NULL;
            world->list_a_count++;
            world->list_a_tail = &a->next;
            e->kind_fn = Entity_FrameKind7;
            e->frame_fn = Entity_DrawBody;
            break;
        }

        case ENTITY_KIND_TARGET: {
            u8 *ext = (u8 *)e->ext.base;
            world = g_world;
            *world->shadow_list.tail = e;
            *(struct Entity **)(ext + 0x134) = NULL;
            world->shadow_list.count++;
            world->shadow_list.tail = (struct Entity **)(ext + 0x134);
            e->kind_fn = Entity_FrameKind8;
            e->frame_fn = Entity_DrawBody;
            break;
        }

        case ENTITY_KIND_UNIT: {
            RigidBody *body = e->body;
            UnitExt *unit = e->ext.unit;
            u32 aligned;
            unit->start_xf = body->xform;
            unit->start_xf_b = body->xform;
            unit->default_accel_dir = *(Vec3 *)((u8 *)unit + 0xc8);
            unit->default_accel_scale = *(f32 *)((u8 *)unit + 0xd4) * fr4;
            unit->fuel = unit->fuel_max;
            unit->player_index = unit->player_index_init;
            unit->unknown_148 = (u32)unit->meter_shown;
            unit->value_150 = unit->value_150_init;
            unit->no_rumble = unit->no_rumble_init;
            unit->track_throttle = unit->track_throttle_init;

            e->state_flags |= ENTITY_STATE_STEERED;
            Ramp_Init(&unit->throttle);

            if (unit->track_throttle > 1.0f) {
                unit->track_throttle = 1.0f;
            } else if (unit->track_throttle < -1.0f) {
                unit->track_throttle = -1.0f;
            }
            if (unit->track_throttle != 0.0f) {
                Ramp_SetTarget(&unit->throttle, unit->track_ramp_ticks, unit->track_throttle);
            }

            if (e->desc->kind != ENTITY_KIND_UNIT_K10) {
                Entity_InitPoses(e);
            }

            if (unit->def_id > 0) {
                aligned = ((u32)(uintptr_t)mem + 3u) & 0xfffffffcu;
                unit->slots_info = (UnitSlots *)(uintptr_t)aligned;
                mem = Unit_InitSlots(unit, (u8 *)(uintptr_t)aligned);
            }

            world = g_world;
            if (world == &g_levelWorld && unit->meter_shown > 0) {
                g_playerUnitMask |= shad_u32(1u, (u32)unit->player_index);
            }

            unit->cam_mode = 1;
            unit->cam_index = 1;
            MeterAnim_Start(&unit->fuel_meter, 0, unit->fuel, unit->fuel);

            if (g_gameMode == 0 && unit->meter_shown > 0 && unit->slot1_weapon > 0 &&
                g_sceneIsGroup9 == 0 && g_bonusWeaponUnlocked != 0 && g_sceneMarked != 0) {
                e->state_flags |= ENTITY_STATE_SLOT1_LOCKED;
            }

            unit->weapon = -1;
            for (slot_index = 0; slot_index < WEAPON_SLOT_COUNT; slot_index++) {
                WeaponSlot *slot = &unit->slots[slot_index];
                s32 weapon_id;
                s32 level;
                if (slot_index == 1 && (e->state_flags & ENTITY_STATE_SLOT1_LOCKED) != 0) {
                    weapon_id = unit->slot1_weapon;
                    level = 1;
                } else {
                    weapon_id = slot->init_weapon;
                    level = slot->init_level;
                }
                if (weapon_id > 0) {
                    if (unit->weapon == -1 && slot_index > 0) {
                        unit->weapon = slot_index;
                    }
                    slot->weapon = weapon_id;
                    slot->level = level;
                    slot->ammo = slot->init_ammo;
                    if (slot_index >= 1 && slot_index <= 3 && slot->ammo > WEAPON_AMMO_MAX) {
                        slot->ammo = WEAPON_AMMO_MAX;
                    }
                    slot->enabled = g_world->weapon_defs[weapon_id - 1];
                }
            }

            world = g_world;
            *world->list_b_tail = e;
            unit->next_b = NULL;
            world->list_b_count++;
            world->list_b_tail = &unit->next_b;
            e->kind_fn = (EntityFrameFn)Entity_FrameKind9;
            e->frame_fn = Unit_Draw;
            break;
        }

        case ENTITY_KIND_UNIT_K10: {
            RigidBody *body = e->body;
            UnitExt *unit = e->ext.unit;
            e->state_flags |= ENTITY_STATE_FLAG_10000000;
            Entity_InitBodyPose(e);
            *(u32 *)((u8 *)unit + 0x2c0) = 0;
            Body_InitK10Dynamics((UnitBodyK10 *)body, unit, fr4, fr5);
            world = g_world;
            *world->list_k10.tail = e;
            *(u32 *)((u8 *)unit + 0x2e0) = 0;
            world->list_k10.count++;
            world->list_k10.tail = (struct Entity **)((u8 *)unit + 0x2e0);
            e->kind_fn = (EntityFrameFn)Entity_FrameKind10;
            e->frame_fn = Unit_Draw;
            break;
        }

        case ENTITY_KIND_UNIT_K11: {
            RigidBody *body = e->body;
            UnitExt *unit = e->ext.unit;
            Body_InitK11Dynamics((UnitBodyK11 *)body, unit, fr6, fr7, fr8);
            AimNode_Start(UNIT_ROLL_NODE(unit), 0, 0u, 0u);
            if (unit->track_throttle == 0.0f) {
                e->state_flags |= ENTITY_STATE_HOLD_TILT;
            }
            world = g_world;
            *world->list_k11.tail = e;
            *(u32 *)((u8 *)unit + 0x2f0) = 0;
            world->list_k11.count++;
            world->list_k11.tail = (struct Entity **)((u8 *)unit + 0x2f0);
            e->kind_fn = (EntityFrameFn)Entity_FrameKind11;
            e->frame_fn = Unit_Draw;
            break;
        }

        case ENTITY_KIND_UNIT_K12: {
            RigidBody *body = e->body;
            UnitExt *unit = e->ext.unit;
            Body_InitK12Dynamics((UnitBodyK12 *)body, unit, fr4, fr5);
            AimNode_Start(UNIT_ROLL_NODE(unit), 0, 0u, 0u);
            AimNode_Start(UNIT_TILT_NODE(unit), 0, 0u, 0u);
            if (unit->track_throttle == 0.0f) {
                e->state_flags |= ENTITY_STATE_HOLD_TILT;
            }
            world = g_world;
            *world->list_k12.tail = e;
            *(u32 *)((u8 *)unit + 0x2fc) = 0;
            world->list_k12.count++;
            world->list_k12.tail = (struct Entity **)((u8 *)unit + 0x2fc);
            e->kind_fn = ENTITY_KIND_FN_K12;
            e->frame_fn = Unit_Draw;
            break;
        }

        default:
            break;
        }
    }

    return mem;
}
