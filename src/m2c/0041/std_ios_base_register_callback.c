#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);

/* Registers a function that is called when a stream gets another locale, is copied or destroyed. */
void std_ios_base_register_callback(void *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = _Znwj(0x10);
    M2C_FIELD(temp_v0, s32 *, 4) = arg1;
    M2C_FIELD(temp_v0, void **, 0) = (void *) M2C_FIELD(arg0, void **, 0xC);
    M2C_FIELD(temp_v0, s32 *, 8) = arg2;
    M2C_FIELD(arg0, void **, 0xC) = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
}
