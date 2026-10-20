#include "game.h"

/* Moves a body by its mesh offset (the model offset rotated by the body), subtracting it or adding it.
 * scratch receives the rotated offset. */
static void Body_MoveByMeshOffset(RigidBody *body, Vec3 *scratch, s32 subtract)
{
    Mat3_MulVec3(scratch, &body->xform.rot, &body->model->offset);
    if (subtract) {
        body->xform.pos.x = body->xform.pos.x - scratch->x;
        body->xform.pos.y = body->xform.pos.y - scratch->y;
        body->xform.pos.z = body->xform.pos.z - scratch->z;
    } else {
        body->xform.pos.x = body->xform.pos.x + scratch->x;
        body->xform.pos.y = body->xform.pos.y + scratch->y;
        body->xform.pos.z = body->xform.pos.z + scratch->z;
    }
}

/* Puts a body at a centre point. A mesh offset already applied is removed first and added back after. */
static void Body_SetCentre(RigidBody *body, const Vec3 *centre, Vec3 *scratch)
{
    s32 had_offset = (body->node_flags & MESH_NODE_POS_SET) != 0;

    if (had_offset && body->model != NULL) {
        Body_MoveByMeshOffset(body, scratch, 1);
        body->node_flags &= ~MESH_NODE_POS_SET;
    }
    body->xform.pos = *centre;
    if (had_offset && body->model != NULL) {
        Body_MoveByMeshOffset(body, scratch, 0);
        body->node_flags |= MESH_NODE_POS_SET;
    }
}

/* Copies the joint angles of one pose (the position and scale are left alone). */
static void JointPose_CopyAngles(JointPose *dst, const JointPose *src)
{
    dst->rot_x = src->rot_x;
    dst->rot_y = src->rot_y;
    dst->rot_z = src->rot_z;
    dst->unknown_12 = src->unknown_12;
}

/* Updates an entity that follows other entities: its link, carrier and snap sources set its body
 * and unit data, then its grid node is updated. An attached entity is steered toward or turned to
 * its target. */
void Entity_UpdateLinks(Entity *e)
{
    /* Shared scratch vectors: offset holds the rotated mesh offset, then the vector to the target;
     * point holds a centre, then the body's z axis. */
    Vec3 offset;
    Vec3 point;

    if (e->state_flags & (ENTITY_STATE_LINKED | ENTITY_STATE_CARRIED | ENTITY_STATE_SNAP_POS | ENTITY_STATE_SNAP_ROT)) {
        RigidBody *body = e->body;

        if (e->state_flags & ENTITY_STATE_LINKED) {
            Entity_GetCenter(&point, e->link);
            Body_SetCentre(body, &point, &offset);
            e->event_flags |= ENTITY_EVENT_LINK_MOVED;
        }

        if (e->state_flags & ENTITY_STATE_CARRIED) {
            body->xform.rot = e->carrier_body->xform.rot;
            if (e->carrier->state_flags & ENTITY_STATE_HALTED_A) {
                JointPose *poses = Entity_GetJointPoses(e);

                if (poses != NULL) {
                    JointPose_CopyAngles(poses + 1, Entity_GetJointPoses(e->carrier) + 1);
                }
            }
            e->event_flags |= ENTITY_EVENT_LINK_MOVED;
        }

        if (e->state_flags & ENTITY_STATE_SNAP_POS) {
            Entity_GetCenter(&point, e->snap_pos_from);
            Body_SetCentre(body, &point, &offset);
            if (e->snap_pos_from->state_flags & ENTITY_STATE_HALTED_A) {
                UnitExt *unit = ENTITY_UNIT(e);

                Mem_Copy(&unit->start_xf.pos, &body->xform.pos, sizeof(Vec3));
                Mem_Copy(&unit->start_xf_b.pos, &body->xform.pos, sizeof(Vec3));
                Mem_Copy(&unit->default_accel_dir, &e->ext.base->accel_dir, sizeof(Vec3));
                unit->default_accel_scale = e->ext.base->accel_scale;
            }
            e->state_flags &= ~ENTITY_STATE_SNAP_POS;
            e->event_flags |= ENTITY_EVENT_LINK_MOVED;
        }

        if (e->state_flags & ENTITY_STATE_SNAP_ROT) {
            Entity *from = e->snap_rot_from;

            body->xform.rot = from->body->xform.rot;
            if (from->state_flags & ENTITY_STATE_HALTED_A) {
                JointPose *poses = Entity_GetJointPoses(e);
                UnitExt *unit = ENTITY_UNIT(e);

                if (poses != NULL) {
                    JointPose_CopyAngles(poses + 1, Entity_GetJointPoses(from) + 1);
                }
                Mem_Copy(&unit->start_xf.rot, body, sizeof(Mat3));
                Mem_Copy(&unit->start_xf_b.rot, body, sizeof(Mat3));
            }
            e->state_flags &= ~ENTITY_STATE_SNAP_ROT;
            e->event_flags |= ENTITY_EVENT_ROT_SNAPPED;
        }

        if ((e->state_flags & ENTITY_STATE_NO_GRID) == 0) {
            GridNode_Update(&e->grid);
        }
    }

    if (e->state_flags & ENTITY_STATE_ATTACHED) {
        Entity *target = g_world->entities[e->ext.base->attach_id - 1];
        RigidBody *target_body = target->body;
        RigidBody *body = e->body;

        if (target->state_flags & ENTITY_STATE_HALTED) {
            e->ext.b->value_15c = 0.0f;
            e->ext.b->value_160 = 0.0f;
            e->ext.base->attach_id = 0;
            e->state_flags &= ~ENTITY_STATE_ATTACHED;
            return;
        }

        /* The body's z axis (the third column of its rotation), and the vector from the body to its target. */
        point.x = body->xform.rot.row[0].z;
        point.y = body->xform.rot.row[1].z;
        point.z = body->xform.rot.row[2].z;
        offset.x = target_body->xform.pos.x - body->xform.pos.x;
        offset.y = target_body->xform.pos.y - body->xform.pos.y;
        offset.z = target_body->xform.pos.z - body->xform.pos.z;

        if (e->state_flags & ENTITY_STATE_HALTED_A) {
            Unit_SteerToward(e, &point, &offset, e->desc->kind != ENTITY_KIND_UNIT_K10);
            return;
        }
        if (e->state_flags & 0x20u) {
            s32 pitch;
            s32 yaw;

            CamAngles_Delta(&pitch, &yaw, &point, &e->ext.base->accel_dir, &offset,
                            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            return;
        }
        {
            Mat3 target_rot;
            f32 blend = (e->ext.base->attach_mode != 0) ? 0.25f : 1.0f;

            Mat3_FromForwardTransposed(&target_rot, &offset);
            Mat3_Slerp(&body->xform.rot, &body->xform.rot, &target_rot, blend);
        }
    }
}
