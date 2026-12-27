#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
#include "game/entity/MatTriggerEntity.h"

extern s128 D_007196C0; /* "vehicleIF" */
extern s128 D_007196D0; /* "enemy" */

void MatTriggerEntity_onTouch(MatTriggerEntity *self, Entity *arg1) {
    s32 temp_t5;
    VehiclePart *part;

    if (self->updates >= 3) {
        if (self->vehicleOnly != 0) {
            part = arg1->vtable->query(arg1, D_007196C0);
            if (part != NULL) {
                if (M2C_FIELD(part->vehicle, s32 *, 0x58) == 0) {
                    goto block_4;
                }
            }
        } else {
block_4:
            if (arg1->vtable->query(arg1, D_007196D0) == 0) {
                temp_t5 = self->touches + 1;
                self->touches = temp_t5;
                if (self->once != 0) {
                    if (temp_t5 == 1) {
                        self->touched = (s8) temp_t5;
                    }
                } else {
                    self->touched = 1;
                }
            }
        }
    }
}
