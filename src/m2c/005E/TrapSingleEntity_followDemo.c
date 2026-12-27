#include "common.h"
#include "m2c_macros.h"
#include "game/entity/TrapSingleEntity.h"

s32 MessagePipe_takeText(void *, M2C_UNK *);
extern M2C_UNK D_007195D0;
extern M2C_UNK D_007195E0;

/* Notes from the messages demo_enter and demo_exit whether a cutscene is running; called in each update. */
void TrapSingleEntity_followDemo(TrapSingleEntity *self) {
    u8 temp_t6;

    temp_t6 = self->f8A0;
    if (temp_t6 == 0) {
        if (MessagePipe_takeText(&self->messages[0], &D_007195D0) != 0) {
            self->f8A0 = 1U;
        }
    } else if (temp_t6 == 1) {
        if (MessagePipe_takeText(&self->messages[0], &D_007195E0) != 0) {
            self->f8A0 = 0U;
        }
    }
}
