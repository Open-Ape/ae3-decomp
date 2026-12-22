/* Entry fields are inferred from the key, label and fallback stores, as in the other entry tables. */
#include "common.h"

struct Entry {
    const char *key;
    const char *label;
    const char *fallback;
    bool enabled;
};

extern "C" {
extern Entry D_00631698[27];
extern Entry D_00631848[1];
extern Entry D_00631858[1];
extern const char D_006C2F68[], D_006C2F78[], D_006C2F98[], D_006C2FA0[];
extern const char D_006C2FA8[], D_006C2FC0[], D_006C2FD8[], D_006C2FF0[];
extern const char D_006C2FF8[], D_006C3010[], D_006C3018[], D_006C3030[];
extern const char D_006C3038[], D_006C3050[], D_006C3058[], D_006C3070[];
extern const char D_006C3088[], D_006C3090[], D_006C30A8[], D_006C30B8[];
extern const char D_006C30D0[], D_006C30D8[], D_006C30F0[], D_006C30F8[];
extern const char D_006C3110[], D_006C3128[], D_006C3130[], D_006C3148[];
extern const char D_006C3150[], D_006C3168[], D_006C3180[], D_006C3188[];
extern const char D_006C31A0[], D_006C31A8[], D_006C31C0[], D_006C31D8[];
extern const char D_006C31E0[], D_006C31F8[], D_006C3200[], D_006C3218[];
extern const char D_006C3230[], D_006C3238[], D_006C3250[], D_006C3260[];
extern const char D_006C3270[], D_006C3278[], D_006C3288[], D_006C3290[];
extern const char D_006C32A0[], D_006C32A8[], D_006C32B8[], D_006C32D0[];
/* matching device: weak addresses retain the fallback null checks. */
extern const char D_006C2F70[] __attribute__((weak));
extern const char D_006C2F90[] __attribute__((weak));
extern const char D_006C2FC8[] __attribute__((weak));
extern const char D_006C2FD0[] __attribute__((weak));
extern const char D_006C30B0[] __attribute__((weak));
}

/* matching device: expand each row in place to preserve the order of stores. */
#define SET_ENTRY(row, name, text, other, active) do { \
    (row).key = (name);                               \
    (row).label = (text);                             \
    (row).fallback = (other);                         \
    (row).enabled = (active);                         \
} while (0)

extern "C" void func_00114A64(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Entry *entries0 = D_00631698;
        Entry *entries1 = D_00631848;
        Entry *entries2 = D_00631858;

        SET_ENTRY(entries0[0], D_006C2F68, D_006C2F78, 0, true);
        SET_ENTRY(entries0[1], D_006C2F98, D_006C2FA8, 0, true);
        SET_ENTRY(entries0[2], D_006C2FC0, D_006C2FD8, 0, false);
        SET_ENTRY(entries0[3], D_006C2FF0, D_006C2FF8, 0, false);
        SET_ENTRY(entries0[4], D_006C3010, D_006C3018, 0, false);
        SET_ENTRY(entries0[5], D_006C3030, D_006C3038, 0, false);
        SET_ENTRY(entries0[6], D_006C3050, D_006C3058, 0, true);
        SET_ENTRY(entries0[7], D_006C2F70, D_006C3070, 0, true);
        SET_ENTRY(entries0[8], D_006C3088, D_006C3090, 0, true);
        SET_ENTRY(entries0[9], D_006C30A8, D_006C30B8, 0, true);
        SET_ENTRY(entries0[10], D_006C30D0, D_006C30D8, 0, true);
        SET_ENTRY(entries0[11], D_006C30F0, D_006C30F8, 0, true);
        SET_ENTRY(entries0[12], D_006C2FA0, D_006C3110, 0, false);
        SET_ENTRY(entries0[13], D_006C3128, D_006C3130, 0, false);
        SET_ENTRY(entries0[14], D_006C3148, D_006C3150, D_006C2F90, !D_006C2F90);
        SET_ENTRY(entries0[15], D_006C2F90, D_006C3168, 0, true);
        SET_ENTRY(entries0[16], D_006C3180, D_006C3188, 0, false);
        SET_ENTRY(entries0[17], D_006C31A0, D_006C31A8, D_006C2FC8, !D_006C2FC8);
        SET_ENTRY(entries0[18], D_006C2FC8, D_006C31C0, 0, true);
        SET_ENTRY(entries0[19], D_006C31D8, D_006C31E0, D_006C2F70, !D_006C2F70);
        SET_ENTRY(entries0[20], D_006C31F8, D_006C3200, D_006C2FD0, !D_006C2FD0);
        SET_ENTRY(entries0[21], D_006C2FD0, D_006C3218, D_006C2F70, !D_006C2F70);
        SET_ENTRY(entries0[22], D_006C3230, D_006C3238, D_006C2F70, !D_006C2F70);
        SET_ENTRY(entries0[23], D_006C3250, D_006C3260, 0, false);
        SET_ENTRY(entries0[24], D_006C3270, D_006C3278, 0, false);
        SET_ENTRY(entries0[25], D_006C3288, D_006C3290, D_006C30B0, !D_006C30B0);
        SET_ENTRY(entries0[26], D_006C30B0, D_006C32A8, 0, true);

        SET_ENTRY(entries1[0], D_006C32A0, D_006C32B8, 0, false);

        SET_ENTRY(entries2[0], D_006C2FA0, D_006C32D0, 0, true);
    }
}

#undef SET_ENTRY
