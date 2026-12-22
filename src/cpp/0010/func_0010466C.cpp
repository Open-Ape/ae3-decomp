/* Entry fields are inferred from the key, label and fallback stores, as in the other entry tables. */
#include "common.h"
#include "m2c_ee_packed.h"

struct Entry {
    const char *key;
    const char *label;
    const char *fallback;
    bool enabled;
};

extern "C" {
extern Entry D_0062F900[24];
extern Entry D_0062FA80[9];
extern Entry D_0062FB10[9];
extern Entry D_0062FBE0[24];
extern Entry D_0062FD60[23];
extern const char D_006B8278[], D_006B8280[], D_006B8288[], D_006B8290[];
extern const char D_006B8308[], D_006B8320[], D_006B8338[], D_006B8350[];
extern const char D_006B8368[], D_006B8380[], D_006B8390[], D_006B83A8[];
extern const char D_006B83C8[], D_006B83F8[], D_006B8408[], D_006B8420[];
extern const char D_006B8428[], D_006B8438[], D_006B8448[], D_006B8450[];
extern const char D_006B8458[], D_006B8460[], D_006B8478[], D_006B8490[];
extern const char D_006B84A8[], D_006B84C0[], D_006B84D8[], D_006B84F0[];
extern const char D_006B8508[], D_006B8520[], D_006B8528[], D_006B8530[];
extern const char D_006B8538[], D_006B8540[], D_006B8548[], D_006B8550[];
extern const char D_006B8568[], D_006B8580[], D_006B8590[], D_006B8598[];
extern const char D_006B85A8[], D_006B85C0[], D_006B85D8[], D_006B85F0[];
extern const char D_006B8608[], D_006B8610[], D_006B8618[], D_006B8630[];
extern const char D_006B8648[], D_006B8660[], D_006B8678[], D_006B8690[];
extern const char D_006B86A8[], D_006B86C0[], D_006B86D8[], D_006B86F0[];
extern const char D_006B8708[], D_006B8720[], D_006B8738[], D_006B8750[];
extern const char D_006B8768[], D_006B8780[], D_006B8798[], D_006B87B0[];
extern const char D_006B87C8[], D_006B87E0[], D_006B87F8[], D_006B8810[];
extern const char D_006B8828[], D_006B8840[], D_006B8858[], D_006B8870[];
extern const char D_006B8888[], D_006B88A0[], D_006B88B8[], D_006B88D0[];
extern const char D_006B88E8[], D_006B8900[], D_006B8918[], D_006B8930[];
extern const char D_006B8948[], D_006B8960[], D_006B8978[], D_006B8990[];
extern const char D_006B89A0[], D_006B89B0[], D_006B89C8[], D_006B89E0[];
extern const char D_006B89F8[], D_006B8A10[], D_006B8A28[], D_006B8A40[];
extern const char D_006B8A58[], D_006B8A70[], D_006B8A88[], D_006B8AA0[];
extern const char D_006B8AB8[], D_006B8AD0[], D_006B8AE8[], D_006B8B00[];
extern const char D_006B8B18[], D_006B8B28[], D_006B8B40[], D_006B8B58[];
/* matching device: weak addresses retain the fallback null checks. */
extern const char D_006B82F0[] __attribute__((weak));
extern const char D_006B82F8[] __attribute__((weak));
extern const char D_006B83C0[] __attribute__((weak));
extern const char D_006B83E0[] __attribute__((weak));
extern const char D_006B83E8[] __attribute__((weak));
extern const char D_006B8400[] __attribute__((weak));
extern const char D_006B8418[] __attribute__((weak));
extern const char D_006B8430[] __attribute__((weak));
extern s128 D_006301E0[4];
}

/* matching device: expand each row in place to preserve the order of stores. */
#define SET_ENTRY(row, name, text, other, active) do { \
    (row).key = (name);                               \
    (row).label = (text);                             \
    (row).fallback = (other);                         \
    (row).enabled = (active);                         \
} while (0)

extern "C" void func_0010466C(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Entry *entries0 = D_0062F900;
        Entry *entries1 = D_0062FA80;
        Entry *entries2 = D_0062FB10;
        Entry *entries3 = D_0062FBE0;
        Entry *entries4 = D_0062FD60;

        SET_ENTRY(entries0[0], D_006B82F0, D_006B8308, 0, true);
        SET_ENTRY(entries0[1], D_006B8278, D_006B8320, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[2], D_006B8280, D_006B8338, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[3], D_006B8288, D_006B8368, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[4], D_006B8290, D_006B8390, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[5], D_006B8408, D_006B83A8, 0, false);
        SET_ENTRY(entries0[6], D_006B8380, D_006B83C8, D_006B82F8, !D_006B82F8);
        SET_ENTRY(entries0[7], D_006B82F8, D_006B8350, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[8], D_006B8438, D_006B8460, D_006B83E8, !D_006B83E8);
        SET_ENTRY(entries0[9], D_006B83E8, D_006B8350, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[10], D_006B8520, D_006B8478, D_006B83E0, !D_006B83E0);
        SET_ENTRY(entries0[11], D_006B83E0, D_006B8490, 0, false);
        SET_ENTRY(entries0[12], D_006B8528, D_006B84A8, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[13], D_006B8538, D_006B84C0, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[14], D_006B8540, D_006B84D8, D_006B83C0, !D_006B83C0);
        SET_ENTRY(entries0[15], D_006B83C0, D_006B84F0, 0, true);
        SET_ENTRY(entries0[16], D_006B8548, D_006B8508, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[17], D_006B8530, D_006B8550, D_006B8418, !D_006B8418);
        SET_ENTRY(entries0[18], D_006B8418, D_006B8568, 0, true);
        SET_ENTRY(entries0[19], D_006B8420, D_006B8580, D_006B8400, !D_006B8400);
        SET_ENTRY(entries0[20], D_006B8400, D_006B8598, 0, true);
        SET_ENTRY(entries0[21], D_006B8608, D_006B85A8, 0, true);
        SET_ENTRY(entries0[22], D_006B8590, D_006B85C0, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries0[23], D_006B8610, D_006B85D8, 0, false);

        SET_ENTRY(entries1[0], D_006B83F8, D_006B85F0, 0, true);
        SET_ENTRY(entries1[1], D_006B8428, D_006B8618, 0, true);
        SET_ENTRY(entries1[2], D_006B8448, D_006B8630, 0, true);
        SET_ENTRY(entries1[3], D_006B8450, D_006B8648, 0, true);
        SET_ENTRY(entries1[4], D_006B8538, D_006B8678, D_006B8430, !D_006B8430);
        SET_ENTRY(entries1[5], D_006B8430, D_006B8690, 0, true);
        SET_ENTRY(entries1[6], D_006B8420, D_006B86A8, D_006B8400, !D_006B8400);
        SET_ENTRY(entries1[7], D_006B8400, D_006B86C0, 0, true);
        SET_ENTRY(entries1[8], D_006B8458, D_006B86D8, 0, true);

        SET_ENTRY(entries2[0], D_006B83F8, D_006B86F0, 0, true);
        SET_ENTRY(entries2[1], D_006B8428, D_006B8708, 0, true);
        SET_ENTRY(entries2[2], D_006B8448, D_006B8720, 0, true);
        SET_ENTRY(entries2[3], D_006B8450, D_006B8750, 0, true);
        SET_ENTRY(entries2[4], D_006B8538, D_006B8780, D_006B8430, !D_006B8430);
        SET_ENTRY(entries2[5], D_006B8430, D_006B8798, 0, true);
        SET_ENTRY(entries2[6], D_006B8420, D_006B87B0, D_006B8400, !D_006B8400);
        SET_ENTRY(entries2[7], D_006B8400, D_006B87C8, 0, true);
        SET_ENTRY(entries2[8], D_006B8458, D_006B87E0, 0, true);

        SET_ENTRY(entries3[0], D_006B82F0, D_006B87F8, 0, true);
        SET_ENTRY(entries3[1], D_006B8278, D_006B8810, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[2], D_006B8280, D_006B8828, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[3], D_006B8288, D_006B8840, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[4], D_006B8290, D_006B8858, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[5], D_006B8408, D_006B8870, 0, false);
        SET_ENTRY(entries3[6], D_006B8380, D_006B8888, D_006B82F8, !D_006B82F8);
        SET_ENTRY(entries3[7], D_006B82F8, D_006B8660, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[8], D_006B8438, D_006B88A0, D_006B83E8, !D_006B83E8);
        SET_ENTRY(entries3[9], D_006B83E8, D_006B8660, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[10], D_006B8538, D_006B88B8, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[11], D_006B8520, D_006B88D0, D_006B83E0, !D_006B83E0);
        SET_ENTRY(entries3[12], D_006B83E0, D_006B88E8, 0, false);
        SET_ENTRY(entries3[13], D_006B8528, D_006B8900, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[14], D_006B8540, D_006B8918, D_006B83C0, !D_006B83C0);
        SET_ENTRY(entries3[15], D_006B83C0, D_006B8930, 0, true);
        SET_ENTRY(entries3[16], D_006B8548, D_006B8948, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[17], D_006B8530, D_006B8960, D_006B8418, !D_006B8418);
        SET_ENTRY(entries3[18], D_006B8418, D_006B8978, 0, true);
        SET_ENTRY(entries3[19], D_006B8420, D_006B8990, D_006B8400, !D_006B8400);
        SET_ENTRY(entries3[20], D_006B8400, D_006B89A0, 0, false);
        SET_ENTRY(entries3[21], D_006B8608, D_006B89B0, 0, true);
        SET_ENTRY(entries3[22], D_006B8590, D_006B89C8, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries3[23], D_006B8610, D_006B89E0, 0, false);

        SET_ENTRY(entries4[0], D_006B82F0, D_006B8738, 0, true);
        SET_ENTRY(entries4[1], D_006B8278, D_006B8738, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[2], D_006B8280, D_006B8738, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[3], D_006B8288, D_006B8738, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[4], D_006B8290, D_006B8738, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[5], D_006B8408, D_006B89F8, 0, false);
        SET_ENTRY(entries4[6], D_006B8380, D_006B8A10, 0, false);
        SET_ENTRY(entries4[7], D_006B82F8, D_006B8768, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[8], D_006B8438, D_006B8A28, 0, false);
        SET_ENTRY(entries4[9], D_006B83E8, D_006B8768, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[10], D_006B8538, D_006B8A40, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[11], D_006B8520, D_006B8A58, D_006B83E0, !D_006B83E0);
        SET_ENTRY(entries4[12], D_006B83E0, D_006B8A70, 0, false);
        SET_ENTRY(entries4[13], D_006B8528, D_006B8A88, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[14], D_006B8540, D_006B8AA0, D_006B83C0, !D_006B83C0);
        SET_ENTRY(entries4[15], D_006B83C0, D_006B8AB8, 0, true);
        SET_ENTRY(entries4[16], D_006B8548, D_006B8AD0, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[17], D_006B8530, D_006B8AE8, D_006B8418, !D_006B8418);
        SET_ENTRY(entries4[18], D_006B8418, D_006B8B00, 0, true);
        SET_ENTRY(entries4[19], D_006B8420, D_006B8B18, 0, false);
        SET_ENTRY(entries4[20], D_006B8608, D_006B8B28, 0, true);
        SET_ENTRY(entries4[21], D_006B8590, D_006B8B40, D_006B82F0, !D_006B82F0);
        SET_ENTRY(entries4[22], D_006B8610, D_006B8B58, 0, false);

        /* The four horizontal unit directions, read by the grid movement code. */
        s128 *directions = D_006301E0;
        directions[0] = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
        directions[1] = m2c_ee_vec4_bits(0.0f, 0.0f, -1.0f, 0.0f);
        directions[2] = m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 0.0f);
        directions[3] = m2c_ee_vec4_bits(-1.0f, 0.0f, 0.0f, 0.0f);
    }
}

#undef SET_ENTRY
