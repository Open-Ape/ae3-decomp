#include "common.h"
#include "m2c_macros.h"
#include "game/minigames/ApeFistComputer.h"

extern M2C_UNK ApeFistComputer_vtable;

/* Prepares a computer fighter of Ape Fist, which gives no vibration; made for each round when only one person plays. */
void ApeFistComputer_construct(ApeFistComputer *self) {
    ApeFistChar_construct_base(self);
    self->unknown_2D30 = 0;
    self->vtable = &ApeFistComputer_vtable;
}
