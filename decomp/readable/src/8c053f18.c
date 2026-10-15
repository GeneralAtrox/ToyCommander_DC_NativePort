#include "game.h"

/* Pushes a light onto the front of g_lightList. */
void Light_AddToList(Light *light)
{
    light->next = g_lightList;
    g_lightList = light;
}
