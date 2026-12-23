#include "common.h"

/* Fills a 4-word table with one of two constant sets; the alternate set is used when the current setting's mode (s16 at +2) is 3.
   The entries are plain integer constants in the retail code (lui/ori), not relocated symbols. */
typedef struct Setting {
    s16 unk0;
    s16 mode;
} Setting;

Setting *sceGsGetGParam(void);

void func_0051E98C(u32 *table) {
    if (sceGsGetGParam()->mode != 3) {
        table[0] = 0x257DE4;
        table[1] = 0x24C64C;
        table[2] = 0x2896DC;
        table[3] = 0x2BA41C;
    } else {
        table[0] = 0x2CF448;
        table[1] = 0x2C3CB0;
        table[2] = 0x300D40;
        table[3] = 0x331A80;
    }
}
