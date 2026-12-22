#include "common.h"

void func_0038B104(u8 *arg0) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (arg0[i * 0x20] != 0) {
            func_0038B048(arg0, i);
        }
    }
}
