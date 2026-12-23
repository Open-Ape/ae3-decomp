#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
} Item;

typedef struct {
    u8 pad[0x14];
    Item **f14;
} Owner;

void func_00252E64(s32, s32, s32);

void func_002534CC(Owner **arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_00252E64((*arg0)->f14[arg1]->f4, arg2, arg3);
}
