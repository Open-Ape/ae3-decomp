#include "common.h"

extern s32 D_00746EF0[48];

s32 func_00400B58(s32);
s32 func_00400890(s32);
s32 func_003FDCA0(s32, s32);

s32 func_003F6A68(s32 arg0, s32 count) {
    s32 n;
    s32 i;
    s32 id;

    arg0 = arg0 != 0;
    n = 0;
    for (i = 0; i < count; i++) {
        id = func_00400890(func_00400B58(arg0));
        if (id != -1) {
            n++;
            func_003FDCA0(3, id);
            D_00746EF0[id] = 1;
        }
    }
    return n;
}
