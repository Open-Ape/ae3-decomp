#include "common.h"

extern char D_00769FA0[];
s32 Deci2Call(s32 op, void *args);

s32 sceDeci2Open(u16 protocol, void *opt, void *handler) {
    u32 args[4];
    args[0] = protocol;
    args[1] = (u32)opt;
    args[2] = (u32)handler;
    args[3] = (u32)D_00769FA0 | 0x20000000;
    return Deci2Call(1, args);
}
