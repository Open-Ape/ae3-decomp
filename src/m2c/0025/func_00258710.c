#include "common.h"

typedef struct { s128 v[3]; } Row00258710;
void func_00258710(void *arg0, s32 arg1, s32 arg2, s128 arg3) {
    ((s128 (*)[3])((u8 *)arg0 + 0x1C0))[arg1][arg2] = arg3;
}
