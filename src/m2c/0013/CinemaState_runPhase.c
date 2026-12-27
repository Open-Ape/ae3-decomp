#include "cinema_state.h"

void CinemaState_beginStep(CinemaState *state, void (*scene)(void));

/* Runs one phase of the current scene, from 0 to 4, and goes on to the next scene after the last phase. */
void CinemaState_runPhase(CinemaState *state, s32 phase)
{
    if (state->scene != NULL) {
        state->phase = phase;
        state->scene();
        if (phase == 4 && state->next != NULL)
            CinemaState_beginStep(state, state->next);
    }
}
