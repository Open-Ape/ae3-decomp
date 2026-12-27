#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyRider.h"

M2C_UNK enemy_System_releaseAnimSequences(s32);
M2C_UNK Puppet_destruct(void *);
M2C_UNK operator_delete(void *);
extern M2C_UNK enemy_MonkeyRider_vtable;
extern M2C_UNK monkey_rider_Process_vtable;

/* Destroys the rider's resources and frees the rider itself on virtual deletion. */
void enemy_MonkeyRider_delete(enemy_MonkeyRider *self) {
    s32 temp_t7;
    void *temp_s0;

    self->vtable = &enemy_MonkeyRider_vtable;
    temp_s0 = self->anim;
    if (temp_s0 != NULL) {
        Puppet_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    temp_t7 = (s32)self->table;
    if (temp_t7 != 0) {
        enemy_System_releaseAnimSequences(temp_t7);
    }
    self->vtable = &monkey_rider_Process_vtable;
    operator_delete(self);
}
