#include "common.h"
#include "m2c_macros.h"

/* Finds the header of a picture in a TIM2 file by its number; returns 0 if the file has fewer pictures. */
u8 *tim2_getPictureHeader(void *arg0, u32 arg1) {
    u8 *p;
    u32 i;

    p = NULL;
    if (arg1 >= M2C_FIELD(arg0, u16 *, 6)) {
        goto end;
    }
    i = 0;
    p = (M2C_FIELD(arg0, u8 *, 5) == 0) ? (u8 *)arg0 + 0x10 : (u8 *)arg0 + 0x80;
    if (arg1 == 0) {
        goto end;
    }
loop:
    i += 1;
    p += *(s32 *)p;
    if (i < arg1) {
        goto loop;
    }
end:
    return p;
}
