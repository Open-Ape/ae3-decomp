#include "common.h"

int printf(const char *, ...);
int putchar(int);
extern const char D_0072C488[];

void func_003F8F68(const u8 *data, s32 count)
{
    s32 i;
    for (i = 0; i < count; i++) {
        printf(D_0072C488, *(data + i));
        if ((i & 15) == 15)
            putchar(10);
    }
}
