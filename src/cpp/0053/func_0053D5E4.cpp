#include "common.h"

/* Inferred from the aligned name copies and the 0x40-byte stage stride. */
struct Name {
    s128 lo, hi;
    Name() {}
    /* matching device: keep the nontrivial copy and the hidden result pointer. */
    Name(const Name &n) : lo(n.lo), hi(n.hi) {}
};
struct Stage { Name name; char label[0x20]; };

extern "C" {
extern Stage D_0073FF50[];
extern s32 D_0073FF28, D_0073FF2C;
extern char D_006F7B00[];
s32 func_0025C9E0(void *, u8);
s32 func_0025C8D0(void *, u8);
void *func_002716BC();
Name func_003714A0(void *, const Name &);
s32 strcmp(const char *, const char *) throw();
void func_0038D9CC(s32, s32);
void func_0038EFC8(s32, f32);
void func_0038F5D4(s32, s32, f32);
}

/* matching device: pass the key by value to retain its aligned stack copy. */
static inline Name lookup(void *table, Name key)
{
    return func_003714A0(table, key);
}

extern "C" {
extern Name D_006F82E0, D_006F8300;
void func_0038DA5C(s32, s32);
void func_0038EC34(s32, s32, f32, f32);
}

/* Inferred from the wrap test and the three per-item offsets. */
struct Panel {
    s32 group;
    f32 width, frame;
    f32 offset[3];
};

extern "C" void func_0053D5E4(Panel *p)
{
    if ((D_0073FF28 == 24) & (D_0073FF2C == 24))
        return;
#ifndef VERSION_SCPS_15096
    if ((D_0073FF28 == 23) & (D_0073FF2C == 23))
        return;
    if ((D_0073FF28 == 25) & (D_0073FF2C == 25))
        return;
#endif
    if (D_0073FF28 == 26) {
        Name check;
        check = lookup(func_002716BC(), D_006F82E0);
        if (strcmp((const char *)&check, D_006F7B00) != 0)
            return;
    }

    Name name;
    name = lookup(func_002716BC(), D_006F8300);
    func_0038D9CC(p->group, 8);
    func_0038EFC8(p->group, p->frame);
    f32 index;
    if (func_0025C9E0(&D_0073FF50[D_0073FF28], 0) ==
        func_0025C8D0(&D_0073FF50[D_0073FF28], 0)) {
        s32 cmp = strcmp((const char *)&name, D_006F7B00);
        /* matching device: keep the zero load after the comparison call. */
        asm("" ::: "$f20");
        index = cmp != 0 ? 0.0f : 1.0f;
    } else if (!func_0025C8D0(&D_0073FF50[D_0073FF28], 0) ||
               strcmp((const char *)&name, D_0073FF50[D_0073FF28].label) == 0) {
        func_0038DA5C(p->group, 12);
        goto advance;
    } else {
        index = 0.0f;
    }
    func_0038F5D4(p->group, 0, index);
    func_0038F5D4(p->group, 1, index);
    func_0038F5D4(p->group, 2, index);

advance:
    if (p->width <= p->frame)
        p->frame -= p->width;
    else
        p->frame += 1.0f;
    for (s32 i = 0; i < 3; ++i) {
        f32 *offset = p->offset;
        func_0038EC34(p->group, i, offset[i], -(offset[i] * 0.23f));
        offset[i] *= i * 0.04f + 0.82f;
    }
}
