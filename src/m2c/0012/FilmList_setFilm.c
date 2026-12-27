#include "common.h"
#include "m2c_macros.h"

M2C_UNK memcpy(s32, s32, M2C_UNK);

/* Copies a complete film record into the list, for example one that was read from the memory card. */
void FilmList_setFilm(void *arg0, s32 arg1, s32 arg2) {
    memcpy(M2C_FIELD(arg0, s32 *, 0xC) + (arg1 << 8), arg2, 0x100);
}
