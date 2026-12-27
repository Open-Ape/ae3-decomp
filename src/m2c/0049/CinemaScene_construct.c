#include "common.h"
#include "m2c_macros.h"
#include "game/cinema/CinemaScene.h"

void CinemaState_beginStep(M2C_UNK **, M2C_UNK *);
M2C_UNK ProcessList_construct(void *);
M2C_UNK **cinemaState_getInstance();
extern M2C_UNK CinemaScene_vtable;
extern M2C_UNK CinemaFrameEnd_vtable;
extern M2C_UNK CinemaFrameMiddle_vtable;
extern M2C_UNK CinemaFrameBegin_vtable;
extern M2C_UNK cinemaEntry_start;

/* Sets up the scene of the film mode with its three processes for each frame, and makes the entry step the first one. */
void CinemaScene_construct(CinemaScene *self) {
    self->unknown_4 = 0;
    self->vtable = &CinemaScene_vtable;
    ProcessList_construct(self->list);
    *(M2C_UNK **)&self->first = &CinemaFrameBegin_vtable;
    *(M2C_UNK **)&self->second = &CinemaFrameMiddle_vtable;
    cinemaState_getInstance();
    CinemaState_beginStep(cinemaState_getInstance(), &cinemaEntry_start);
    *(M2C_UNK **)&self->third = &CinemaFrameEnd_vtable;
}
