#include "common.h"
#include "m2c_macros.h"

void func_00344644(s32, s32, s32);
void func_00353694(void *);
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005A01EC(void *arg0) {
    s32 b = M2C_FIELD(arg0, s32 *, 4);
    s32 a = M2C_FIELD(arg0, s32 *, 0x6C);
    func_00344644(a, b, 8);
    func_00353694((u8 *)arg0 + 0x80);
    func_00353694((u8 *)arg0 + 0x9C);
}
