#include "common.h"
#include "m2c_macros.h"
void *memcpy(void *, const void *, u32);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, u32);
extern const char D_00691FC0[];

/* matching device: -fno-builtin retains all three library calls. */
void func_0028E3EC(void *self, const char *text) {
    s32 width;
    s32 remaining;
    s32 index;
    s32 offset;
    u32 byte;
    s32 lead;
    void *out;
    void *src;
    void *slot;
    void *dst;

    slot = self + 0x530;
    remaining = 0x2F;
    strncpy(self + 0x3B0, text, 0x180);
    do {
        out = slot;
        slot += 8;
        strcpy(out, D_00691FC0);
        remaining -= 1;
    } while (remaining >= 0);
    M2C_FIELD(self, s32 *, 0x360) = 0;
    offset = 0;
    index = 0;
    dst = self;
nextChar:
    src = (void *)(offset + (s32)self);
    lead = M2C_FIELD(src, u8 *, 0x3B0);
    if (lead != 0) {
        byte = lead & 0xFF;

        width = 1;
        if (byte >= 0xC0U) {
            width = 2;
            if (byte >= 0xE0U) {
                width = 3;
                if (byte >= 0xF0U) {
                    width = 4;
                    if (byte >= 0xF8U) {
                        width = 5;
                        if (byte >= 0xFCU) {
                            width = (byte >= 0xFEU) ? 0 : 6;
                        }
                    }
                }
            }
        }
        memcpy(dst + 0x530, src + 0x3B0, width);
        index += 1;
        M2C_FIELD((dst + width), _Bool *, 0x530) = 0;
        offset += width;
        dst += 8;
        /* matching device: constrain the lifetime of self. */
        __asm__("" : "+r"(self));
        M2C_FIELD(self, s32 *, 0x360) = (s32) (M2C_FIELD(self, s32 *, 0x360) + 1);
        if (index < 0x30) {
            goto nextChar;
        }
    }
}
