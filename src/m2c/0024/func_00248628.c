#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003B7798();                 /* extern */
extern struct { u8 active, pending; u8 pad[10]; s128 *value; u8 reserved[12]; s32 handle; } D_0073F210;

void func_00248628(void) {
    if (!D_0073F210.pending) func_003B7798(D_0073F210.handle, D_0073F210.value);
    D_0073F210.active = 0;
    D_0073F210.pending = 0;
}
