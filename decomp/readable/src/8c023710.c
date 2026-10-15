#include "game.h"

/* Moves a bound menu body to the menu's fixed position (x, y, 0). */
static void Menu_PlaceBody(RigidBody **slot)
{
    RigidBody *body = *slot;

    if (body == NULL) {
        return;
    }
    body->xform.pos.x = MENU_PLACED_X;
    body->xform.pos.y = MENU_PLACED_Y;
    body->xform.pos.z = 0.0f;
}

/* Makes an icon node an unrotated, culled copy of the body's mesh. */
static void Menu_BindIcon(RigidBody *body, MenuIconNode *icon)
{
    BodyModel *model = body->model;

    Mem_Zero(icon, (u32)sizeof(MenuIconNode));
    Mat3_SetScale(&icon->node.xform.rot, 1.0f);
    icon->node.flags = MESH_NODE_CULL;
    icon->node.mesh = (Mesh *)model;
}

/* Binds a menu slot to the entity's body: an icon copy of its mesh, or the body itself. */
void Menu_BindSlot(s32 entity_id, s32 slot)
{
    RigidBody *body = NULL;

    if (entity_id <= ENTITY_NONE) {
        return;
    }
    if (slot < MENU_SLOT_ICON_FIRST || slot > MENU_SLOT_LAST) {
        return;
    }
    if (slot <= MENU_SLOT_ICON_LAST) {
        (void)MenuObj_Bind(entity_id, &body);
        if (body == NULL) {
            return;
        }
        Menu_BindIcon(body, &g_menuIconNodes[slot - MENU_SLOT_ICON_FIRST]);
        return;
    }
    if (slot >= MENU_SLOT_LIST_FIRST && slot <= MENU_SLOT_LIST_LAST) {
        (void)MenuObj_Bind(entity_id, &g_menuSlotBodies[slot - MENU_SLOT_LIST_FIRST]);
        return;
    }

    switch (slot) {
    case MENU_SLOT_ACTOR_A:
        (void)MenuObj_Bind(entity_id, &g_menuActors.body_a);
        break;

    case MENU_SLOT_ACTOR_B:
        (void)MenuObj_Bind(entity_id, &g_menuActors.body_b);
        break;

    case MENU_SLOT_BODY_2D:
        (void)MenuObj_Bind(entity_id, &g_menuSlotBody2D);
        Menu_PlaceBody(&g_menuSlotBody2D);
        break;

    case MENU_SLOT_BODY_67:
        (void)MenuObj_Bind(entity_id, &g_menuSlotBody67);
        Menu_PlaceBody(&g_menuSlotBody67);
        break;

    case MENU_SLOT_BODY_70:
        (void)MenuObj_Bind(entity_id, &g_menuSlotBody70);
        Menu_PlaceBody(&g_menuSlotBody70);
        break;

    case MENU_SLOT_MENU_3:
        (void)MenuObj_Bind(entity_id, &g_menuBodies[3]);
        break;

    case MENU_SLOT_MENU_4:
        (void)MenuObj_Bind(entity_id, &g_menuBodies[4]);
        break;

    default:
        break;
    }
}
