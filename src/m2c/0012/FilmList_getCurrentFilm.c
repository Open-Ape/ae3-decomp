#include "common.h"
#include "m2c_macros.h"

/* Record of the selected film: title, author, actors, set, music and what is finished; nearly all film screens use it. */
s32 FilmList_getCurrentFilm(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC) + (M2C_FIELD(arg0, s32 *, 8) << 8);
}
