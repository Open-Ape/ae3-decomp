/* Entry fields are inferred from the key, label and fallback stores, as in the other entry tables. */
#include "common.h"

struct Entry {
    const char *key;
    const char *label;
    const char *fallback;
    bool enabled;
};

extern "C" {
extern Entry D_006302D8[12];
extern Entry D_00630398[5];
extern Entry D_006303E8[2];
extern Entry D_00630408[2];
extern Entry D_00630428[2];
extern Entry D_00630448[2];
extern const char D_006BA910[], D_006BA928[], D_006BA938[], D_006BA940[];
extern const char D_006BA958[], D_006BA960[], D_006BA978[], D_006BA988[];
extern const char D_006BA9A8[], D_006BA9B0[], D_006BA9C8[], D_006BA9E8[];
extern const char D_006BAA00[], D_006BAA18[], D_006BAA28[], D_006BAA40[];
extern const char D_006BAA58[], D_006BAA60[], D_006BAA78[], D_006BAA80[];
extern const char D_006BAA98[], D_006BAAB0[], D_006BAAC8[], D_006BAAE0[];
extern const char D_006BAAE8[], D_006BAB00[], D_006BAB18[], D_006BAB30[];
extern const char D_006BAB48[], D_006BAB60[], D_006BAB68[], D_006BAB80[];
extern const char D_006BAB90[], D_006BABA8[], D_006BABB8[];
/* matching device: weak addresses retain the fallback null checks. */
extern const char D_006BA8F8[] __attribute__((weak));
extern const char D_006BA900[] __attribute__((weak));
extern const char D_006BA908[] __attribute__((weak));
extern const char D_006BA930[] __attribute__((weak));
extern const char D_006BA980[] __attribute__((weak));
extern const char D_006BA9A0[] __attribute__((weak));
extern const char D_006BA9E0[] __attribute__((weak));
}

/* matching device: expand each row in place to preserve the order of stores. */
#define SET_ENTRY(row, name, text, other, active) do { \
    (row).key = (name);                               \
    (row).label = (text);                             \
    (row).fallback = (other);                         \
    (row).enabled = (active);                         \
} while (0)

extern "C" void func_001110A0(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Entry *entries0 = D_006302D8;
        Entry *entries1 = D_00630398;
        Entry *entries2 = D_006303E8;
        Entry *entries3 = D_00630408;
        Entry *entries4 = D_00630428;
        Entry *entries5 = D_00630448;

        SET_ENTRY(entries0[0], D_006BA8F8, D_006BA910, 0, false);
        SET_ENTRY(entries0[1], D_006BA928, D_006BA940, D_006BA900, !D_006BA900);
        SET_ENTRY(entries0[2], D_006BA958, D_006BA960, D_006BA900, !D_006BA900);
        SET_ENTRY(entries0[3], D_006BA978, D_006BA988, D_006BA900, !D_006BA900);
        SET_ENTRY(entries0[4], D_006BA900, D_006BA9B0, 0, false);
        SET_ENTRY(entries0[5], D_006BA938, D_006BA9C8, D_006BA908, !D_006BA908);
        SET_ENTRY(entries0[6], D_006BA908, D_006BA9E8, 0, false);
        SET_ENTRY(entries0[7], D_006BA930, D_006BAA00, 0, false);
        SET_ENTRY(entries0[8], D_006BAA18, D_006BAA28, D_006BA930, !D_006BA930);
        SET_ENTRY(entries0[9], D_006BA9A8, D_006BAA40, D_006BA908, !D_006BA908);
        SET_ENTRY(entries0[10], D_006BAA58, D_006BAA60, 0, false);
        SET_ENTRY(entries0[11], D_006BAA78, D_006BAA80, D_006BA8F8, !D_006BA8F8);

        SET_ENTRY(entries1[0], D_006BA980, D_006BAA98, 0, false);
        SET_ENTRY(entries1[1], D_006BA938, D_006BAAB0, D_006BA9A0, !D_006BA9A0);
        SET_ENTRY(entries1[2], D_006BA9A0, D_006BAAC8, 0, false);
        SET_ENTRY(entries1[3], D_006BAAE0, D_006BAAE8, D_006BA9A0, !D_006BA9A0);
        SET_ENTRY(entries1[4], D_006BA930, D_006BAB00, D_006BA980, !D_006BA980);

        SET_ENTRY(entries2[0], D_006BA930, D_006BAB18, 0, false);
        SET_ENTRY(entries2[1], D_006BA938, D_006BAB30, 0, false);

        SET_ENTRY(entries3[0], D_006BA9A8, D_006BAB48, 0, false);
        SET_ENTRY(entries3[1], D_006BAB60, D_006BAB68, 0, false);

        SET_ENTRY(entries4[0], D_006BA9A8, D_006BAB80, D_006BA9E0, !D_006BA9E0);
        SET_ENTRY(entries4[1], D_006BA9E0, D_006BAB90, 0, true);

        SET_ENTRY(entries5[0], D_006BA9A8, D_006BABA8, D_006BA9E0, !D_006BA9E0);
        SET_ENTRY(entries5[1], D_006BA9E0, D_006BABB8, 0, true);
    }
}

#undef SET_ENTRY
