#include "game.h"

/* The radius of a light's range: the square root of its larger squared distance. */
static f32 Light_RangeRadius(const Light *light)
{
    f32 range_sq;

    range_sq = light->far_sq > light->near_sq ? light->far_sq : light->near_sq;
    return sh4_fsqrt_rm(range_sq);
}

/* Whether a grid cell's box overlaps the light's shape: the sphere for modes 1 and 2, the cylinder for mode 3. */
static u32 Light_CellOverlaps(s32 mode, const ShapeRef *cell, const ShapeRef *light_shape)
{
    if (mode == 3) {
        return Shape_OverlapBoxCylinder(cell, light_shape);
    }
    return Shape_OverlapBoxSphere(cell, light_shape);
}

/* Unlinks the node's light from each grid cell in its range whose box does not overlap the light's shape. */
void GridNode_PruneLightCells(GridNode *node)
{
    Entity *owner = (Entity *)node->owner;
    EntityExtBase *ext = owner->ext.base;
    /* grid_on selects the light's shape: 1 and 2 a sphere of its range, 3 a cylinder along its axis */
    s32 mode = ext->grid_on;
    CollSphere sphere;
    ShapeCylinder cylinder;
    ShapeRef light_shape;
    ShapeRef cell_shape;
    GameWorld *world;
    SpatialGrid *grid;
    GridRange *range;
    Vec3 origin;
    Vec3 corner;
    s32 slab;
    s32 cell_z;
    s32 cell_y;
    s32 cell_x;

    if (mode == 1 || mode == 2) {
        Light *light = (Light *)owner->body;
        f32 radius = Light_RangeRadius(light);

        Sphere_Set(&sphere, &light->xform.pos, radius);
        light_shape.shape = (const BodyShape *)&sphere;
    } else if (mode == 3) {
        Light *light = (Light *)owner->body;
        f32 range_radius = Light_RangeRadius(light);
        Vec3 far_end;
        f32 tan_half;
        f32 end_radius;

        /* the far end: the light's position moved along its z axis (third column of the rotation) */
        far_end.x = light->xform.rot.row[0].z * range_radius + light->xform.pos.x;
        far_end.y = light->xform.rot.row[1].z * range_radius + light->xform.pos.y;
        far_end.z = light->xform.rot.row[2].z * range_radius + light->xform.pos.z;
        tan_half = Math_Tan((u32)(ext->anim_current / 2));
        /* EntityExtBase word 0x6c (no name yet) */
        end_radius = *(f32 *)((u8 *)ext + 0x6c) * tan_half;
        Shape_SetCylinder(&cylinder, &light->xform.pos, &far_end, 0.0009999999f, end_radius);
        light_shape.shape = (const BodyShape *)&cylinder;
    } else {
        return;
    }
    light_shape.offset.x = 0.0f;
    light_shape.offset.y = 0.0f;
    light_shape.offset.z = 0.0f;

    world = g_world;
    grid = world->mem.grid;
    range = GRID_NODE_RANGE(node);
    cell_shape.shape = &grid->cell_box;

    origin.x = sh4_fmac(grid->cell_len.x, (f32)range->min_x, grid->min.x);
    origin.y = sh4_fmac(grid->cell_len.y, (f32)range->min_y, grid->min.y);
    origin.z = sh4_fmac(grid->cell_len.z, (f32)range->min_z, grid->min.z);
    slab = grid->dim_x * grid->dim_y;

    corner.z = origin.z;
    for (cell_z = range->min_z; cell_z < range->max_z; cell_z++) {
        corner.y = origin.y;
        for (cell_y = range->min_y; cell_y < range->max_y; cell_y++) {
            corner.x = origin.x;
            for (cell_x = range->min_x; cell_x < range->max_x; cell_x++) {
                s32 index = cell_x + cell_y * grid->dim_x + cell_z * slab;
                GridCell *cell = &grid->cells[index];
                GridLink **link_slot = &cell->lights;
                GridLink *link = cell->lights;

                cell_shape.offset = corner;
                while (link != NULL) {
                    if (link->entity == owner) {
                        if (Light_CellOverlaps(mode, &cell_shape, &light_shape) == 0) {
                            link->type = 0;
                            *link_slot = link->next;
                            grid->link_count -= 1;
                        }
                        break;
                    }
                    link_slot = &link->next;
                    link = link->next;
                }
                corner.x += grid->cell_len.x;
            }
            corner.y += grid->cell_len.y;
        }
        corner.z += grid->cell_len.z;
    }
}
