/* Unicode to the three character sets of an EUC-JP string, one function each; 0 for a character the set does not have. */
#ifdef VERSION_SCPS_15096
#include "common.h"

extern const u16 *D_JP_0065AE70[];
extern const u16 *D_JP_00666270[];

/* JIS X 0201: ASCII with the yen sign and the overline in place of backslash and tilde, and the half-width katakana. */
u32 textCode_unicodeToJisX0201(u32 code) {
    if (code - 0x20 < 0x5F) {
        if (code == 0x5C || code == 0x7E)
            return 0;
        return code;
    }
    if (code == 0xA5)
        return 0x5C;
    if (code == 0x203E)
        return 0x7E;
    if (code - 0xFF61 < 0x3F)
        return code - 0xFEC0;
    return 0;
}

/* JIS X 0208, one table of 256 entries for each high byte. */
u32 textCode_unicodeToJisX0208(u32 code) {
    const u16 *page = D_JP_0065AE70[(code & 0xFF00) >> 8];
    u32 low = code & 0xFF;

    if (page)
        return page[low];
    return 0;
}

/* JIS X 0212, the same way. */
u16 textCode_unicodeToJisX0212(u16 code) {
    const u16 *page = D_JP_00666270[code >> 8];
    u32 low = code & 0xFF;

    if (page)
        return page[low];
    return 0;
}
#endif
