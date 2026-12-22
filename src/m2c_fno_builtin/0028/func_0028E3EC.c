#include "common.h"
#include "m2c_macros.h"
void *memcpy(void *, const void *, u32);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, u32);
extern const char D_00691FC0[];

#ifdef VERSION_SCPS_15096
enum {
    TEXT_OFFSET = 0x36C,
    TEXT_SIZE = 0x100,
    SLOTS_OFFSET = 0x46C,
    SLOT_COUNT = 0x20,
    LENGTH_OFFSET = 0x338
};
#else
enum {
    TEXT_OFFSET = 0x3B0,
    TEXT_SIZE = 0x180,
    SLOTS_OFFSET = 0x530,
    SLOT_COUNT = 0x30,
    LENGTH_OFFSET = 0x360
};
#endif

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

    slot = self + SLOTS_OFFSET;
    remaining = SLOT_COUNT - 1;
    strncpy(self + TEXT_OFFSET, text, TEXT_SIZE);
    do {
        out = slot;
        slot += 8;
        strcpy(out, D_00691FC0);
        remaining -= 1;
    } while (remaining >= 0);
    M2C_FIELD(self, s32 *, LENGTH_OFFSET) = 0;
    offset = 0;
    index = 0;
    dst = self;
nextChar:
    src = (void *)(offset + (s32)self);
    lead = M2C_FIELD(src, u8 *, TEXT_OFFSET);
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
        memcpy(dst + SLOTS_OFFSET, src + TEXT_OFFSET, width);
        index += 1;
        M2C_FIELD((dst + width), _Bool *, SLOTS_OFFSET) = 0;
        offset += width;
        dst += 8;
        /* matching device: constrain the lifetime of self. */
        __asm__("" : "+r"(self));
        M2C_FIELD(self, s32 *, LENGTH_OFFSET) = (s32) (M2C_FIELD(self, s32 *, LENGTH_OFFSET) + 1);
        if (index < SLOT_COUNT) {
            goto nextChar;
        }
    }
}
