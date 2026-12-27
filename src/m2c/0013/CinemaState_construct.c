#include "cinema_state.h"

/* Sets the state up; there is no scene yet. */
void CinemaState_construct(CinemaState *state)
{
    state->scene = 0;
    state->next = 0;
    state->pending = 1;
    state->unk10 = 1;
}
