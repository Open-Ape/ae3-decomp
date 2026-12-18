#include "common.h"
#include "m2c_macros.h"

void *_Znaj(u32);

void func_00518E94(void *arg0, void *arg1, s128 arg2, s128 arg3, s128 arg4,
                   s32 arg5, s32 arg6, s32 arg7)
{
    u32 count;
    /* matching device: pin index to its original register. */
    register u32 index asm("t6");
    void *entries;

    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    void **slot = arg0 + 0x5C;

    count = (arg6 != 0) ? (arg5 + 1) : arg5;
    s128 tail = M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x20) = arg2;
    /* matching device: store the first vector before the second half of the name. */
    asm("" ::: "memory");
    M2C_FIELD(arg0, s128 *, 0x10) = tail;
    M2C_FIELD(arg0, s128 *, 0x30) = arg3;
    M2C_FIELD(arg0, s128 *, 0x40) = arg4;
    M2C_FIELD(arg0, s32 *, 0x50) = arg7;
    /* matching device: separate the last vector and count stores. */
    while (0) {}
    M2C_FIELD(arg0, s32 *, 0x54) = arg5;
    M2C_FIELD(arg0, s32 *, 0x58) = arg6;
    if (count != 0) {
        entries = _Znaj(count << 5);
        /* matching device: keep the array pointer live across the zero test. */
        __asm__ volatile("" : : "r"(entries));
        /* matching device: compute the initial index in t7 before copying it to t6. */
        register u32 seed asm("t7") = count - 1;
        if (count != 0) {
            /* matching device: retain the copy on entry to the empty construction loop. */
            asm("" : "+r"(seed));
            index = seed;
            do { --index; } while (index != (u32)-1);
        }
    } else {
        entries = 0;
    }
    *slot = entries;
}
