/* Entry fields are inferred from the key, label and fallback stores. */
#include "common.h"

struct Entry {
    const char *key;
    const char *label;
    const char *fallback;
    bool enabled;
};

struct Name { s128 words[2]; };

extern "C" {
extern Entry D_00630918[53];
extern Entry D_00630C68[1];
extern Entry D_00630C78[1];
extern const char D_006BE3F0[], D_006BE418[], D_006BE420[], D_006BE438[];
extern const char D_006BE450[], D_006BE460[], D_006BE478[], D_006BE490[];
extern const char D_006BE4B8[], D_006BE4D0[], D_006BE4E8[], D_006BE4F8[];
extern const char D_006BE510[], D_006BE518[], D_006BE530[], D_006BE548[];
extern const char D_006BE558[], D_006BE570[], D_006BE578[], D_006BE590[];
extern const char D_006BE598[], D_006BE5B0[], D_006BE5B8[], D_006BE5C8[];
extern const char D_006BE5D8[], D_006BE5E8[], D_006BE5F0[], D_006BE600[];
extern const char D_006BE610[], D_006BE620[], D_006BE630[], D_006BE640[];
extern const char D_006BE650[], D_006BE658[], D_006BE668[], D_006BE670[];
extern const char D_006BE680[], D_006BE688[], D_006BE698[], D_006BE6A0[];
extern const char D_006BE6B8[], D_006BE6C8[], D_006BE6E0[], D_006BE6E8[];
extern const char D_006BE700[], D_006BE708[], D_006BE720[], D_006BE728[];
extern const char D_006BE740[], D_006BE748[], D_006BE760[], D_006BE768[];
extern const char D_006BE780[], D_006BE788[], D_006BE7A0[], D_006BE7A8[];
extern const char D_006BE7C0[], D_006BE7D0[], D_006BE7E8[], D_006BE7F8[];
extern const char D_006BE810[], D_006BE818[], D_006BE830[], D_006BE838[];
extern const char D_006BE850[], D_006BE858[], D_006BE860[], D_006BE878[];
extern const char D_006BE880[], D_006BE898[], D_006BE8A0[], D_006BE8A8[];
extern const char D_006BE8B0[], D_006BE8C8[], D_006BE8E0[], D_006BE8E8[];
extern const char D_006BE900[], D_006BE908[], D_006BE918[], D_006BE920[];
extern const char D_006BE938[], D_006BE940[], D_006BE958[], D_006BE960[];
extern const char D_006BE978[], D_006BE980[], D_006BE998[], D_006BE9A0[];
extern const char D_006BE9B0[], D_006BE9B8[], D_006BE9C8[], D_006BE9D0[];
extern const char D_006BE9E0[], D_006BE9E8[], D_006BE9F8[], D_006BEA08[];
extern const char D_006BEA10[], D_006BEA20[], D_006BEA38[];
/* matching device: weak addresses retain the fallback null checks. */
extern const char D_006BE3C8[] __attribute__((weak));
extern const char D_006BE3D0[] __attribute__((weak));
extern const char D_006BE3E0[] __attribute__((weak));
extern const char D_006BE408[] __attribute__((weak));
extern const char D_006BE480[] __attribute__((weak));
extern const char D_006BE4A8[] __attribute__((weak));
extern const char D_006BE4B0[] __attribute__((weak));
extern const char D_006BE4E0[] __attribute__((weak));

extern Entry D_00631268[27];
extern Entry D_00631418[27];
extern Entry D_006315C8[2];
extern Entry D_006315E8[4];
extern Name D_0072DE00, D_0072DE20, D_0072DE40, D_0072DE60, D_0072DE80, D_0072DEA0;
void Octaword_fromText(Name *, const char *);
extern const char D_006C1AF0[], D_006C1AF8[], D_006C1B00[], D_006C1CF0[];
extern const char D_006C1CF8[], D_006C1D10[], D_006C1D28[], D_006C1D30[];
extern const char D_006C1D48[], D_006C1D60[], D_006C1D78[], D_006C1DB0[];
extern const char D_006C1DC8[], D_006C1DE0[], D_006C1E08[], D_006C1E10[];
extern const char D_006C1E18[], D_006C1E20[], D_006C1E28[], D_006C1E38[];
extern const char D_006C1E40[], D_006C1E48[], D_006C1E60[], D_006C1E68[];
extern const char D_006C1E70[], D_006C1E88[], D_006C1EA0[], D_006C1EB8[];
extern const char D_006C1ED0[], D_006C1EE8[], D_006C1F00[], D_006C1F18[];
extern const char D_006C1F28[], D_006C1F30[], D_006C1F38[], D_006C1F50[];
extern const char D_006C1F68[], D_006C1F80[], D_006C1F98[], D_006C1FB0[];
extern const char D_006C1FC8[], D_006C1FE0[], D_006C1FE8[], D_006C1FF0[];
extern const char D_006C1FF8[], D_006C2000[], D_006C2008[], D_006C2010[];
extern const char D_006C2028[], D_006C2040[], D_006C2058[], D_006C2078[];
extern const char D_006C2090[], D_006C20A8[], D_006C20C0[], D_006C20D8[];
extern const char D_006C20F0[], D_006C2108[], D_006C2120[], D_006C2138[];
extern const char D_006C2150[], D_006C2168[], D_006C2180[], D_006C2198[];
extern const char D_006C21B0[], D_006C21C8[], D_006C21E0[], D_006C21F8[];
extern const char D_006C2210[], D_006C2228[], D_006C2240[], D_006C2258[];
extern const char D_006C2270[], D_006C2278[], D_006C2290[], D_006C22A8[];
extern const char D_006C22C0[], D_006C22C8[], D_006C22E0[], D_006C22F8[];
extern const char D_006C2300[], D_006C2318[], D_006C2320[], D_006C2330[];
extern const char D_006C2338[], D_006C2348[], D_006C2360[];
/* matching device: weak addresses retain the fallback null checks. */
extern const char D_006C1AE8[] __attribute__((weak));
extern const char D_006C1D90[] __attribute__((weak));
extern const char D_006C1DA0[] __attribute__((weak));
extern const char D_006C1DF8[] __attribute__((weak));
extern const char D_006C1E00[] __attribute__((weak));
extern const char D_006C2070[] __attribute__((weak));
}

/* matching device: expand each row in place to preserve the order of stores. */
#define SET_ENTRY(row, name, text, other, active) do { \
    (row).key = (name);                               \
    (row).label = (text);                             \
    (row).fallback = (other);                         \
    (row).enabled = (active);                         \
} while (0)

extern "C" void func_00112D44(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Entry *entries0 = D_00630918;
        Entry *entries1 = D_00630C68;
        Entry *entries2 = D_00630C78;

        SET_ENTRY(entries0[0], D_006BE3C8, D_006BE3F0, 0, true);
        SET_ENTRY(entries0[1], D_006BE418, D_006BE420, 0, false);
        SET_ENTRY(entries0[2], D_006BE450, D_006BE460, 0, false);
        SET_ENTRY(entries0[3], D_006BE478, D_006BE438, D_006BE3D0, !D_006BE3D0);
        SET_ENTRY(entries0[4], D_006BE3D0, D_006BE490, D_006BE3E0, !D_006BE3E0);
        SET_ENTRY(entries0[5], D_006BE3E0, D_006BE4B8, 0, true);
        SET_ENTRY(entries0[6], D_006BE4E8, D_006BE4F8, 0, false);
        SET_ENTRY(entries0[7], D_006BE510, D_006BE438, D_006BE408, !D_006BE408);
        SET_ENTRY(entries0[8], D_006BE408, D_006BE518, D_006BE480, !D_006BE480);
        SET_ENTRY(entries0[9], D_006BE480, D_006BE530, 0, true);
        SET_ENTRY(entries0[10], D_006BE548, D_006BE558, 0, false);
        SET_ENTRY(entries0[11], D_006BE570, D_006BE578, 0, false);
        SET_ENTRY(entries0[12], D_006BE590, D_006BE598, 0, false);
        SET_ENTRY(entries0[13], D_006BE5B0, D_006BE5B8, D_006BE4A8, !D_006BE4A8);
        SET_ENTRY(entries0[14], D_006BE5C8, D_006BE5D8, 0, true);
        SET_ENTRY(entries0[15], D_006BE5E8, D_006BE5F0, D_006BE4A8, !D_006BE4A8);
        SET_ENTRY(entries0[16], D_006BE4A8, D_006BE600, 0, true);
        SET_ENTRY(entries0[17], D_006BE610, D_006BE620, 0, false);
        SET_ENTRY(entries0[18], D_006BE630, D_006BE640, 0, false);
        SET_ENTRY(entries0[19], D_006BE650, D_006BE658, 0, false);
        SET_ENTRY(entries0[20], D_006BE668, D_006BE670, 0, false);
        SET_ENTRY(entries0[21], D_006BE680, D_006BE688, 0, false);
        SET_ENTRY(entries0[22], D_006BE698, D_006BE6A0, 0, true);
        SET_ENTRY(entries0[23], D_006BE6B8, D_006BE6C8, 0, false);
        SET_ENTRY(entries0[24], D_006BE6E0, D_006BE6E8, 0, false);
        SET_ENTRY(entries0[25], D_006BE700, D_006BE708, 0, false);
        SET_ENTRY(entries0[26], D_006BE720, D_006BE728, 0, false);
        SET_ENTRY(entries0[27], D_006BE740, D_006BE748, 0, false);
        SET_ENTRY(entries0[28], D_006BE760, D_006BE768, 0, false);
        SET_ENTRY(entries0[29], D_006BE780, D_006BE788, 0, false);
        SET_ENTRY(entries0[30], D_006BE7A0, D_006BE7A8, 0, false);
        SET_ENTRY(entries0[31], D_006BE7C0, D_006BE7D0, 0, false);
        SET_ENTRY(entries0[32], D_006BE7E8, D_006BE7F8, 0, false);
        SET_ENTRY(entries0[33], D_006BE810, D_006BE818, 0, true);
        SET_ENTRY(entries0[34], D_006BE830, D_006BE838, 0, true);
        SET_ENTRY(entries0[35], D_006BE850, D_006BE860, D_006BE3C8, !D_006BE3C8);
        SET_ENTRY(entries0[36], D_006BE878, D_006BE880, D_006BE3C8, !D_006BE3C8);
        SET_ENTRY(entries0[37], D_006BE898, D_006BE4D0, 0, true);
        SET_ENTRY(entries0[38], D_006BE8A0, D_006BE4D0, 0, true);
        SET_ENTRY(entries0[39], D_006BE8A8, D_006BE8B0, D_006BE4B0, !D_006BE4B0);
        SET_ENTRY(entries0[40], D_006BE4B0, D_006BE8C8, 0, false);
        SET_ENTRY(entries0[41], D_006BE8E0, D_006BE8E8, D_006BE3C8, !D_006BE3C8);
        SET_ENTRY(entries0[42], D_006BE900, D_006BE908, 0, false);
        SET_ENTRY(entries0[43], D_006BE918, D_006BE920, 0, false);
        SET_ENTRY(entries0[44], D_006BE938, D_006BE940, 0, false);
        SET_ENTRY(entries0[45], D_006BE958, D_006BE960, 0, false);
        SET_ENTRY(entries0[46], D_006BE978, D_006BE980, 0, false);
        SET_ENTRY(entries0[47], D_006BE998, D_006BE9A0, 0, false);
        SET_ENTRY(entries0[48], D_006BE9B0, D_006BE9B8, 0, false);
        SET_ENTRY(entries0[49], D_006BE9C8, D_006BE9D0, 0, false);
        SET_ENTRY(entries0[50], D_006BE9E0, D_006BE9E8, D_006BE4E0, !D_006BE4E0);
        SET_ENTRY(entries0[51], D_006BE4E0, D_006BE9F8, 0, true);
        SET_ENTRY(entries0[52], D_006BEA08, D_006BEA10, 0, true);

        SET_ENTRY(entries1[0], D_006BE858, D_006BEA20, 0, false);

        SET_ENTRY(entries2[0], D_006BE858, D_006BEA38, 0, false);
    }
}

extern "C" void func_00114100(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Entry *entries0 = D_00631268;
        Entry *entries1 = D_00631418;
        Entry *entries2 = D_006315C8;
        Entry *entries3 = D_006315E8;

        SET_ENTRY(entries0[0], D_006C1AE8, D_006C1DE0, 0, true);
        SET_ENTRY(entries0[1], D_006C1AF0, D_006C1CF8, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries0[2], D_006C1AF8, D_006C1D10, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries0[3], D_006C1B00, D_006C1D30, 0, false);
        SET_ENTRY(entries0[4], D_006C1D28, D_006C1D48, 0, false);
        SET_ENTRY(entries0[5], D_006C1CF0, D_006C1D60, 0, false);
        SET_ENTRY(entries0[6], D_006C1E38, D_006C1D78, 0, true);
        SET_ENTRY(entries0[7], D_006C1E60, D_006C1DB0, 0, true);
        SET_ENTRY(entries0[8], D_006C1E68, D_006C1E70, 0, false);
        SET_ENTRY(entries0[9], D_006C1E08, D_006C1E88, 0, false);
        SET_ENTRY(entries0[10], D_006C1E20, D_006C1EA0, 0, false);
        SET_ENTRY(entries0[11], D_006C1D90, D_006C1EB8, 0, true);
        SET_ENTRY(entries0[12], D_006C1E28, D_006C1DC8, D_006C1D90, !D_006C1D90);
        SET_ENTRY(entries0[13], D_006C1F18, D_006C1DC8, D_006C1DA0, !D_006C1DA0);
        SET_ENTRY(entries0[14], D_006C1DA0, D_006C1ED0, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries0[15], D_006C1F28, D_006C1EE8, 0, false);
        SET_ENTRY(entries0[16], D_006C1F30, D_006C1F00, 0, false);
        SET_ENTRY(entries0[17], D_006C1E10, D_006C1F38, 0, false);
        SET_ENTRY(entries0[18], D_006C1E18, D_006C1F50, 0, false);
        SET_ENTRY(entries0[19], D_006C1FE0, D_006C1F68, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries0[20], D_006C1FE8, D_006C1F80, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries0[21], D_006C1FF0, D_006C1F98, 0, false);
        SET_ENTRY(entries0[22], D_006C1FF8, D_006C1FB0, 0, false);
        SET_ENTRY(entries0[23], D_006C1E00, D_006C1DE0, D_006C1DF8, !D_006C1DF8);
        SET_ENTRY(entries0[24], D_006C2000, D_006C1FC8, D_006C1DF8, !D_006C1DF8);
        SET_ENTRY(entries0[25], D_006C2008, D_006C2010, D_006C1DF8, !D_006C1DF8);
        SET_ENTRY(entries0[26], D_006C1E40, D_006C2028, D_006C1E00, !D_006C1E00);

        SET_ENTRY(entries1[0], D_006C1AE8, D_006C2108, 0, true);
        SET_ENTRY(entries1[1], D_006C1AF0, D_006C2040, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries1[2], D_006C1AF8, D_006C2058, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries1[3], D_006C1B00, D_006C2078, 0, false);
        SET_ENTRY(entries1[4], D_006C1D28, D_006C20A8, 0, false);
        SET_ENTRY(entries1[5], D_006C1CF0, D_006C20C0, 0, false);
        SET_ENTRY(entries1[6], D_006C1E38, D_006C20F0, 0, true);
        SET_ENTRY(entries1[7], D_006C1E60, D_006C2120, 0, true);
        SET_ENTRY(entries1[8], D_006C1E68, D_006C2138, 0, false);
        SET_ENTRY(entries1[9], D_006C1E08, D_006C2150, 0, false);
        SET_ENTRY(entries1[10], D_006C1E20, D_006C2168, 0, false);
        SET_ENTRY(entries1[11], D_006C1D90, D_006C2180, 0, true);
        SET_ENTRY(entries1[12], D_006C1E28, D_006C1E48, D_006C1D90, !D_006C1D90);
        SET_ENTRY(entries1[13], D_006C1F18, D_006C1E48, D_006C1DA0, !D_006C1DA0);
        SET_ENTRY(entries1[14], D_006C1DA0, D_006C2198, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries1[15], D_006C1F28, D_006C21B0, 0, false);
        SET_ENTRY(entries1[16], D_006C1F30, D_006C21C8, 0, false);
        SET_ENTRY(entries1[17], D_006C1E10, D_006C21E0, 0, false);
        SET_ENTRY(entries1[18], D_006C1E18, D_006C21F8, 0, false);
        SET_ENTRY(entries1[19], D_006C1FE0, D_006C2210, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries1[20], D_006C1FE8, D_006C2228, D_006C1AE8, !D_006C1AE8);
        SET_ENTRY(entries1[21], D_006C1FF0, D_006C2240, 0, false);
        SET_ENTRY(entries1[22], D_006C1FF8, D_006C2258, 0, false);
        SET_ENTRY(entries1[23], D_006C1E00, D_006C2108, D_006C1DF8, !D_006C1DF8);
        SET_ENTRY(entries1[24], D_006C2000, D_006C2278, D_006C1DF8, !D_006C1DF8);
        SET_ENTRY(entries1[25], D_006C2008, D_006C2290, D_006C1DF8, !D_006C1DF8);
        SET_ENTRY(entries1[26], D_006C1E40, D_006C22A8, D_006C1E00, !D_006C1E00);

        SET_ENTRY(entries2[0], D_006C2270, D_006C2090, 0, false);
        SET_ENTRY(entries2[1], D_006C22C0, D_006C22C8, 0, false);

        SET_ENTRY(entries3[0], D_006C2070, D_006C22E0, 0, true);
        SET_ENTRY(entries3[1], D_006C22F8, D_006C2300, D_006C2070, !D_006C2070);
        SET_ENTRY(entries3[2], D_006C2318, D_006C2320, 0, true);
        SET_ENTRY(entries3[3], D_006C2330, D_006C2338, D_006C2070, !D_006C2070);

        Octaword_fromText(&D_0072DE00, D_006C20D8);
        Octaword_fromText(&D_0072DE20, D_006C2348);
        Octaword_fromText(&D_0072DE40, D_006C2360);
        Octaword_fromText(&D_0072DE60, D_006C2108);
        Octaword_fromText(&D_0072DE80, D_006C1DE0);
        Octaword_fromText(&D_0072DEA0, D_006C2090);
    }
}

#undef SET_ENTRY
