#include "common.h"
#include "m2c_macros.h"
void func_0023AC48();

void func_0023B08C(void *arg0, void *arg1) {
    s32 index;
    void *owner;

    /* matching device: preserve base-first addition across the shared call. */
    if (arg1) {
        owner = M2C_FIELD(arg0, void **, 0);
        index = M2C_FIELD(arg0, s32 *, 4);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (index + 1);
        func_0023AC48((void *)((index * 0x18) + arg0) + 8, arg1, owner, M2C_FIELD(owner, void **, 0x12C));
    } else {
        owner = M2C_FIELD(arg0, void **, 0);
        index = M2C_FIELD(arg0, s32 *, 4);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (index + 1);
        func_0023AC48((void *)((index * 0x18) + arg0) + 8, arg1, owner, M2C_FIELD(owner, void **, 0x12C));
    }
}
