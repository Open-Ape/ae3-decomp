#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectHandle_stop(void *, M2C_UNK);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_HoverProcess_vtable;

/* Lets trail and jets of a flying attack fade out and deletes the action that was still running inside. */
void monkey_HoverProcess_destruct(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_HoverProcess_vtable;
    EffectHandle_stop(arg0 + 0x1A0, 1);
    EffectHandle_stop(arg0 + 0x1A4, 1);
    EffectHandle_stop(arg0 + 0x1A8, 1);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
