#include "common.h"
#include "game/enemies/SkyGeneratorPathSource.h"
extern s32 SkyGeneratorPathSource_vtable;

/* Initializes the sky generator's path source with its owner and no next index selected. */
void SkyGeneratorPathSource_construct(SkyGeneratorPathSource *self, s32 arg1) {
    s32 var_t6;

    *(s32 *)&self->owner = arg1;
    self->next = -1;
    self->vtable = &SkyGeneratorPathSource_vtable;
    var_t6 = 1;
    do {
        --var_t6;
    } while (var_t6 != -1);
}
