#include "game.h"

/* Starts the entity on a track: a spline through the body's pose and the next two locators of the path. */
void Entity_StartSplineTrack(s32 entity_id, s32 path_id, s32 offset, u32 flags)
{
    GameWorld *world;
    Entity *e;
    SplineTrack *track;
    Spline *spline;
    RigidBody *body;
    Transform pose;
    const u8 *pc_next;
    const u8 *pc_after;

    if (path_id == 0) {
        return;
    }

    world = g_world;
    e = world->entities[entity_id - 1];
    track = ENTITY_TRACK(e);
    spline = &track->spline;

    /* The spline step restarts unless the track was already following a spline. */
    if ((track->head.flags & TRACK_SPLINE) == 0) {
        spline->step = 0.0f;
    }
    track->head.flags = (track->head.flags & TRACK_KEEP_SPEED) | (flags + TRACK_START_ADD);
    track->head.path_id = path_id;
    track->head.label = 0;
    track->head.locator_id = TRACK_LOCATOR_NONE;
    track->head.pc = (const u8 *)world->scripts[path_id - 1] + offset;

    Entity_SyncTrackBodyFlag(e);

    body = e->body;
    if (e->desc->kind < ENTITY_KIND_STATIC) {
        pose = body->xform;
    } else {
        /* A mesh body keeps its rotation; its centre is zero unless the model gives one. */
        pose.rot = body->xform.rot;
        pose.pos.x = 0.0f;
        pose.pos.y = 0.0f;
        pose.pos.z = 0.0f;
        if (body->model != NULL) {
            if ((body->node_flags & MESH_NODE_POS_SET) == 0) {
                pose.pos = body->xform.pos;
            } else {
                Xmtrx_LoadTransform(&body->xform);
                Xmtrx_TranslateNeg(&MESH_OFFSET(body->model));
                Xmtrx_StoreTranslation(&pose.pos);
            }
        }
    }

    if (track->head.target == NULL) {
        track->head.target = &body->xform;
    }

    spline->keys[0] = pose;
    spline->keys[1] = pose;

    /* The next two locators; when the track ends, the last key repeats the pose. */
    pc_next = Track_NextLocator(&spline->keys[2], track->head.path_id, track->head.pc);
    if (pc_next == NULL) {
        spline->keys[3] = pose;
        spline->keys[2] = pose;
    } else {
        pc_after = Track_NextLocator(&spline->keys[3], track->head.path_id, pc_next);
        if (pc_after == NULL) {
            spline->keys[3] = spline->keys[2];
        }
    }

    Spline_Rebuild(spline, 0.0f, 0.0f);
}
