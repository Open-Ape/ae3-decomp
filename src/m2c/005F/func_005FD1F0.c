#include "common.h"
#include "m2c_macros.h"

void func_003787E8(void **, s32, s32, s128);

void func_005FD1F0(void *arg0, s32 key, s32 id, s128 pos) {
    func_003787E8(M2C_FIELD(arg0, void ***, 0x48), key, id, pos);
}
