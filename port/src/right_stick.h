/* Toy Commander's right stick (right_stick.c): the calls from the port's other wrappers. */
#ifndef RIGHT_STICK_H
#define RIGHT_STICK_H
void RightStick_LevelBegin(void);        /* Level_Begin: this level's mode (a play option) */
void RightStick_BeforeCamera(s32 view);  /* before the tick's Viewport_UpdateCamera: the game's own camera back */
void RightStick_AfterCamera(s32 view);   /* after it: keep that camera, turn the view's by its player's right stick */
void RightStick_ApplyAimJoints(Entity *e); /* wraps Entity_ApplyAimJoints (8c01a49c): a followed tank's turret yaw */
#endif
