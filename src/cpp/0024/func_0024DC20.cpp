#include "common.h"

extern u8 D_0072BFB4;

extern "C" u8 *func_0024DC20(u8 **arg0) {
    u8 *temp_13;
    u8 *temp_14;
    u8 *temp_15;

    temp_14 = *arg0;
    temp_13 = (u8*) ((*(s32*)((u8*)(temp_14) + (0))) + ((*(s32*)((u8*)(temp_14) + (0xC))) * 0x10));
    temp_15 = (*(u8 **)((u8*)(temp_13) + (4)));
    *(temp_15 + (*(s32*)((u8*)(temp_15) + (-0xC)))) = D_0072BFB4;
    return (*(u8 **)((u8*)(temp_13) + (4)));
}
