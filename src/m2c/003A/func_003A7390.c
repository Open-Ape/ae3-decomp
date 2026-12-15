#include "common.h"

s32 memcmp(const void *a, const void *b, u32 n);
extern u8 D_00720138[];

s32 func_003A7390(u8 *hdr) {
    if (memcmp(hdr, D_00720138, 8) == 0) {
        /* matching device: register pin, the game keeps the type in t6 */
        register u8 type __asm__("$14") = hdr[0x17] & 0x7F;
        if (type == 'R')
            return 0;
    }
    return 3;
}
