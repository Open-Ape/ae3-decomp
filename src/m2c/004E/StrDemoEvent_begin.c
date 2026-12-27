/* Field names are inferred from access offsets and use. */
#include "common.h"

typedef struct {
    void *vt;
    u8 active;
    u8 gap5;
    _Bool flag6, flag7;
    s32 state;
    u8 gapC[0x38];
    s32 timer;
} State;

void effects_setPaused(s32);
void EntityKinds_constructFromFour(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
void entities_setRunningKinds(s32);
void sceneUpdate_setRunning(s32);
void stageFiles_endPreload(void);
void screenFade_fromLast(f32);
void ***getSceneManager(void);
s32 SceneManager_getFirst(void ****);
void StatusEnergy_fadeTo(void *, f32, f32);
void GadgetButtons_fadeTo(void *, f32, f32);
s32 **FirstPersonHelp_get(s32);
extern void *D_006A3318;
extern void *gadgetButtons_instance;

void StrDemoEvent_begin(State *self)
{
    s32 first, second;
    self->flag7 = 0;
    /* matching device: keep the first flag constant local to this store. */
    u8 on = 1;
    /* matching device: limit scheduling across this statement. */
    __asm__ volatile("" ::: "memory");
    /* matching device: limit reordering at this point. */
    __asm__("" : "+r"(on));
    self->active = on;
    self->timer = 0;
    stageFiles_endPreload();
    EntityKinds_constructFromFour(&first, 7, 0, 0, 0);
    entities_killKinds(first);
    EntityKinds_constructFromFour(&second, 1, 5, 0, 0);
    entities_setRunningKinds(second);
    *(s64 *)(SceneManager_getFirst((void ****)getSceneManager()) + 0x58) = 2;
    sceneUpdate_setRunning(1);
    StatusEnergy_fadeTo(D_006A3318, 0.0f, 0.08f);
    GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.08f);
    screenFade_fromLast(10000.0f);
    self->state = 0;
    self->flag6 = 0;
    effects_setPaused(0);
    *((u8 *)FirstPersonHelp_get(0) + 0x1C) = 1;
}
