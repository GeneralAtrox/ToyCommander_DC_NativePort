#include "game.h"

/* The model's centre offset: a Vec3 at +0x0c of the BodyModel (not declared in BodyModel). */
static Vec3 *Link_ModelOffset(BodyModel *model)
{
    return (Vec3 *)((u8 *)model + 0x0c);
}

/* Puts the body's centre at centre. A body whose position carries the model offset (MESH_NODE_POS_SET) keeps
 * it: the rotated offset is taken off, the centre is set (overwriting that), and the offset is added back.
 * offset is a scratch Vec3 owned by the caller. */
static void Link_SetBodyCentre(RigidBody *body, const Vec3 *centre, Vec3 *offset)
{
    BodyModel *model = body->model;
    s32 has_offset = ((body->node_flags & MESH_NODE_POS_SET) != 0) && (model != NULL);

    if (has_offset) {
        Mat3_MulVec3(offset, &body->xform.rot, Link_ModelOffset(model));
        body->xform.pos.x -= offset->x;
        body->xform.pos.y -= offset->y;
        body->xform.pos.z -= offset->z;
        body->node_flags &= ~MESH_NODE_POS_SET;
    }
    body->xform.pos = *centre;
    if (has_offset) {
        Mat3_MulVec3(offset, &body->xform.rot, Link_ModelOffset(model));
        body->xform.pos.x += offset->x;
        body->xform.pos.y += offset->y;
        body->xform.pos.z += offset->z;
        body->node_flags |= MESH_NODE_POS_SET;
    }
}

/* Copies the angles of joint 0's pose (poses[1]; poses[0] is the whole model) from src to dst. */
static void Link_CopyJointAngles(Entity *dst, Entity *src)
{
    JointPose *dst_poses = Entity_GetJointPoses(dst);
    JointPose *src_poses;
    JointPose *dst_pose;
    JointPose *src_pose;

    if (dst_poses == NULL) {
        return;
    }
    src_poses = Entity_GetJointPoses(src);
    dst_pose = dst_poses + 1;
    src_pose = src_poses + 1;
    dst_pose->rot_x = src_pose->rot_x;
    dst_pose->rot_y = src_pose->rot_y;
    dst_pose->rot_z = src_pose->rot_z;
    dst_pose->unknown_12 = src_pose->unknown_12;
}

/* Linked entity: the body's centre follows the centre of e->link. */
static void Link_FollowCentre(Entity *e, Vec3 *centre, Vec3 *offset)
{
    Entity_GetCenter(centre, e->link);
    Link_SetBodyCentre(e->body, centre, offset);
    e->event_flags |= ENTITY_EVENT_LINK_MOVED;
}

/* Carried entity: the body takes its carrier's rotation; a steered carrier's joint angles are copied too. */
static void Link_FollowCarrier(Entity *e)
{
    Entity *carrier;

    e->body->xform.rot = e->carrier_body->xform.rot;
    carrier = e->carrier;
    if ((carrier->state_flags & ENTITY_STATE_STEERED) != 0) {
        Link_CopyJointAngles(e, carrier);
    }
    e->event_flags |= ENTITY_EVENT_LINK_MOVED;
}

/* Snapped position (once): the body's centre moves to the centre of e->snap_pos_from. A steered source also
 * copies the body's position and the entity's accel into the unit's start words. */
static void Link_SnapPosition(Entity *e, Vec3 *centre, Vec3 *offset)
{
    RigidBody *body = e->body;
    Entity *source = e->snap_pos_from;
    EntityExtBase *ext;
    Transform *start_xf;
    Transform *start_xf_b;
    ZoneAccel *default_accel;

    Entity_GetCenter(centre, source);
    Link_SetBodyCentre(body, centre, offset);
    if ((source->state_flags & ENTITY_STATE_STEERED) != 0) {
        ext = e->ext.base;
        start_xf = (Transform *)((u8 *)ext + 0x198);
        start_xf_b = (Transform *)((u8 *)ext + 0x1c8);
        default_accel = (ZoneAccel *)((u8 *)ext + 0x1f8);
        Mem_Copy(&start_xf->pos, &body->xform.pos, 12);
        Mem_Copy(&start_xf_b->pos, &body->xform.pos, 12);
        Mem_Copy(&default_accel->dir, &ext->accel_dir, 12);
        default_accel->scale = ext->accel_scale;
    }
    e->state_flags &= ~ENTITY_STATE_SNAP_POS;
    e->event_flags |= ENTITY_EVENT_LINK_MOVED;
}

/* Snapped rotation (once): the body takes the rotation of e->snap_rot_from. A steered source also copies its
 * joint angles and sets the unit's two start rotations. */
static void Link_SnapRotation(Entity *e)
{
    RigidBody *body = e->body;
    Entity *source = e->snap_rot_from;
    EntityExtBase *ext;
    Transform *start_xf;
    Transform *start_xf_b;

    body->xform.rot = source->body->xform.rot;
    if ((source->state_flags & ENTITY_STATE_STEERED) != 0) {
        ext = e->ext.base;
        start_xf = (Transform *)((u8 *)ext + 0x198);
        start_xf_b = (Transform *)((u8 *)ext + 0x1c8);
        Link_CopyJointAngles(e, source);
        Mem_Copy(&start_xf->rot, &body->xform.rot, 0x24);
        Mem_Copy(&start_xf_b->rot, &body->xform.rot, 0x24);
    }
    e->state_flags &= ~ENTITY_STATE_SNAP_ROT;
    e->event_flags |= ENTITY_EVENT_ROT_SNAPPED;
}

/* Attached entity: aims the body at its target (ext->attach_id). A halted target detaches it. heading and
 * to_target are scratch Vec3s owned by the caller. */
static void Link_UpdateAttached(Entity *e, Vec3 *heading, Vec3 *to_target)
{
    GameWorld *world = g_world;
    EntityExtBase *ext = e->ext.base;
    Entity *target = world->entities[ext->attach_id - 1];
    RigidBody *body;
    RigidBody *target_body;
    Mat3 aim;
    f32 blend;

    if ((target->state_flags & ENTITY_STATE_HALTED) != 0) {
        e->ext.b->value_15c = 0.0f;
        e->ext.b->value_160 = 0.0f;
        ext->attach_id = 0;
        e->state_flags &= ~ENTITY_STATE_ATTACHED;
        return;
    }

    body = e->body;
    target_body = target->body;
    /* heading: the body's third rotation column */
    heading->x = body->xform.rot.row[0].z;
    heading->y = body->xform.rot.row[1].z;
    heading->z = body->xform.rot.row[2].z;
    to_target->x = target_body->xform.pos.x - body->xform.pos.x;
    to_target->y = target_body->xform.pos.y - body->xform.pos.y;
    to_target->z = target_body->xform.pos.z - body->xform.pos.z;

    if ((e->state_flags & ENTITY_STATE_STEERED) != 0) {
        Unit_SteerToward(e, heading, to_target, e->desc->kind != UNIT_KIND_K10);
        return;
    }
    if ((e->state_flags & 0x20u) != 0) {
        s32 pitch;
        s32 yaw;

        CamAngles_Delta(&pitch, &yaw, heading, &ext->accel_dir, to_target,
                        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    blend = (ext->attach_mode != 0) ? 0.25f : 1.0f;
    Mat3_FromForwardTransposed(&aim, to_target);
    Mat3_Slerp(&body->xform.rot, &body->xform.rot, &aim, blend);
}

/* Runs the link, carry, snap and attach steps of an entity: moves its body and grid node, and aims an
 * attached body at its target. */
void Entity_UpdateLinks(Entity *e)
{
    /* Scratch vectors for GetCenter and Mat3_MulVec3. In this harness those callees do not write back into
     * host locals, so they start at zero. */
    Vec3 centre = { 0.0f, 0.0f, 0.0f };
    Vec3 offset = { 0.0f, 0.0f, 0.0f };

    if ((e->state_flags & (ENTITY_STATE_LINKED | ENTITY_STATE_CARRIED | ENTITY_STATE_SNAP_POS | ENTITY_STATE_SNAP_ROT)) != 0) {
        if ((e->state_flags & ENTITY_STATE_LINKED) != 0) {
            Link_FollowCentre(e, &centre, &offset);
        }
        if ((e->state_flags & ENTITY_STATE_CARRIED) != 0) {
            Link_FollowCarrier(e);
        }
        if ((e->state_flags & ENTITY_STATE_SNAP_POS) != 0) {
            Link_SnapPosition(e, &centre, &offset);
        }
        if ((e->state_flags & ENTITY_STATE_SNAP_ROT) != 0) {
            Link_SnapRotation(e);
        }
        if ((e->state_flags & ENTITY_STATE_NO_GRID) == 0) {
            GridNode_Update(&e->grid);
        }
    }
    if ((e->state_flags & ENTITY_STATE_ATTACHED) != 0) {
        Link_UpdateAttached(e, &centre, &offset);
    }
}
