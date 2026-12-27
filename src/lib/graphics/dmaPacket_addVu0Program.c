#include "common.h"

extern u8 D_0062C970[];
extern u8 D_0062D33F[];

u64 *dmaPacket_addVu0Program(u64 *tag) {
    u32 addr = (u32)D_0062C970;
    u32 qwc = (u32)(D_0062D33F - D_0062C970) >> 4;

    tag[1] = 0;
    tag[0] = (((u64)addr << 32) | (u64)qwc) | 0x30000000;
    return tag + 2;
}
