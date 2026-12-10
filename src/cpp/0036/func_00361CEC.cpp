#include "common.h"

extern s32 D_00714218;
extern "C" s32 printf(...);

extern "C" void func_00361CEC(u8 *arg0) {
    printf(&D_00714218, (*(s32*)((u8*)(arg0) + (0x20))), (*(s32*)((u8*)(arg0) + (0x24))), (*(u8*)((u8*)(arg0) + (0x28))), arg0 + 0x30, (*(s32*)((u8*)(arg0) + (0x50))));
}
