#include "common.h"
#include "m2c_macros.h"

M2C_UNK IdleTimer_construct(void *);
void *operator_new(M2C_UNK);
extern M2C_UNK CharacterSelectScene_vtable;

/* Makes the scene in which the player chooses the boy or the girl; opened from the title screen or after the film
 * scene01. */
void *CharacterSelectScene_create(void) {
    void *temp_v0;

    temp_v0 = operator_new(0xC);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &CharacterSelectScene_vtable;
    IdleTimer_construct(temp_v0 + 8);
    return temp_v0;
}
