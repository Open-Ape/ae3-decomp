#include "common.h"
#include "m2c_macros.h"

M2C_UNK sound_stop(s32, M2C_UNK);
s32 SHandle_isAlive(s32);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_SpinAttackProcess_vtable;

/* Ends a spin attack and its sound, and gives back its memory. */
void monkey_SpinAttackProcess_delete(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_SpinAttackProcess_vtable;
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0x84)) & 0xFF) {
        sound_stop(M2C_FIELD(arg0, s32 *, 0x84), 1);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
