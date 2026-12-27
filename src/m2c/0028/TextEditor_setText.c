#include "name_entry_panel.h"
#include "m2c_macros.h"
void *memcpy(void *, const void *, u32);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, u32);
extern const char D_00691FC0[]; /* a space */

/* The offset of a member. The loop below counts with byte offsets from the start of the panel. */
#define OFFSET(member) ((s32)&((Panel *)0)->member)

/* Takes over a text: once in one piece, and once with every character (UTF-8, one to six bytes) in its own slot. */
void TextEditor_setText(void *self, const char *text) {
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

    slot = self + OFFSET(text);
    remaining = NAME_SLOTS - 1;
    strncpy(self + OFFSET(joined), text, sizeof(((Panel *)0)->joined));
    do {
        out = slot;
        slot += 8;
        strcpy(out, D_00691FC0);
        remaining -= 1;
    } while (remaining >= 0);
    M2C_FIELD(self, s32 *, OFFSET(cursor)) = 0;
    offset = 0;
    index = 0;
    dst = self;
nextChar:
    src = (void *)(offset + (s32)self);
    lead = M2C_FIELD(src, u8 *, OFFSET(joined));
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
        memcpy(dst + OFFSET(text), src + OFFSET(joined), width);
        index += 1;
        M2C_FIELD((dst + width), _Bool *, OFFSET(text)) = 0;
        offset += width;
        dst += 8;
        /* matching device: constrain the lifetime of self. */
        __asm__("" : "+r"(self));
        M2C_FIELD(self, s32 *, OFFSET(cursor)) = (s32) (M2C_FIELD(self, s32 *, OFFSET(cursor)) + 1);
        if (index < NAME_SLOTS) {
            goto nextChar;
        }
    }
}
