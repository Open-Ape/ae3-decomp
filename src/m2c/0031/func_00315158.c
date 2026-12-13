#include "common.h"
#include "m2c_macros.h"

void func_0020B2FC(void *, void *);
void func_0020B3B8(void *);
M2C_UNK _ZdlPv(void *);                             /* extern */
void *_Znwj(M2C_UNK);                               /* extern */

void func_00315158(void **arg0, void *arg1, s128 arg2) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_0020B3B8(temp_s0 + 0x30);
        _ZdlPv(temp_s0);
    }
    temp_v0 = _Znwj(0x40);
    M2C_FIELD(temp_v0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x20) = arg2;
    func_0020B2FC(temp_v0 + 0x30, NULL);
    *arg0 = temp_v0;
}
