#include "common.h"

typedef union {
    u32 cmd;
    u8 byte[4];
} VifWord;

typedef struct {
    VifWord *data;
    u32 qwc;
    u32 reserved;
    u32 kind;
} VifSource;

#define VIF_STCYCL 0x01
#define VIF_STMASK 0x20000000
#define VIF_STROW  0x30000000


/* Set the first VIF UNPACK address and relocate subsequent UNPACKs in this stream. */
s32 I3dVertexStream_setUnpackAddress(const VifSource *src, u32 offset, u8 relative)
{
    VifWord *cursor;
    VifWord *end;
    u32 first;
    u32 cycle;
    if (!src->data || src->kind == 0 || src->kind != 1)
        return 0;

    cursor = src->data;
    end = src->data + src->qwc * 4;
    cycle = 1;
    first = 1;
    while (cursor < end) {
        u32 word = cursor->cmd;
        u32 cmd = word >> 24;
        if (__builtin_expect((cmd & 0x60) == 0x60, 0)) {
            if (first) {
                first = 0;
                cursor->cmd = (word & 0xffff4000) | offset;
            } else {
                cursor->cmd = (word & 0xffff7fff) + offset;
            }
            if (relative)
                cursor->cmd |= 0x8000;
            if (__builtin_expect(cycle == 0, 1)) {
                cursor++;
            } else {
                u32 count = cursor->byte[2];
                switch (cursor->byte[3] & 15) {
                case 12: /* V4-32 */
                    cursor = (cursor + count * 4) + 1;
                    break;
                case 4: /* V2-32 */
                    cursor = (cursor + count * 2) + 1;
                    break;
                case 0: /* S-32 */
                case 5: /* V2-16 */
                    cursor = (cursor + count) + 1;
                    break;
                case 8: /* V3-32 */
                    cursor = (cursor + count * 3) + 1;
                    break;
                }
            }
        } else if (cmd == VIF_STCYCL) {
            cycle = word & 255;
            cursor++;
        } else if (__builtin_expect(word == VIF_STMASK, 0)) {
            cursor += 2;
        } else if (word == VIF_STROW) {
            cursor += 5;
        } else if (word == 0) {
            cursor++;
        }
    }
    return 0;
}
