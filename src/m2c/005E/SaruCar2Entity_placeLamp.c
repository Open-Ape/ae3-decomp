#include "common.h"
#include "m2c_macros.h"
#include "game/entity/SaruCar2Entity.h"

M2C_UNK EffectPlacement_setMatrix();
s32 EffectHandle_isAlive();
M2C_UNK EffectHandle_remove();
s32 EffectHandle_placement();
s32 LocatorSet_getMatrix();
M2C_UNK Matrix_construct();

/* Keeps the colored light at the lamp of the car, or ends it once the car has blown up; called before each drawing. */
void SaruCar2Entity_placeLamp(SaruCar2Entity *self) {
    u8 sp[0x40];
    void *temp_s1;

    temp_s1 = &self->fB5C;
    if (self->fC0C != 0) {
        Matrix_construct(sp);
        LocatorSet_getMatrix((s32)self->bones, self->lampMark, sp);
        EffectPlacement_setMatrix(EffectHandle_placement(temp_s1), sp);
    } else if (EffectHandle_isAlive(temp_s1) != 0) {
        EffectHandle_remove(temp_s1);
    }
}
