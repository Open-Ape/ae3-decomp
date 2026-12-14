#include "common.h"

/* Copies the string src into dst->buf (256 bytes, last byte used as an overflow sentinel). On success stores the
 * end pointer (at the terminator) and returns 1; returns 0 if the string did not fit. */
typedef struct {
    s32 f0;
    char *end;
    u8 pad8[0x40];
    char buf[0x100];
} NameBuf;

u8 func_001DA194(void *unused, NameBuf *dst, const u8 *src)
{
    char *p;
    u8 c;

    dst->buf[0xFF] = 0;
    p = dst->buf;
    while ((c = *src) != 0) {
        *p = c;
        src++;
        if (dst->buf[0xFF] != 0) {
            return 0;
        }
        p++;
    }
    *p = 0;
    dst->end = p;
    return 1;
}
