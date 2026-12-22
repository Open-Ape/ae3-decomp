#include "common.h"

/* Inferred from the aligned name copies and the 0x40-byte stage stride. */
struct Name {
    s128 lo, hi;
    Name() {}
    /* matching device: issue the high copy before the low copy. */
    Name(const Name &n) { hi = n.hi; lo = n.lo; }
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
void func_0038DAC8(s32, s32, s32);
}

/* matching device: pass the key by value to retain its aligned stack copy. */
static inline Name lookup(void *table, Name key)
{
    return func_003714A0(table, key);
}

extern "C" {
extern Name D_006F84E0;
extern char D_006F7B08[];
}

/* The two groups of three item IDs share a single fade value. */
struct Indicator {
    s32 group, pad4;
    s32 first, second;
    s32 rowA[3], rowB[3];
    f32 fade;
};

extern "C" void func_0053E978(Indicator *p)
{
    func_0038D9CC(p->group, 8);
    func_0038DAC8(p->group, p->first, 8);
    func_0038DAC8(p->group, p->second, 8);
    Name name;
    name = lookup(func_002716BC(), D_006F84E0);
    const char *text = (const char *)&name;
    if ((strcmp(text, D_006F7B00) == 0) & (D_0073FF28 == 27) &
        (func_0025C8D0(&D_0073FF50[27], 0) == 0))
        goto both;
    if ((D_0073FF28 == 24) & (strcmp(text, D_006F7B08) == 0))
        goto both;
#ifndef VERSION_SCPS_15096
    if ((D_0073FF28 == 23) & (D_0073FF2C == 23))
        goto both;
    if ((D_0073FF28 == 25) & (D_0073FF2C == 25))
        goto both;
#endif

    if (func_0025C9E0(&D_0073FF50[D_0073FF28], 0) ==
        func_0025C8D0(&D_0073FF50[D_0073FF28], 0)) {
        if (strcmp(text, D_006F7B00))
            goto second;
    } else if ((strcmp(text, D_006F7B00) == 0) | (D_0073FF28 != D_0073FF2C)) {
second:
        func_0038DAC8(p->group, p->rowB[0], 8);
        func_0038DAC8(p->group, p->rowB[1], 8);
        func_0038DAC8(p->group, p->rowB[2], 8);
    } else {
both:
        func_0038DAC8(p->group, p->rowA[0], 8);
        func_0038DAC8(p->group, p->rowA[1], 8);
        func_0038DAC8(p->group, p->rowA[2], 8);
        goto second;
    }

    if (strcmp(text, D_006F7B00) == 0) {
        if (func_0025C9E0(&D_0073FF50[D_0073FF28], 0) ==
            func_0025C8D0(&D_0073FF50[D_0073FF28], 0)) {
            if (p->fade >= 1.0f)
                p->fade = 1.0f;
            else
                p->fade += 0.16f;
        } else {
            if (p->fade <= 0.0f)
                p->fade = 0.0f;
            else
                p->fade -= 0.16f;
        }
    } else {
        p->fade = 0.0f;
    }
}
