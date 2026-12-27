#include "common.h"
#include "m2c_macros.h"

M2C_UNK FilmSave_reset();

/* Constructor for derived classes of the object that remembers a job on the memory card: no next steps, no job, films
 * of all players listed. */
void FilmSave_construct_base(void *arg0) {
    FilmSave_reset(arg0);
    M2C_FIELD(arg0, s8 *, 0x15) = 0;
}
