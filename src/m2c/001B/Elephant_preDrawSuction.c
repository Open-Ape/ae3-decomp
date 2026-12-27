#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Elephant.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Prepares the action of sucking for drawing, once per frame; it keeps the sound going. */
s32 Elephant_preDrawSuction(Elephant *self) {
    void **temp_a0;

    temp_a0 = self->link5A4;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x44)(temp_a0, &self->link5A4);
    return 0;
}
