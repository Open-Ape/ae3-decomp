#include "common.h"
#include "m2c_macros.h"

M2C_UNK FilmSave_reset();

/* Sets up the object that the film mode uses to load, list and save films on the memory card. */
void FilmSave_construct(void *arg0) {
    FilmSave_reset(arg0);
    M2C_FIELD(arg0, s8 *, 0x15) = 0;
}
