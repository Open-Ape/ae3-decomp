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
void func_0038DAC8(s32, s32, s32);
void func_0038EFC8(s32, f32);
void func_0038F5D4(s32, s32, f32);
}

/* matching device: pass the key by value to retain its aligned stack copy. */
static inline Name lookup(void *table, Name key)
{
    return func_003714A0(table, key);
}

extern "C" Name D_006F8460;

/* Fields inferred from the digit updates and visibility calls. */
struct Counter {
    s32 group;
    f32 width, frame;
    s32 pad0C[6];
    s32 separator, tens, units, pad30, totalTens, totalUnits;
    s32 left, right, alternate;
    bool single;
};

/* matching device: the digit divisions omit the divide-by-zero check. */
extern "C" void func_0053DF24(Counter *c)
{
    c->single = false;
    s32 total = func_0025C9E0(&D_0073FF50[D_0073FF28], 0);
    s32 count = func_0025C8D0(&D_0073FF50[D_0073FF28], 0);
    if (D_0073FF28 == 24)
        return;
    if ((D_0073FF28 == 23) & (D_0073FF2C == 23)) {
        c->single = true;
        total = 1;
        count = 0;
    }
    if ((D_0073FF28 == 25) & (D_0073FF2C == 25)) {
        total = 1;
        count = 0;
        c->single = true;
    }
    if (D_0073FF28 == 26) {
        Name name;
        name = lookup(func_002716BC(), D_006F8460);
        total = 1;
        count = strcmp((const char *)&name, D_006F7B00) == 0;
        c->single = true;
    }
    if (D_0073FF28 == 27)
        c->single = true;

    func_0038D9CC(c->group, 8);
    func_0038DAC8(c->group, c->left, 12);
    func_0038DAC8(c->group, c->right, 12);
    if (c->single)
        func_0038DAC8(c->group, c->separator, 12);
    else
        func_0038DAC8(c->group, c->alternate, 12);
    func_0038EFC8(c->group, c->frame);

    if (count / 10 == 0)
        func_0038DAC8(c->group, c->tens, 12);
    else
        func_0038F5D4(c->group, c->tens, count / 10);
    func_0038F5D4(c->group, c->units, count % 10);
    if (total / 10 == 0)
        func_0038DAC8(c->group, c->totalTens, 12);
    else
        func_0038F5D4(c->group, c->totalTens, total / 10);
    func_0038F5D4(c->group, c->totalUnits, total % 10);
}
