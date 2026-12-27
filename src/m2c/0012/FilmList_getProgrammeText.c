#include "common.h"
#include "m2c_macros.h"

M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, void *);
extern M2C_UNK D_006C76A0;
extern M2C_UNK D_0072F3B8;

/* Name of the text for the television programme of a stage; the actor selection shows it when no unlocked film has the
 * selected monkey. */
M2C_UNK *FilmList_getProgrammeText(s32 arg0, void *arg1) {
    sprintf(&D_0072F3B8, &D_006C76A0, arg1);
    return &D_0072F3B8;
}
