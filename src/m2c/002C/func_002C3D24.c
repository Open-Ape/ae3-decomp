#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
M2C_UNK func_002C3BC8(s32);
M2C_UNK func_002C3C18(s32);

void func_002C3D24(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 1;
    func_002C3BC8(M2C_FIELD(arg0, s32 *, 0x2C));
    func_002C3C18(M2C_FIELD(arg0, s32 *, 0x24));
}
