#include "common.h"
#include "m2c_macros.h"

/* Record of the film with this index, 256 bytes long; used by the film list on screen and by loading. */
s32 FilmList_getFilm(void *arg0, s32 arg1) {
    return M2C_FIELD(arg0, s32 *, 0xC) + (arg1 << 8);
}
