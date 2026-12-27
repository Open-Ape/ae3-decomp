#include "cinema_state.h"

/* Ends the current scene; no other one begins. */
void CinemaState_end(CinemaState *state)
{
    state->next = state->scene = 0;
    state->pending = 1;
}
