#include "common.h"

/* matching device: pass the command as a signed word. The packet writer
 * shifts its low 32 bits into the upper half of the second doubleword. */
u64 *func_003AFD98(u64 *, s32, s32, s64, u32, s32);

/* The transfer format controls the number of quadwords in the image. */
u64 *func_00254B44(u64 *p, u32 format, u32 width, u32 height, u32 address, u8 *data)
{
    u64 stride = (width + 63) >> 6;
    u64 count = (width * height) >> 2;

    switch (format) {
    case 2:
        count >>= 1;
        break;
    case 19:
        count >>= 2;
        stride += stride & 1;
        break;
    case 20:
        count >>= 3;
        stride += stride & 1;
        break;
    }

    p = func_003AFD98(p, 5, 0x10, 0, 0x13000000, 0x50000005);
    p[0] = (1ULL << 60) | 0x8004;
    p[1] = 0xe;
    /* matching device: sign-extend before shifting into the upper word. */
    p[2] = ((u64)(s32)address << 32) | (stride << 48) | ((u64)(s32)format << 56);
    p[3] = 0x50;
    p[4] = ((u64)(s32)height << 32) | width;
    p[5] = 0x52;
    p[6] = 0;
    p[7] = 0x51;
    p[8] = 0;
    p[9] = 0x53;
    p += 10;

    if (count) {
        /* matching device: use s2 for the advancing image pointer. */
        register u8 *cursor asm("s2") = data;
        /* matching device: copy the pointer once at loop entry. */
        __asm__("" : "+r"(cursor));
        do {
            u64 size = count > 0x4000 ? 0x4000 : count;
            p = func_003AFD98(p, 1, 0x10, 0, 0x13000000, 0x50000001);
            p[0] = (1ULL << 59) | 0x8000 | size;
            p[1] = 0;
            p += 2;
            p = func_003AFD98(p, (u16)size, 0x30, (s32)cursor, 0, 0x50000000 | (s32)size);
            cursor += size * 16;
            count -= size;
        } while (count);
    }
    return p;
}
