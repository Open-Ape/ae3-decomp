#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Elephant_MonkeyRider.h"

M2C_UNK enemy_System_releaseAnimSequences(s32);
M2C_UNK Puppet_destruct(void *);
M2C_UNK operator_delete(void *);
extern M2C_UNK monkey_rider_Process_vtable;
extern M2C_UNK Elephant_MonkeyRider_vtable;

/* Destroys a monkey on the elephant and gives its memory back. */
void Elephant_MonkeyRider_delete(Elephant_MonkeyRider *self) {
    s32 temp_t7;
    void *temp_s0;

    self->vtable = &Elephant_MonkeyRider_vtable;
    temp_s0 = self->unknown_8;
    if (temp_s0 != NULL) {
        Puppet_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    temp_t7 = self->unknown_C;
    if (temp_t7 != 0) {
        enemy_System_releaseAnimSequences(temp_t7);
    }
    self->vtable = &monkey_rider_Process_vtable;
    operator_delete(self);
}
