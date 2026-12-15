#include "common.h"

u64 *func_003AFE58(u64 *, s32, u64);

u64 *func_00287D74(u64 *p, s32 mode)
{
    switch (mode) {
    case 0:
        p = func_003AFE58(p, 0x47, 0x51001);
        p = func_003AFE58(p, 0x42, 0x8000000021ULL);
        break;
    case -1:
        p = func_003AFE58(p, 0x47, 0x5160D);
        p = func_003AFE58(p, 0x42, 0x8000000044ULL);
        break;
    case 1:
        p = func_003AFE58(p, 0x47, 0x51001);
        p = func_003AFE58(p, 0x42, 0x21);
        break;
    case 2:
        p = func_003AFE58(p, 0x47, 0x51001);
        p = func_003AFE58(p, 0x42, 0x5A);
        break;
    case 3:
        p = func_003AFE58(p, 0x47, 0x5D001);
        p = func_003AFE58(p, 0x42, 0x48);
        break;
    case 4:
        p = func_003AFE58(p, 0x47, 0x5D001);
        p = func_003AFE58(p, 0x42, 0x46);
        break;
    case 5:
        p = func_003AFE58(p, 0x47, 0x51001);
        p = func_003AFE58(p, 0x42, 0x46);
        break;
    case 6:
        p = func_003AFE58(p, 0x47, 0x4D001);
        p = func_003AFE58(p, 0x42, 0x46);
        break;
    }
    return p;
}
