#include "common.h"
#include "m2c_macros.h"

M2C_UNK sound_stop(s32, M2C_UNK);
s32 SHandle_isAlive(s32);
M2C_UNK operator_delete(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_FallProcess_vtable;

void monkey_FallProcess_delete(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_FallProcess_vtable;
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0x1C)) & 0xFF) {
        sound_stop(M2C_FIELD(arg0, s32 *, 0x1C), 1);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x14);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
