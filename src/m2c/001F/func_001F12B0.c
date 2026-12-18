#include "common.h"

/* Decode into 16-bit units. Both limits are byte counts. The 7-bit masks
   and truncation of four-byte sequences follow this game's decoder. */
void func_001F12B0(const u8 *src, s32 size, s16 *dst, s32 capacity)
{
    s16 *out;
    s32 read;
    /* matching device: track the output byte count in t1 and the extra bytes in t2. */
    register s32 written asm("t1");
    register s32 extra asm("t2");
    s32 packed;
    const u8 *last;
    u8 lead;
    s32 code;
    const u8 *p;
    s32 room;

    p = src;
    out = dst;
    read = 0;
    written = 0;
    /* matching device: initialize the two counters independently. */
    asm("" : "+r"(read));
    if (size > 0 && capacity > 0) {
    next:
        lead = p[0];
        extra = 0;
        /* matching device: clear the extra byte count separately from the code. */
        asm("" : "+r"(extra));
        code = 0;
        s32 tag = lead & 0xE0;
        if ((lead & 0xF0) == 0xF0) {
            extra = 3;
            packed = (p[3] & 0x7F) | (((p[2] & 0x7F) << 6) | ((p[1] & 0x7F) << 12));
            goto truncate;
        }
        if (tag == 0xE0) {
            extra = 2;
            packed = (p[2] & 0x7F) | (((lead & 0x1F) << 12) | ((p[1] & 0x7F) << 6));
        truncate:
            code = packed & 0xFFFF;
        } else if ((lead & 0xC0) == 0xC0) {
            extra = 1;
            code = (p[1] & 0x7F) | ((lead & 0x3F) << 6);
            /* matching device: end the tag lifetime on the two-byte path. */
            asm volatile("" ::: "t3");
        }
        last = p + extra;
        if (extra == 0)
            code = *last;
        /* matching device: form the last byte index in t7 before storing the unit. */
        register s32 base asm("t7") = read + extra;
        asm("" : "+r"(base));
        {
            /* matching device: keep the low half in t5 through the store. */
            register s16 value asm("t5") = (s16)code;
            asm("" : "+r"(value));
            *out = value;
        }
        written += 2;
        read = base + 1;
        room = written < capacity;
        p = last + 1;
        out++;
        if (read < size && room)
            goto next;
    }
    *out = 0;
}
