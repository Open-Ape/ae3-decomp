#include "cinema_state.h"

/* Makes a function the current step of the film mode; it then runs in every phase of each frame. */
/* Begins a scene. */
void CinemaState_beginStep(CinemaState *state, void (*scene)(void))
{
    state->scene = scene;
    state->pending = 1;
    state->next = 0;
}
