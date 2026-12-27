#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2ExSt_runCommands();
M2C_UNK Sg2ExSt_requestData();

/* Keeps a stream running; its owner has to call it on every frame. */
void Sg2ExSt_update(void *arg0) {
    s32 temp_s1;

    temp_s1 = M2C_FIELD(arg0, s32 *, 0x22C);
    Sg2ExSt_runCommands(arg0);
    Sg2ExSt_requestData(arg0);
    if (M2C_FIELD(arg0, s32 *, 0x22C) != temp_s1) {
        Sg2ExSt_runCommands(arg0);
    }
}
