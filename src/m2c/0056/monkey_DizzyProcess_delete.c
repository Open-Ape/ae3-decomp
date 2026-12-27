#include "common.h"
#include "m2c_macros.h"

M2C_UNK sound_stop(s32, M2C_UNK);
s32 SHandle_isAlive(s32);
M2C_UNK operator_delete(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_DizzyProcess_vtable;

void monkey_DizzyProcess_delete(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_DizzyProcess_vtable;
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0x38)) & 0xFF) {
        sound_stop(M2C_FIELD(arg0, s32 *, 0x38), 1);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
