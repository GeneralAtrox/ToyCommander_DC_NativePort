#include "game.h"

/* Applies the camera's projection. With a camera entity, its projection and body transform are used; without one,
 * the shared world's projection. */
void Camera_ApplyProjection(void)
{
    Entity *camera = g_cameraEntity;
    RigidBody *body;

    if (camera == NULL) {
        Projection_Apply(&g_sharedWorld.proj);
        return;
    }
    body = camera->body;
    Projection_Apply(&g_entityCamProj);
    Camera_SetTransform(&body->xform);
}
