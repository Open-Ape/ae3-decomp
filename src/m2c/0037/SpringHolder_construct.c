#include "common.h"
#include "m2c_macros.h"

void **operator_new();
M2C_UNK vector_construct_SpringParam();

/* Stores the owner and makes an empty list of spring settings; called when the shared stage object is made. */
void SpringHolder_construct(void *arg0, s32 arg1) {
    u8 sp[0x10];
    void **temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, void ***, 4) = NULL;
    temp_v0 = operator_new(0xC);
    vector_construct_SpringParam(temp_v0, sp);
    M2C_FIELD(arg0, void ***, 4) = temp_v0;
}
