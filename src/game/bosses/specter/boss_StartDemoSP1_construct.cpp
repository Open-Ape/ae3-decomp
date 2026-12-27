/* The constructor of the demo of the first fight; the rest of the class stands in ../specter.cpp. */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/specter_local.h"

extern "C" {
extern const void *boss_StartDemoSP1_vtable[];
void boss_DemoEvent_construct(boss_DemoEvent *self);        /* its constructor */
void boss_Motion_constructEmpty(boss_Motion *self);         /* its constructor */
void boss_Effect_construct(boss_Effect *self);              /* its constructor */
void boss_Sound_construct(boss_Sound *self);                /* its constructor */
void boss_Stream_play(boss_Stream *self, const char *name); /* asks for a stream */
void screenFade_toBlack(f32 seconds);        /* the picture goes dark */

/* Creates the demo in which Specter comes on his turtle: called by the manager of the stage specter1_c, only the first time. Asks
 * for the speech, stops the player and lets the game wait; doUpdate begins when the speech can play. */
void boss_StartDemoSP1_construct(boss_StartDemoSP1 *self)
{
    boss_bossBase_construct_base(self, nameOf(Octaword_fromText("StartDemoSP1")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS);
    *(const void ***)self = boss_StartDemoSP1_vtable;
    boss_DemoEvent_construct(&self->event);
    boss_Motion_constructEmpty(&self->face);
    self->speech.number = -1;
    self->speech.time = 0.0f;
    boss_Effect_construct(&self->chairEffect);
    /* matching device: counts down to -1, as the compiler does for an array of objects. */
    boss_Effect *engine = self->engines;
    s32 left = 3;
    do {
        left--;
        boss_Effect_construct(engine);
        engine++;
    } while (left != -1);
    boss_Sound_construct(&self->turtleSound1);
    boss_Sound_construct(&self->turtleSound2);
    boss_Sound_construct(&self->turtleSound3);
    boss_Sound_construct(&self->turtleSound4);
    boss_Stream_play(&self->speech, "D_S014");
    screenFade_toBlack(0.0001f);
    self->body = 0;
    self->chair = 0;
    boss_holdPlayer();
    stageCommand_beginModelEvent(&self->event);
}

}
