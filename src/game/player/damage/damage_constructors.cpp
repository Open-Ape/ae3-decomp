/*
 * Belongs to damage.cpp: the makers of the three states that have a view inside of them. They only match with -fforce-addr, with which all
 * addresses inside of a new object are counted from its start.
 */
#include "game/player/player.h"
#include "game/player/damage.h"
#include "voice_line.h"

extern const ShortName SPRING_DAMAGE asm("D_007104B0");         /* "SpringDamage" */
extern const ShortName DIE asm("D_00710630");                   /* "Die" */
extern const char SPIN[] asm("D_00710648");                     /* "dmg_s_spin" */
typedef PlayerState *(PlayerDie::*DieStep)();
extern const DieStep DIE_BEGIN asm("PlayerDie_Step_Begin");               /* &PlayerDie::begin */
extern "C" const char PlayerState_methods[] asm("_ZTV11PlayerState");
extern "C" const char PlayerDieNoEnergy_methods[] asm("_ZTV17PlayerDieNoEnergy");
extern "C" const char PlayerDieCamera_methods[] asm("_ZTV15PlayerDieCamera");

inline PlayerDie::PlayerDie(PlayerBody *body, s32 cause, const char *motion, s32 voice)
    : PlayerState(DIE, body), step(DIE_BEGIN), cause(cause), motion(motion), voice(voice)
{
}

inline PlayerSpringDamage::PlayerSpringDamage(PlayerBody *body)
    : PlayerState(SPRING_DAMAGE, body), step(&PlayerSpringDamage::begin), waitFrames(0), camera(this)
{
}

inline PlayerDieFall::PlayerDieFall(PlayerBody *body) : PlayerDie(body, DIE_FALL, SPIN, VOICE_LINE(33)), camera(this)
{
}

extern "C" PlayerState *PlayerSpringDamage_create(PlayerBody *body)
{
    return new PlayerSpringDamage(body);
}

/* new PlayerDieNoEnergy(body), written out: here the compiler left the constructors of the class of all states and of the view as functions
 * of their own. */
extern "C" void PlayerState_construct(PlayerState *self, u128 name, PlayerBody *body);
#ifndef VERSION_SCPS_15096
extern "C" void PlayerDieCamera_construct(PlayerDieCamera *self, PlayerState *owner);
#endif

extern "C" PlayerState *PlayerDieNoEnergy_create(PlayerBody *body)
{
    PlayerDieNoEnergy *state = (PlayerDieNoEnergy *)operator new(sizeof(PlayerDieNoEnergy));
    PlayerState_construct(state, DIE, body);
    state->cause = DIE_NO_ENERGY;
    state->dizzyFrames = 0;
    state->step = DIE_BEGIN;
    state->landFrames = 0;
    state->sinks = false;
    state->motion = SPIN;
    state->voice = 27;
    *(const void **)state = PlayerDieNoEnergy_methods + 8;
#ifndef VERSION_SCPS_15096
    PlayerDieCamera_construct(&state->camera, state);
#endif
    return state;
}

extern "C" PlayerState *PlayerDieFall_create(PlayerBody *body)
{
    return new PlayerDieFall(body);
}

extern "C" void PlayerState_construct(PlayerState *self, u128 name, PlayerBody *body)
{
    self->name = name;
    self->body = body;
    *(const void **)self = PlayerState_methods + 8;
    self->inner = 0;
    self->isTop = false;
    self->wantsTop = false;
    self->innerChanged = false;
}

#ifndef VERSION_SCPS_15096
extern "C" void CameraRequest_construct_base(CameraRequest *self, s32 priority) asm("CameraRequest_construct_base");

extern "C" void PlayerDieCamera_construct(PlayerDieCamera *self, PlayerState *owner)
{
    CameraRequest_construct_base(self, 300);
    self->owner = owner;
    *(u8 *)&self->active = false;
    *(const void **)self = PlayerDieCamera_methods + 8;
}
#endif
