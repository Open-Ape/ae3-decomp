/* Turns a 16-bit Unicode string into an EUC-JP one. */
#ifdef VERSION_SCPS_15096
/* Bytes of the double-byte sets have their top bit set; 0x8E leads a half-width katakana, 0x8F a character of JIS X 0212. */
#include "common.h"

s32 func_001F1274(u16 code); /* the code as an ASCII byte, or 0 */
s32 func_001F1288(u16 code); /* backslash or tilde */
u32 func_JP_001EF858(u32 code);
u32 func_JP_001EF8C4(u32 code);
u16 func_JP_001EF8FC(u16 code);

/* matching device: the character passes through 16-bit parameters twice. */
static inline u16 unit(u16 c) {
    return c;
}

void func_JP_001ED94C(const u16 *src, u8 *dst) {
    s32 n = 0;
    u16 next;

    while ((next = *src) != 0) {
        u16 c = unit(next);
        u16 code = unit(c);
        s32 byte;
        u64 jis;

        if (func_001F1288(code)) {
            byte = func_001F1274(c);
            dst[n++] = byte;
        } else if ((u16)(code - 0xFF61) < 0x3F) {
            dst[n++] = 0x8E;
            dst[n++] = func_JP_001EF858(code);
        } else if (func_JP_001EF8C4(code)) {
            jis = func_JP_001EF8C4(code);
            dst[n++] = (jis >> 8) | 0x80;
            dst[n++] = jis | 0x80;
        } else if (func_JP_001EF8FC(code)) {
            jis = func_JP_001EF8FC(code);
            dst[n++] = 0x8F;
            dst[n++] = (jis >> 8) | 0x80;
            dst[n++] = jis | 0x80;
        } else {
            byte = func_001F1274(*src);
            if (byte)
                dst[n++] = byte;
        }
        src++;
    }
    dst[n] = 0;
}
#endif
