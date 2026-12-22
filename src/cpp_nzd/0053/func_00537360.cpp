#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si a, b;
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
};

struct Stats {
    u8 unk0;
    u8 unk1;
    u8 pad2[4];
    u16 unk6;
};

extern "C" {
void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038EBB8(s32, f32, f32);
void func_0038EC34(s32, s32, f32, f32);
void func_0038F10C(s32, f32);
void func_0038F5D4(s32, s32, f32);
int func_0029157C(void);
void *func_00207F78(void);
s32 func_00236674(void);
s32 func_002366F0(void);
void *func_002716BC(void) throw();
Name func_003714A0(void *x, const Name &n) throw();
s32 strcmp(const char *, const char *) throw();
s32 strncmp(const char *, const char *, u32) throw();
extern s32 D_006354CC;
extern u8 D_006354D0;
extern Name D_006F3BD0;
extern Name D_006F3BF0;
extern char D_006F3C10[];
extern char D_006F3C18[];
}

static inline Name Lookup(void *x, Name key) { return func_003714A0(x, key); }

static inline bool EqW(v4si a, v4si b) {
    s32 r;
    v4si eq = __builtin_mips5900_pceqw(a, b);
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}
static inline bool Same(const v4si *x, Name y) { return EqW(x[0], y.a) && EqW(x[1], y.b); }

struct Panel {
    s32 group;
    s32 lives[2];
    s32 coins[4];
    s32 num[5];
    s32 ids[18];
    f32 unk78;
    f32 unk7C;
    u8 unk80;
    u8 unk81;
    f32 unk84;
    f32 unk88;
    u8 unk8C;
    u8 unk8D;
    void HideAll() {
        s32 i;
        func_0038DAC8(group, num[0], 0xC);
        func_0038DAC8(group, num[1], 0xC);
        func_0038DAC8(group, num[2], 0xC);
        func_0038DAC8(group, num[3], 0xC);
        func_0038DAC8(group, num[4], 0xC);
        for (i = 0; i < 18; i++) {
            func_0038DAC8(group, ids[i], 0xC);
        }
    }
};

extern "C" void func_00537360(Panel *p, bool show);

void func_00537360(Panel *p, bool show) {
    Stats *st;
    s32 i;
    u8 d1, d0;
    u32 v;
    u16 c3, c2, c1, c0;

    p->unk80 = show;
    if (p->unk81 != show) {
        if (show) {
            p->unk84 = 1.0f;
            p->unk88 = 0.16f;
        } else {
            p->unk84 = 0.0f;
            p->unk88 = 0.2f;
        }
    }
    p->unk81 = p->unk80;
    func_0038D9CC(p->group, 8);
    func_0038F10C(p->group, p->unk78);
    func_0038EBB8(p->group, 0.0f, (1.0f - p->unk7C) * -0.3f);
    for (i = 0; i < 18; i++) {
        func_0038EC34(p->group, p->ids[i], (1.0f - p->unk7C) * 0.4f, 0.0f);
    }
    func_0038EC34(p->group, p->num[0], (1.0f - p->unk7C) * 0.4f, 0.0f);
    func_0038EC34(p->group, p->num[1], (1.0f - p->unk7C) * 0.4f, 0.0f);
    func_0038EC34(p->group, p->num[2], (1.0f - p->unk7C) * 0.4f, 0.0f);
    func_0038EC34(p->group, p->num[3], (1.0f - p->unk7C) * 0.4f, 0.0f);
    func_0038EC34(p->group, p->num[4], (1.0f - p->unk7C) * 0.4f, 0.0f);
    st = (Stats *)func_0029157C();
    v = st->unk0;
    if (v >= 99) {
        d1 = 9;
        d0 = 9;
    } else {
        d1 = v / 10;
        d0 = v % 10;
    }
    func_0038F5D4(p->group, p->lives[0], (f32)d1);
    func_0038F5D4(p->group, p->lives[1], (f32)d0);
    if (st->unk6 >= 9999) {
        c0 = 9;
        c1 = 9;
        c2 = 9;
        c3 = 9;
    } else {
        c3 = st->unk6 / 1000;
        c0 = st->unk6 % 10;
        c2 = st->unk6 % 1000 / 100;
        c1 = st->unk6 % 1000 % 100 / 10;
    }
    func_0038F5D4(p->group, p->coins[0], (f32)c3);
    func_0038F5D4(p->group, p->coins[1], (f32)c2);
    func_0038F5D4(p->group, p->coins[2], (f32)c1);
    func_0038F5D4(p->group, p->coins[3], (f32)c0);
    if (st->unk6 < 1000) {
        func_0038DAC8(p->group, p->coins[0], 0xC);
    }
    Name name = Lookup(func_002716BC(), D_006F3BD0);
    if (func_00236674()) {
        p->HideAll();
    } else if (func_002366F0()) {
        p->HideAll();
    } else if (Same((v4si *)func_00207F78(), D_006F3BF0)) {
        p->HideAll();
    } else if (((strcmp(D_006F3C10, (const char *)&name) == 0) & (strncmp(D_006F3C10, (const char *)func_00207F78(), 4) == 0)) ||
               ((strcmp(D_006F3C18, (const char *)&name) == 0) & (strncmp(D_006F3C18, (const char *)func_00207F78(), 5) == 0))) {
        func_0038F5D4(p->group, p->num[0], 1.0f);
        func_0038DAC8(p->group, p->num[1], 0xC);
        func_0038DAC8(p->group, p->num[2], 0xC);
    } else {
#ifndef VERSION_SCPS_15096
        s32 a, b;
#endif
        if (st->unk1 >= 99) {
            func_0038F5D4(p->group, p->num[1], 9.0f);
            func_0038F5D4(p->group, p->num[2], 9.0f);
            func_0038DAC8(p->group, p->num[0], 0xC);
        } else if (st->unk1 < 10) {
            func_0038F5D4(p->group, p->num[0], (f32)st->unk1);
            func_0038DAC8(p->group, p->num[1], 0xC);
            func_0038DAC8(p->group, p->num[2], 0xC);
        } else {
            func_0038F5D4(p->group, p->num[1], (f32)(st->unk1 / 10));
            func_0038F5D4(p->group, p->num[2], (f32)(st->unk1 % 10));
            func_0038DAC8(p->group, p->num[0], 0xC);
        }
#ifndef VERSION_SCPS_15096
        a = D_006354CC == 2;
        b = D_006354CC == 3;
        if (a | b | D_006354D0) {
            if (st->unk1 >= 2) {
                func_0038F5D4(p->group, p->num[4], 0.0f);
            } else {
                func_0038F5D4(p->group, p->num[4], 1.0f);
            }
        }
#endif
    }
    if (st->unk1 == 1) {
        func_0038F5D4(p->group, p->num[3], 1.0f);
    } else {
        func_0038F5D4(p->group, p->num[3], 0.0f);
    }
    if (p->unk84 < p->unk7C) {
        p->unk8C = 0;
        p->unk7C = p->unk7C - p->unk88;
    } else if (p->unk7C < p->unk84) {
        p->unk8C = 1;
        p->unk7C = p->unk7C + p->unk88;
    }
    v = p->unk80;
    if (v) {
        p->unk88 = p->unk88 * 0.92f;
    } else {
        p->unk88 = p->unk88 * 0.94f;
    }
    d1 = p->unk8C;
    if (p->unk8D != d1) {
        if ((u8)v) {
            p->unk88 = p->unk88 * 0.92f;
        } else {
            p->unk88 = p->unk88 * 0.94f;
        }
    }
    v = d1;
    p->unk8D = v;
}
