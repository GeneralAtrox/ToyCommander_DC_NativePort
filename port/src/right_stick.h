/* Toy Commander's right stick (right_stick.c): the calls from the port's other wrappers. */
#ifndef RIGHT_STICK_H
#define RIGHT_STICK_H
void RightStick_LevelBegin(void);        /* Level_Begin: this level's mode (a play option) */
void RightStick_LevelEnd(void);          /* Scene_Finish: no level is played (the mouse look and steering stop) */
int RightStick_MouseOk(void);            /* a level is played (not an attract demo): the mouse may look and steer */
void RightStick_BeforeCamera(s32 view);  /* before the tick's Viewport_UpdateCamera: the game's own camera back */
void RightStick_AfterCamera(s32 view);   /* after it: keep that camera, turn the view's by its player's right stick */
void RightStick_ApplyAimJoints(Entity *e); /* wraps Entity_ApplyAimJoints (8c01a49c): a followed tank's turret yaw */
/* mouse_steer.c: the kit's mouse steering for player 1, on only while flying in a played level */
void MouseSteer_Frame(void);             /* every frame (player 1's InputMap_Update, pad_buttons.c) */
int MouseSteer_On(void);
#endif
