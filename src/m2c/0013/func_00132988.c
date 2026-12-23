#include "cinema_state.h"

void func_00132958(CinemaState *state, void (*scene)(void));

/* Runs one phase of the current scene, from 0 to 4, and goes on to the next scene after the last phase. */
void func_00132988(CinemaState *state, s32 phase)
{
    if (state->scene != NULL) {
        state->phase = phase;
        state->scene();
        if (phase == 4 && state->next != NULL)
            func_00132958(state, state->next);
    }
}
