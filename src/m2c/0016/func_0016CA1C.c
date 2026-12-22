#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00161F08(s8 **, s32, void *);                   /* extern */
extern s8 D_006A6160;
extern M2C_UNK D_006CE060;

void func_0016CA1C(s8 **arg0, s32 arg1) {
    func_00161F08(arg0, arg1, &D_006CE060);
    *arg0 = &D_006A6160;
    func_0016C97C((u8 *)arg0 + 0x380);
}
