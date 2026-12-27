#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectHandle_stop();
M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_HoverProcess_vtable;

/* Destroys the attack in flight and frees its memory when it is over or interrupted. */
void monkey_HoverProcess_delete(M2C_UNK **arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_HoverProcess_vtable;
    EffectHandle_stop((u8 *)arg0 + 0x1A0, 1);
    EffectHandle_stop((u8 *)arg0 + 0x1A4, 1);
    EffectHandle_stop((u8 *)arg0 + 0x1A8, 1);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
