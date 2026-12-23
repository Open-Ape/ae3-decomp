#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectPlacerEntity_construct(void *);
void *func_0041B800(M2C_UNK);

void *EffectPlacerEntity_create(void) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x60);
    EffectPlacerEntity_construct(temp_v0);
    return temp_v0;
}
