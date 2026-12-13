#include "common.h"
#include "m2c_macros.h"

void func_003785C8(void *);
M2C_UNK func_006128E4(void *);                      /* extern */

void func_00611E20(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x330) = (s32) (M2C_FIELD(arg0, s32 *, 0x330) + 1);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg0, s128 *, 0x270);
    func_003785C8(M2C_FIELD(arg0, void **, 0x2E0));
    func_006128E4(arg0);
}
