#include "common.h"
#include "m2c_macros.h"
#include "game/entity/SubCameraEntity.h"
typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find(const Key *);
void SubCameraEntityArea_addCollision(u128 *, int);

void SubCameraEntity_preDraw(SubCameraEntity *self) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_a0;
    s32 end;
    s32 var_a0_2;
    s32 var_s1;
    s32 var_t6;
    s32 var_t7;
    u8 temp_t7_3;
    Entry *temp_v0;
    void *var_s0;

    var_s0 = self;
    var_s1 = 0;
    /* matching device: extend the lifetime of var_s0 across adjacent operations. */
    __asm__ volatile("" : "+r"(var_s0));
    temp_t7 = (s32)self->targets.begin;
    M2C_FIELD(var_s0, u8 *, 0xCC) = (u8) M2C_FIELD(self, u8 *, 0xDC);
    M2C_FIELD(sp, s32 *, 0x0) = temp_t7;
    /* matching device: separate the two operations for scheduling. */
    __asm__ volatile("");
    end = M2C_FIELD(var_s0, s32 *, 0xC0);
    var_a0 = temp_t7;
    /* matching device: limit scheduling across this statement. */
    __asm__ volatile("" ::: "memory");
loop_1:
    if (var_a0 != end) {
        temp_v0 = entities_find((const Key *)var_a0);
        if (temp_v0 != NULL) {
            var_s1 = 1;
            M2C_FIELD(M2C_FIELD(var_s0, void **, 0x58), s128 *, 0x40) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
        } else {
            end = M2C_FIELD(var_s0, s32 *, 0xC0);
            temp_t7_2 = M2C_FIELD(sp, s32 *, 0x0) + 0x20;
            M2C_FIELD(sp, s32 *, 0x0) = temp_t7_2;
            var_a0 = temp_t7_2;
            goto loop_1;
        }
    }
    if (var_s1 == 0) {
        M2C_FIELD(M2C_FIELD(var_s0, void **, 0x58), s128 *, 0x40) = (s128) M2C_FIELD(var_s0, s128 *, 0xA0);
    }
    var_t6 = M2C_FIELD(var_s0, s32 *, 0xB0);
    var_t7 = M2C_FIELD(var_s0, s32 *, 0xB4);
    var_a0_2 = var_t6;
    M2C_FIELD(sp, s32 *, 0x4) = var_t6;
loop_7:
    if (var_t6 != var_t7) {
        SubCameraEntityArea_addCollision((u128 *)var_a0_2, (s32)var_s0);
        var_t6 = M2C_FIELD(var_s0, s32 *, 0xB4);
        var_t7 = M2C_FIELD(sp, s32 *, 0x4) + 0x60;
        M2C_FIELD(sp, s32 *, 0x4) = var_t7;
        var_a0_2 = var_t7;
        goto loop_7;
    }
    temp_t7_3 = M2C_FIELD(var_s0, u8 *, 0x5D);
    M2C_FIELD(var_s0, u8 *, 0x5C) = temp_t7_3;
    if (temp_t7_3 != 0) {
        if (M2C_FIELD(var_s0, u8 *, 0xCC) == 0) {
            M2C_FIELD(var_s0, u8 *, 0x5C) = 0U;
        }
    }
    M2C_FIELD(var_s0, u8 *, 0x5D) = 0U;
}
