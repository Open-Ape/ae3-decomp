#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

/* The low three color channels all contain the bits for 0.5f. */
static inline s128 Gray(f32 alpha)
{
    s128 lo = m2c_ee_ppacw_bits(0x3F000000, 0x3F000000);
    s128 hi = m2c_ee_ppacw_bits(alpha, 0x3F000000);
    return m2c_ee_ppacw(hi, lo);
}

int sprintf(char *, const char *, ...);
void func_0026AEEC(void *, s128, f32);
void func_0026AF80();
u8 func_0026AFD8();
void *func_00280190(void *, const void *);
void ***func_00281870(void);
s32 func_00281994(void ****);
M2C_UNK func_003199F8();
M2C_UNK func_00319B50();
void *func_00319C38();
void Octaword_fromText(void *, const void *);
extern char D_006F8558[];
extern char D_006F8568[];
extern char D_006F8570[];
extern char D_006F8588[];
extern char D_006F8598[];

void func_0053F828(void *self)
{
    /* Two 32-byte names are passed together to func_0026AFD8. */
    u8 names[0x40] __attribute__((aligned(16)));
    char *text;
    char *otherText;
    char *nextText;
    f32 alpha;
    s32 root;
    void *selected;
    s32 next;
    void *fading;
    s32 nextRoot;
    void *current;
    s32 otherRoot;
    void *other;
    s32 fadeRoot;
    s32 timer;
    void *item;
    s32 i;
    void *updated;
    void *entry;
    void *flagBase;

    i = 0;
    do {
        entry = self + (i * 0x18);
        flagBase = (void *)(i + (s32)self);
        if (M2C_FIELD(entry, u8 *, 0x14) != 0) {
            if (M2C_FIELD(flagBase, u8 *, 0x30) == 0) {
                if (i == M2C_FIELD(self, s32 *, 0x7C)) {
                    text = self + 0x54;
                    root = func_00281994((void ****)func_00281870());
                    Octaword_fromText(names, D_006F8558);
                    selected = func_00280190((void *)root, names);
                    sprintf(text, D_006F8568, func_00319C38(entry));
                    Octaword_fromText(names + 0x20, D_006F8570);
                    Octaword_fromText(names, text);
                    func_0026AFD8(selected, names + 0x20, names);
                    /* matching device: share the white channel bits with the opacity. */
                    union { s32 i; f32 f; } one;
                    one.i = 0x3f800000;
                    s128 pair = m2c_ee_ppacw_bits(one.i, one.i);
                    __asm__("" : "+r"(one.i) : "r"(pair));
                    func_0026AEEC(selected, m2c_ee_ppacw(pair, pair), one.f);
                    item = selected;
                } else {
                    otherText = self + 0x54;
                    otherRoot = func_00281994((void ****)func_00281870());
                    Octaword_fromText(names + 0x20, D_006F8588);
                    other = func_00280190((void *)otherRoot, names + 0x20);
                    sprintf(otherText, D_006F8568, func_00319C38(entry));
                    Octaword_fromText(names + 0x20, D_006F8598);
                    Octaword_fromText(names, otherText);
                    func_0026AFD8(other, names + 0x20, names);
                    func_0026AEEC(other, Gray(1.0f), 1.0f);
                    item = other;
                }
                func_0026AF80(item, 1);
                M2C_FIELD(flagBase, u8 *, 0x30) = 1U;
            }
        }
        updated = self + (i * 0x18);
        i += 1;
        func_00319B50(updated);
    } while (i < 2);
    if (M2C_FIELD(self, u8 *, 0x14) & M2C_FIELD(self, u8 *, 0x2C)) {
        if (M2C_FIELD(self, u8 *, 0x30) & M2C_FIELD(self, u8 *, 0x31)) {
            switch (M2C_FIELD(self, s32 *, 0x80)) {
            case 0:
                timer = M2C_FIELD(self, s32 *, 0x78);
                if ((f32) timer >= 150.0f) {
                    fadeRoot = func_00281994((void ****)func_00281870());
                    Octaword_fromText(names + 0x20, D_006F8558);
                    fading = func_00280190((void *)fadeRoot, names + 0x20);
                    alpha = M2C_FIELD(self, f32 *, 0x84) - 0.08f;
                    M2C_FIELD(self, f32 *, 0x84) = alpha;
                    if (alpha <= 0.0f) {
                        M2C_FIELD(self, f32 *, 0x84) = 0.0f;
                    }
                    func_0026AEEC(fading, m2c_ee_vec4_bits(0.5f, 0.5f, 0.5f, M2C_FIELD(self, f32 *, 0x84)), 1.0f);
                    func_0026AF80(fading, 1);
                    if (M2C_FIELD(self, f32 *, 0x84) <= 0.0f) {
                        M2C_FIELD(self, s32 *, 0x80) = 1;
                    }
                } else {
                    M2C_FIELD(self, s32 *, 0x78) = (s32) (timer + 1);
                }
                break;
            case 1:
                nextText = self + 0x54;
                M2C_FIELD(self, s32 *, 0x7C) = (s32) (M2C_FIELD(self, s32 *, 0x7C) ^ 1);
                nextRoot = func_00281994((void ****)func_00281870());
                Octaword_fromText(names + 0x20, D_006F8558);
                current = func_00280190((void *)nextRoot, names + 0x20);
                sprintf(nextText, D_006F8568, func_00319C38(self + (M2C_FIELD(self, s32 *, 0x7C) * 0x18)));
                Octaword_fromText(names + 0x20, D_006F8570);
                Octaword_fromText(names, nextText);
                func_0026AFD8(current, names + 0x20, names);
                func_0026AEEC(current, Gray(1.0f), 1.0f);
                func_0026AF80(current, 1);
                M2C_FIELD(self, s32 *, 0x80) = 2;
                break;
            case 2:
                next = M2C_FIELD(self, s32 *, 0x7C) ^ 1;
                M2C_FIELD(self, s32 *, 0x7C) = next;
                s32 offset = M2C_FIELD(self, s32 *, 0x74) * 4;
                func_003199F8(self + (next * 0x18), M2C_FIELD((self + offset), s32 *, 0x34));
                M2C_FIELD((void *)(next + (s32)self), _Bool *, 0x30) = 0;
                M2C_FIELD(self, s32 *, 0x74)++;
                if (M2C_FIELD(self, s32 *, 0x74) >= 8) {
                    M2C_FIELD(self, s32 *, 0x74) -= 8;
                }
                M2C_FIELD(self, s32 *, 0x78) = 0;
                M2C_FIELD(self, f32 *, 0x84) = 1.0f;
                M2C_FIELD(self, s32 *, 0x7C) = (s32) (M2C_FIELD(self, s32 *, 0x7C) ^ 1);
                M2C_FIELD(self, s32 *, 0x80) = 0;
                break;
            }
        }
    }
}
