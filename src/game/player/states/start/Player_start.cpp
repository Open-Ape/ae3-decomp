/*
 * Belongs to states.cpp. Alone because of its build.flags: only with a short list of pending loads and stores does the compiler
 * store the flags before the name.
 */
#include "game/player/player.h"

extern "C" {
void *_Znwj(u32 size);
extern char PlayerTopState_methods[] asm("_ZTV14PlayerTopState");    /* the table of the virtual methods */
}

struct StepWords {
    s32 code, unknown_04;
};

static const ShortName TOP_STATE = { "TopState" };
typedef PlayerState *(PlayerTopState::*Step)();
extern const Step BEGIN asm("D_007110A0");          /* &PlayerTopState::begin */

/*
 * new PlayerTopState(body), written out, and its first update: the player puts his costume on and stands. Called once, after the
 * player is made. What the update asks for does not matter: TopState never ends.
 */
extern "C" void Player_start(Player *self, PlayerBody *body)
{
    PlayerTopState *state = (PlayerTopState *)_Znwj(sizeof(PlayerTopState));
    state->inner = 0;
    /* matching device: written as bool, which may change places with the other fields. */
    (bool &)state->isTop = true;
    (bool &)state->wantsTop = false;
    (bool &)state->innerChanged = false;
    u128 name = TOP_STATE;
    /* matching device: the flags are stored before the name. */
    asm("" : "+r"(name) : : "memory");
    state->name = name;
    state->body = body;
    StepWords *step = (StepWords *)&state->step;
    s32 code = ((const StepWords *)&BEGIN)->code;
    /* matching device: the name is stored between the two halves of the step. */
    asm("" : "+m"(state->name) : "r"(code));
    /* matching device: the second half uses the register of its address. */
    register s32 rest asm("t5") = ((const StepWords *)&BEGIN)->unknown_04;
    /* matching device: the player gets the state between the two halves of the address of the table. */
    register char *table asm("t7");
    asm("lui %0,%%hi(%3)\n\tsw %2,%1\n\taddiu %0,%0,%%lo(%3)"
        : "=&r"(table), "=m"(*(PlayerState **)&self->state)
        : "r"(state), "i"(PlayerTopState_methods + 8) : "memory");
    *(char **)state = table;
    step->code = code;
    step->unknown_04 = rest;
    /* matching device: the call is scheduled by itself. */
    while (0) {}
    PlayerState_updateAll(state);
}
