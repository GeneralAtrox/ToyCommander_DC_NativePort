#include "game.h"

/* Fits the bounding sphere of a shape body to its geometry, dispatching on the shape type. */
void Shape_FitBound(BodyShape *shape)
{
    ShapeBody *body = SHAPE_BODY(shape);

    if (shape->type == BODY_SHAPE_BOX) {
        Shape_FitBoxBound(&body->box);
        return;
    }
    if (shape->type == BODY_SHAPE_CYLINDER) {
        Shape_FitCylinderBound(&body->cylinder);
        return;
    }
    if (shape->type == BODY_SHAPE_HULL) {
        Shape_FitHullBound(&body->hull);
        return;
    }
}
