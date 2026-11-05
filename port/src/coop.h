/* The co-op campaign's calls from the port's other draw wrappers (coop.c). */
#ifndef COOP_H
#define COOP_H

void Coop_ViewsBegin(void);   /* before the views (Game_DrawViewports) */
void Coop_ViewClip(s32 view); /* before a view's camera: in a co-op level of 2+ views, clips to the view's rectangle */
void Coop_ViewsDone(void);    /* after the views: the whole screen again */

#endif
