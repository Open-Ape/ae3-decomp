#include "cinema_state.h"

/* Sets the state up; there is no scene yet. */
void func_00132930(CinemaState *state)
{
    state->scene = 0;
    state->next = 0;
    state->pending = 1;
    state->unk10 = 1;
}
