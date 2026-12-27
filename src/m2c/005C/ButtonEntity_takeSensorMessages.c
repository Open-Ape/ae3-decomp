#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ButtonEntity.h"

M2C_UNK Octaword_fromText();
s32 MessagePipe_take();
extern M2C_UNK D_00716D00;
extern M2C_UNK D_00716D10;

/* Lets messages switch off the part of the button that notices hits, and switch it on again. */
void ButtonEntity_takeSensorMessages(ButtonEntity *self) {
    u8 sp[0x20];
    u8 temp_t6;

    temp_t6 = self->enabled;
    if (temp_t6 != 0) {
        if (temp_t6 == 1) {
            Octaword_fromText(sp, &D_00716D00);
            if (MessagePipe_take(&self->messages[0], sp) != 0) {
                self->enabled = 0U;
            }
        }
    } else {
        Octaword_fromText(sp, &D_00716D10);
        if (MessagePipe_take(&self->messages[0], sp) != 0) {
            self->enabled = 1U;
        }
    }
}
