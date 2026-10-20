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

/* Sets up an entity's grid node, state and kind data from each of its layers, in layer order. Returns the memory
 * pointer after the unit slot data (a unit's slots are placed at the next 4-byte aligned address). */
u8 *Entity_InitKinds(Entity *e, u8 *mem, f32 pass_fr5, f32 pass_fr6, f32 pass_fr7, f32 pass_fr8)
{
    /* The constant the layers scale by (accel scale unit). */
    const f32 accel_scale_unit = 0.00019999997f;
    /* Float values left for the next layer: the kind 7 model offset code overwrites them. */
    f32 carry_fr5 = pass_fr5;
    f32 carry_fr6 = pass_fr6;
    f32 carry_fr7 = pass_fr7;
    f32 carry_fr8 = pass_fr8;
    EntityLayer *layers;
    s32 layer_count;
    s32 layer_index;

    e->kind_fn = NULL;
    e->frame_fn = NULL;
    e->grid_stamp = 0;
    e->unknown_70 = 0;
    e->grid.type = 0;
    e->grid.owner = e;
    e->grid.xf = NULL;
    e->grid.cached_xf[9] = 0.0f;
    e->grid.cached_xf[10] = 0.0f;
    e->grid.cached_xf[11] = 0.0f;
    e->grid.insert = NULL;
    e->grid.remove = NULL;
    Mat3_SetScale((Mat3 *)e->grid.cached_xf, 1.0f);

    layers = ENTITY_LAYERS(e);
    layer_count = e->desc->layer_count;
    for (layer_index = 0; layer_index < layer_count; layer_index++) {
        switch (layers[layer_index].kind) {
        case 1: {
            EntityExtBase *ext = e->ext.base;
            GameWorld *world;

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
        case 2: {
            EntityExtBase *ext = e->ext.base;
            Transform *xf = (Transform *)e->body;
            s32 *start_rot = ENTITY_EXT_START_ROT(ext);

            e->grid.xf = xf;
            xf->pos = ENTITY_EXT_START_POS(ext);
            Mat3_FromEuler(&xf->rot, start_rot[0], start_rot[1], start_rot[2]);
            Mem_Copy(&e->safe_xf, xf, sizeof(Transform));
            e->motion.flags = 0;
            e->motion.weight_a = 0.0f;
            e->motion.weight_b = 0.0f;
            break;
        }
        case 3: {
            LightExt *ext = ENTITY_LIGHT_EXT(e);
            Light *light = (Light *)e->body;
            GameWorld *world;

            Light_SetupFromKind(light, ext);
            world = g_world;
            *world->grid_list_tail = e;
            ENTITY_EXT_GRID_NEXT(ext) = NULL;
            world->grid_list_on++;
            world->grid_list_tail = &ENTITY_EXT_GRID_NEXT(ext);
            light->color = ENTITY_EXT_LIGHT_COLOR(ext);
            e->grid.type = GRID_NODE_LIGHT;
            e->kind_fn = NULL;
            e->frame_fn = NULL;
            e->grid.insert = GridNode_InsertLightLinks;
            e->grid.remove = GridNode_RemoveLightLinks;
            break;
        }
        case 4:
            e->state_flags |= ENTITY_STATE_FRAME_FN;
            e->kind_fn = Entity_FrameKind4;
            e->frame_fn = NULL;
            break;
        case 5: {
            MeshNode *node = (MeshNode *)e->body;
            EntityExtMesh *mesh = e->ext.mesh;
            GameWorld *world;

            if (ENTITY_EXT_START_BLOCKING(mesh) != 0) {
                e->state_flags |= ENTITY_STATE_BLOCKING;
            }
            if (ENTITY_EXT_START_ACTIVE(mesh) != 0) {
                e->state_flags |= ENTITY_STATE_ACTIVE;
            }
            if (ENTITY_EXT_START_FRAME_FN(mesh) != 0) {
                e->state_flags |= ENTITY_STATE_FRAME_FN;
            }
            if (ENTITY_EXT_START_FLAG_800000(mesh) != 0) {
                e->state_flags |= ENTITY_STATE_FLAG_800000;
            }
            /* The two words of the mesh body after the MeshNode (not declared by MeshNode). */
            *(u32 *)((u8 *)node + 0x4c) = ENTITY_EXT_MESH_WORDS(mesh)[0];
            *(u32 *)((u8 *)node + 0x50) = ENTITY_EXT_MESH_WORDS(mesh)[1];
            ENTITY_EXT_MESH_ID(mesh) = 0;
            if (mesh->mesh_ids[0] != 0) {
                ENTITY_EXT_MESH_ID(mesh) = mesh->mesh_ids[0];
                node->mesh = World_GetMesh(mesh->mesh_ids[0]);
                node->flags = MESH_NODE_CULL;
            }
            node->data_38 = NULL;
            if (e->desc->kind < ENTITY_KIND_UNIT) {
                Entity_InitAnimCtrl(e);
            }
            world = g_world;
            *world->mesh_tail = e;
            mesh->next = NULL;
            world->mesh_list_on++;
            world->mesh_tail = &mesh->next;
            e->grid.type = GRID_NODE_ENTITY;
            if (e->desc->kind == ENTITY_KIND_STATIC && ENTITY_EXT_MOVES(mesh) == 0 &&
                ENTITY_EXT_ANIMATED(mesh) == 0) {
                e->kind_fn = Entity_FrameKind5Static;
            } else {
                e->kind_fn = Entity_FrameKind5;
            }
            e->frame_fn = Entity_DrawBody;
            e->grid.insert = GridNode_InsertLinks;
            e->grid.remove = GridNode_RemoveLinks;
            break;
        }
        case 6: {
            EntityExtBase *ext = e->ext.base;
            Entity **pickup_link = (Entity **)((u8 *)ext + 0xd4); /* PickupExt.next (not declared) */
            GameWorld *world;

            e->state_flags |= 0x40u;
            world = g_world;
            *world->pickup_tail = e;
            *pickup_link = NULL;
            world->pickup_count++;
            world->pickup_tail = pickup_link;
            e->grid.type = GRID_NODE_ENTITY_3;
            e->kind_fn = Entity_FrameKind6;
            e->frame_fn = Entity_DrawPickup;
            break;
        }
        case 7: {
            EntityExtBase *ext = e->ext.base;
            UnitExt *unit = ENTITY_UNIT(e);
            RigidBody *body = e->body;
            EntityExtA *list_ext = e->ext.a;
            Vec3 offset_world;
            GameWorld *world;

            e->state_flags |= ENTITY_STATE_DAMAGEABLE;
            unit->health = unit->max_health;
            body->dyn.mass = ENTITY_EXT_MASS(ext);
            ENTITY_EXT_ACCEL(ext).dir = ENTITY_EXT_ACCEL_DIR_INIT(ext);
            ENTITY_EXT_ACCEL(ext).scale = ENTITY_EXT_ACCEL_SCALE_INIT(ext) * accel_scale_unit;
            ENTITY_EXT_GRAVITY_ZONE(ext) = 0;
            ext->value_114 = ENTITY_EXT_VALUE_114_INIT(ext);
            if (ENTITY_EXT_START_HELD(ext) != 0) {
                body->flags |= RIGID_HELD;
            }
            if (ENTITY_EXT_START_ASLEEP(ext) != 0) {
                body->flags |= RIGID_ASLEEP;
            }
            if (ENTITY_EXT_START_INVULNERABLE(ext) != 0) {
                e->state_flags |= ENTITY_STATE_INVULNERABLE;
            }
            body->dyn.unknown_88 = (u32)(uintptr_t)e;
            body->dyn.pre_step = Physics_PreStepA;
            body->dyn.post_step = NULL;
            if (body->model != NULL && (body->node_flags & MESH_NODE_POS_SET) == 0) {
                Mat3_MulVec3(&offset_world, &body->xform.rot, &body->model->offset);
                body->xform.pos.x = body->xform.pos.x + offset_world.x;
                body->xform.pos.y = body->xform.pos.y + offset_world.y;
                body->xform.pos.z = body->xform.pos.z + offset_world.z;
                body->node_flags |= MESH_NODE_POS_SET;
                carry_fr5 = body->xform.pos.z;
                carry_fr6 = body->xform.pos.x;
                carry_fr7 = body->xform.pos.y;
                carry_fr8 = offset_world.x;
            }
            Mem_Copy(&e->safe_xf, body, sizeof(Transform));
            world = g_world;
            *world->list_a_tail = e;
            list_ext->next = NULL;
            world->list_a_count++;
            world->list_a_tail = &list_ext->next;
            e->kind_fn = Entity_FrameKind7;
            e->frame_fn = Entity_DrawBody;
            break;
        }
        case 8: {
            EntityExtBase *ext = e->ext.base;
            GameWorld *world = g_world;

            *world->shadow_list.tail = e;
            ENTITY_EXT_SHADOW_NEXT(ext) = NULL;
            world->shadow_list.count++;
            world->shadow_list.tail = &ENTITY_EXT_SHADOW_NEXT(ext);
            e->kind_fn = Entity_FrameKind8;
            e->frame_fn = Entity_DrawBody;
            break;
        }
        case 9: {
            RigidBody *body = e->body;
            UnitExt *unit = ENTITY_UNIT(e);
            GameWorld *world;

            unit->start_xf = body->xform;
            unit->start_xf_b = body->xform;
            unit->default_accel_dir = ENTITY_EXT_ACCEL_DIR_INIT(unit);
            unit->default_accel_scale = ENTITY_EXT_ACCEL_SCALE_INIT(unit) * accel_scale_unit;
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
            } else if (-1.0f > unit->track_throttle) {
                unit->track_throttle = -1.0f;
            }
            if (unit->track_throttle != 0.0f) {
                Ramp_SetTarget(&unit->throttle, unit->track_ramp_ticks, unit->track_throttle);
            }
            if (e->desc->kind != ENTITY_KIND_UNIT_K10) {
                Entity_InitPoses(e);
            }
            if (unit->def_id > 0) {
                u8 *slots_mem = (u8 *)(uintptr_t)(((u32)(uintptr_t)mem + 3u) & 0xfffffffcu);
                unit->slots_info = (UnitSlots *)slots_mem;
                mem = Unit_InitSlots(unit, slots_mem);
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
            {
                s32 slot_index;
                for (slot_index = 0; slot_index < WEAPON_SLOT_COUNT; slot_index++) {
                    WeaponSlot *slot = &unit->slots[slot_index];
                    s32 weapon;
                    s32 level;

                    if (slot_index == 1 && (e->state_flags & ENTITY_STATE_SLOT1_LOCKED) != 0) {
                        weapon = unit->slot1_weapon;
                        level = 1;
                    } else {
                        weapon = slot->init_weapon;
                        level = slot->init_level;
                    }
                    if (weapon > 0) {
                        if (unit->weapon == -1 && slot_index > 0) {
                            unit->weapon = slot_index;
                        }
                        slot->weapon = weapon;
                        slot->level = level;
                        slot->ammo = slot->init_ammo;
                        if (slot_index >= 1 && slot_index <= 3 && slot->ammo > WEAPON_AMMO_MAX) {
                            slot->ammo = WEAPON_AMMO_MAX;
                        }
                        slot->enabled = world->weapon_defs[weapon - 1];
                    }
                }
            }

            *world->list_b_tail = e;
            unit->next_b = NULL;
            world->list_b_count++;
            world->list_b_tail = &unit->next_b;
            e->kind_fn = (EntityFrameFn)Entity_FrameKind9;
            e->frame_fn = Unit_Draw;
            break;
        }
        case 10: {
            UnitExt *unit = ENTITY_UNIT(e);
            UnitBodyK10 *body = ENTITY_BODY_K10(e);
            GameWorld *world;

            e->state_flags |= ENTITY_STATE_FLAG_10000000;
            Entity_InitBodyPose(e);
            UNIT_K10_BRAKING(unit) = 0;
            Body_InitK10Dynamics(body, unit, carry_fr5, carry_fr6);

            world = g_world;
            *world->list_k10.tail = e;
            ENTITY_EXT_NEXT_K10(unit) = NULL;
            world->list_k10.count++;
            world->list_k10.tail = &ENTITY_EXT_NEXT_K10(unit);
            e->kind_fn = (EntityFrameFn)Entity_FrameKind10;
            e->frame_fn = Unit_Draw;
            break;
        }
        case 11: {
            UnitExt *unit = ENTITY_UNIT(e);
            UnitBodyK11 *body = ENTITY_BODY_K11(e);
            GameWorld *world;

            Body_InitK11Dynamics(body, unit, carry_fr6, carry_fr7, carry_fr8);
            AimNode_Start(UNIT_ROLL_NODE(unit), 0, 0, 0);
            if (unit->track_throttle == 0.0f) {
                e->state_flags |= ENTITY_STATE_HOLD_TILT;
            }

            world = g_world;
            *world->list_k11.tail = e;
            ENTITY_EXT_NEXT_K11(unit) = NULL;
            world->list_k11.count++;
            world->list_k11.tail = &ENTITY_EXT_NEXT_K11(unit);
            e->kind_fn = (EntityFrameFn)Entity_FrameKind11;
            e->frame_fn = Unit_Draw;
            break;
        }
        case 12: {
            UnitExt *unit = ENTITY_UNIT(e);
            UnitBodyK12 *body = ENTITY_BODY_K12(e);
            GameWorld *world;

            Body_InitK12Dynamics(body, unit, carry_fr5, carry_fr6);
            AimNode_Start(UNIT_ROLL_NODE(unit), 0, 0, 0);
            AimNode_Start(UNIT_TILT_NODE(unit), 0, 0, 0);
            if (unit->track_throttle == 0.0f) {
                e->state_flags |= ENTITY_STATE_HOLD_TILT;
            }

            world = g_world;
            *world->list_k12.tail = e;
            ENTITY_EXT_NEXT_K12(unit) = NULL;
            world->list_k12.count++;
            world->list_k12.tail = &ENTITY_EXT_NEXT_K12(unit);
            e->kind_fn = (EntityFrameFn)Entity_FrameKind12;
            e->frame_fn = Unit_Draw;
            break;
        }
        default:
            break;
        }
    }
    return mem;
}
