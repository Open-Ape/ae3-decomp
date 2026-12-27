#include "common.h"
#include "m2c_macros.h"

s32 EffectHandle_isAlive();
M2C_UNK EffectHandle_stop();
M2C_UNK sound_stop();
s32 SHandle_isAlive();
M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_FlameProcess_vtable;

void monkey_FlameProcess_delete(M2C_UNK **arg0) {
    void **temp_t7;
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_FlameProcess_vtable;
    temp_s0 = (u8 *)arg0 + 0x98;
    if (EffectHandle_isAlive(temp_s0) != 0) {
        EffectHandle_stop(temp_s0, 1);
    }
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0x9C)) & 0xFF) {
        sound_stop(M2C_FIELD(arg0, s32 *, 0x9C), 1);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
