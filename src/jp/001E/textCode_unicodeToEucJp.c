/* Turns a 16-bit Unicode string into an EUC-JP one. */
#ifdef VERSION_SCPS_15096
/* Bytes of the double-byte sets have their top bit set; 0x8E leads a half-width katakana, 0x8F a character of JIS X 0212. */
#include "common.h"

s32 textCode_toAscii(u16 code); /* the code as an ASCII byte, or 0 */
s32 textCode_isBackslashOrTilde(u16 code); /* backslash or tilde */
u32 textCode_unicodeToJisX0201(u32 code);
u32 textCode_unicodeToJisX0208(u32 code);
u16 textCode_unicodeToJisX0212(u16 code);

/* matching device: the character passes through 16-bit parameters twice. */
static inline u16 unit(u16 c) {
    return c;
}

void textCode_unicodeToEucJp(const u16 *src, u8 *dst) {
    s32 n = 0;
    u16 next;

    while ((next = *src) != 0) {
        u16 c = unit(next);
        u16 code = unit(c);
        s32 byte;
        u64 jis;

        if (textCode_isBackslashOrTilde(code)) {
            byte = textCode_toAscii(c);
            dst[n++] = byte;
        } else if ((u16)(code - 0xFF61) < 0x3F) {
            dst[n++] = 0x8E;
            dst[n++] = textCode_unicodeToJisX0201(code);
        } else if (textCode_unicodeToJisX0208(code)) {
            jis = textCode_unicodeToJisX0208(code);
            dst[n++] = (jis >> 8) | 0x80;
            dst[n++] = jis | 0x80;
        } else if (textCode_unicodeToJisX0212(code)) {
            jis = textCode_unicodeToJisX0212(code);
            dst[n++] = 0x8F;
            dst[n++] = (jis >> 8) | 0x80;
            dst[n++] = jis | 0x80;
        } else {
            byte = textCode_toAscii(*src);
            if (byte)
                dst[n++] = byte;
        }
        src++;
    }
    dst[n] = 0;
}
#endif
