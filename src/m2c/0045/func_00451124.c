#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026AF80(void *, u8);                  /* extern */
s32 func_00450C98();                                /* extern */
void *func_00451C14(void *);                        /* extern */
extern M2C_UNK (*D_0072C690)(u8, s32, u8);

void func_00451124(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x31) = 0U;
    if (func_00450C98(arg0) != 0) {
        func_0026AF80(func_00451C14(arg0), M2C_FIELD(arg0, u8 *, 0x31));
    }
}
