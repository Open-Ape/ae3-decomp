#include "cinema_state.h"

/* Ends the current scene; no other one begins. */
void func_00132974(CinemaState *state)
{
    state->next = state->scene = 0;
    state->pending = 1;
}
