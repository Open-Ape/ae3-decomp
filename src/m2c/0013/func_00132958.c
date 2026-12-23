#include "cinema_state.h"

/* Begins a scene. */
void func_00132958(CinemaState *state, void (*scene)(void))
{
    state->scene = scene;
    state->pending = 1;
    state->next = 0;
}
