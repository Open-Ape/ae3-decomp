/* Entry fields are inferred from the key, label and fallback stores, as in the other entry tables. */
#include "common.h"

struct Entry {
    const char *key;
    const char *label;
    const char *fallback;
    bool enabled;
};

extern "C" {
extern Entry D_006310C8[21];
extern const char D_006C11E0[], D_006C11F8[], D_006C1208[], D_006C1210[];
extern const char D_006C1240[], D_006C1248[], D_006C1258[], D_006C1270[];
extern const char D_006C1278[], D_006C1288[], D_006C1290[], D_006C12A0[];
extern const char D_006C12A8[], D_006C12B8[], D_006C12C0[], D_006C12D0[];
extern const char D_006C12D8[], D_006C12E8[], D_006C12F0[], D_006C1308[];
extern const char D_006C1318[], D_006C1330[], D_006C1338[], D_006C1350[];
extern const char D_006C1360[], D_006C1378[], D_006C1380[], D_006C1388[];
extern const char D_006C13A0[], D_006C13A8[], D_006C13C0[], D_006C13C8[];
extern const char D_006C13E0[], D_006C13E8[], D_006C1400[];
/* matching device: weak addresses retain the fallback null checks. */
extern const char D_006C11C8[] __attribute__((weak));
extern const char D_006C11D0[] __attribute__((weak));
extern const char D_006C1220[] __attribute__((weak));
extern const char D_006C1230[] __attribute__((weak));
}

/* matching device: expand each row in place to preserve the order of stores. */
#define SET_ENTRY(row, name, text, other, active) do { \
    (row).key = (name);                               \
    (row).label = (text);                             \
    (row).fallback = (other);                         \
    (row).enabled = (active);                         \
} while (0)

extern "C" void func_00113CFC(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Entry *entries0 = D_006310C8;

        SET_ENTRY(entries0[0], D_006C11C8, D_006C11E0, 0, true);
        SET_ENTRY(entries0[1], D_006C1208, D_006C1210, 0, false);
        SET_ENTRY(entries0[2], D_006C1240, D_006C1248, 0, false);
        SET_ENTRY(entries0[3], D_006C1270, D_006C1278, 0, false);
        SET_ENTRY(entries0[4], D_006C1288, D_006C1290, 0, false);
        SET_ENTRY(entries0[5], D_006C12A0, D_006C12A8, 0, false);
        SET_ENTRY(entries0[6], D_006C12B8, D_006C11F8, D_006C11D0, !D_006C11D0);
        SET_ENTRY(entries0[7], D_006C11D0, D_006C12C0, 0, true);
        SET_ENTRY(entries0[8], D_006C12D0, D_006C12D8, 0, false);
        SET_ENTRY(entries0[9], D_006C12E8, D_006C11F8, D_006C1220, !D_006C1220);
        SET_ENTRY(entries0[10], D_006C1220, D_006C12F0, 0, true);
        SET_ENTRY(entries0[11], D_006C1308, D_006C1318, 0, false);
        SET_ENTRY(entries0[12], D_006C1330, D_006C11F8, D_006C1230, !D_006C1230);
        SET_ENTRY(entries0[13], D_006C1230, D_006C1338, 0, true);
        SET_ENTRY(entries0[14], D_006C1350, D_006C1360, 0, false);
        SET_ENTRY(entries0[15], D_006C1378, D_006C1258, 0, false);
        SET_ENTRY(entries0[16], D_006C1380, D_006C1388, D_006C11C8, !D_006C11C8);
        SET_ENTRY(entries0[17], D_006C13A0, D_006C13A8, 0, false);
        SET_ENTRY(entries0[18], D_006C13C0, D_006C13C8, 0, false);
        SET_ENTRY(entries0[19], D_006C13E0, D_006C13E8, 0, false);
        SET_ENTRY(entries0[20], D_006C1400, D_006C1258, 0, false);
    }
}

#undef SET_ENTRY
