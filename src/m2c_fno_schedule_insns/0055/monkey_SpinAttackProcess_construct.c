/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"
extern s64 D_006A2F28;
extern M2C_UNK monkey_SpinAttackProcess_vtable;

/* Prepares a spin attack with a row of the attack settings; the hit is filled in when the spin begins. */
void monkey_SpinAttackProcess_construct(void *arg0, void *arg1, void *arg2) {
    s64 temp_t5;

    M2C_FIELD(arg0, void **, 4) = arg1;
    M2C_FIELD(arg0, void **, 8) = arg2;
    s64 current = D_006A2F28;
    temp_t5 = current;
    /* matching device: constrain the lifetime of current. */
    __asm__("" : "+r"(current));
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    D_006A2F28 = current + 1;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    /* matching device: separate adjacent operations. */
    __asm__ volatile("" : : : "memory");
    M2C_FIELD(arg0, s64 *, 0x50) = temp_t5;
    M2C_FIELD(arg0, s128 *, 0x10) = 0;
    M2C_FIELD(arg0, f32 *, 0x88) = -1.0f;
    M2C_FIELD(arg0, s128 *, 0x20) = 0;
    M2C_FIELD(arg0, s128 *, 0x40) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_SpinAttackProcess_vtable;
}
