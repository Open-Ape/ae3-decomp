/* Entry fields are inferred from the key, label and fallback stores, as in the other entry tables. */
#include "common.h"

struct Entry {
    const char *key;
    const char *label;
    const char *fallback;
    bool enabled;
};

struct Matrix {
    float rows[4][4];
};

extern "C" {
extern Entry D_006304B8[6];
extern Entry D_00630518[4];
extern Entry D_00630558[1];
extern const char D_006BB680[], D_006BB690[], D_006BB698[], D_006BB6A0[];
extern const char D_006BB6B8[], D_006BB6D0[], D_006BB6E0[], D_006BB6F8[];
extern const char D_006BB710[], D_006BB720[], D_006BB738[], D_006BB750[];
extern const char D_006BB768[], D_006BB780[], D_006BB788[];
/* matching device: weak addresses retain the fallback null checks. */
extern const char D_006BB688[] __attribute__((weak));
extern void func_00441F40(Matrix *);
extern Matrix D_0072DD10, D_0072DD50;
}

/* matching device: expand each row in place to preserve the order of stores. */
#define SET_ENTRY(row, name, text, other, active) do { \
    (row).key = (name);                               \
    (row).label = (text);                             \
    (row).fallback = (other);                         \
    (row).enabled = (active);                         \
} while (0)

extern "C" void func_0011150C(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Entry *entries0 = D_006304B8;
        Entry *entries1 = D_00630518;
        Entry *entries2 = D_00630558;

        SET_ENTRY(entries0[0], D_006BB680, D_006BB6B8, 0, true);
        SET_ENTRY(entries0[1], D_006BB690, D_006BB6A0, 0, false);
        SET_ENTRY(entries0[2], D_006BB6D0, D_006BB6E0, 0, false);
        SET_ENTRY(entries0[3], D_006BB710, D_006BB720, D_006BB688, !D_006BB688);
        SET_ENTRY(entries0[4], D_006BB688, D_006BB738, 0, true);
        SET_ENTRY(entries0[5], D_006BB698, D_006BB6B8, 0, true);

        SET_ENTRY(entries1[0], D_006BB680, D_006BB750, 0, true);
        SET_ENTRY(entries1[1], D_006BB688, D_006BB768, 0, false);
        SET_ENTRY(entries1[2], D_006BB780, D_006BB6F8, 0, true);
        SET_ENTRY(entries1[3], D_006BB698, D_006BB6F8, 0, true);

        SET_ENTRY(entries2[0], D_006BB698, D_006BB788, 0, false);

        func_00441F40(&D_0072DD10);
        func_00441F40(&D_0072DD50);
        /* matching device: keep the last call a normal call, not a tail jump. */
        asm("");
    }
}

#undef SET_ENTRY
