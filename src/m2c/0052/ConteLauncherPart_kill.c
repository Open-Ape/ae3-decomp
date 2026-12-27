#include "common.h"
#include "m2c_macros.h"

M2C_UNK Entity_kill(s32);

/* Removes the film shoot from the stage; others reach it through the part named conte of the entity. */
void ConteLauncherPart_kill(void *arg0) {
    Entity_kill(M2C_FIELD(arg0, s32 *, 4));
}
