#include "common.h"
#include "m2c_macros.h"

M2C_UNK FilmList_exit();

/* Sets up the music part of the film list when the film mode starts: nothing loaded, no number selected. */
void FilmList_init(void *arg0) {
    FilmList_exit();
    M2C_FIELD(arg0, s32 *, 0x14) = -1;
}
