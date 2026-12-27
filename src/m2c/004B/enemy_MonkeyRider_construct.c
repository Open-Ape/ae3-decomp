#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyRider.h"

M2C_UNK boss_HitHistory_construct();
extern M2C_UNK enemy_MonkeyRider_vtable;

/* Sets up an empty rider with fresh hit history and an invalid lamp effect handle when the vehicle is constructed. */
void enemy_MonkeyRider_construct(enemy_MonkeyRider *self) {
    void *var_s0;

    self->unknown_4 = 0;
    var_s0 = self;
    self->vtable = &enemy_MonkeyRider_vtable;
    M2C_FIELD(var_s0, s32 *, 8) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC) = 0;
    boss_HitHistory_construct((u8 *)self + 0x10);
    M2C_FIELD(var_s0, s16 *, 0x2F0) = -1;
    M2C_FIELD(var_s0, s16 *, 0x2F2) = -1;
    return;
}
