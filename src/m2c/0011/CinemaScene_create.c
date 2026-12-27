#include "common.h"
#include "m2c_macros.h"

void *operator_new(M2C_UNK);
void CinemaScene_construct(void *);

/* Makes the scene of the film mode; called when the game changes to the screen named cinema. */
void *CinemaScene_create(void) {
    void *temp_v0;

    temp_v0 = operator_new(0x18);
    CinemaScene_construct(temp_v0);
    return temp_v0;
}
