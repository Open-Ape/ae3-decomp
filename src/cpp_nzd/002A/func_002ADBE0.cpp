#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si v[2];
    Name() {}
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};

struct Stats {
    u8 unk0;
    u8 unk1;
};

struct GroupInfo {
    s32 pad0[2];
    f32 unk8;
};

struct Group {
    GroupInfo *info;
};

extern "C" {
void func_0038D9CC(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038DAC8(Group *, s32, u32);
void func_0038DB5C(Group *, s32, f32);
void func_0038DBF8(Group *, f32, u8);
void func_0038DC78(Group *, s32, s32, f32);
void func_0038EC34(Group *, s32, f32, f32);
void func_0038EFC8(Group *, f32);
void func_0038F028(Group *, s32, f32);
f32 func_0038F340(Group *, s32);
void func_0038F5D4(Group *, s32, f32);
void func_0038F6A8(Group *, s32, f32, f32, f32, f32);
void func_0038F998(Group *, s32, f32, f32);
f32 func_002ABCB4(s32);
int func_0029157C(void);
void *func_00207F78(void);
s32 func_002366F0(void);
void *func_002716BC(void) throw();
Name func_003714A0(void *x, const Name &n) throw();
s32 strcmp(const char *, const char *) throw();
s32 strncmp(const char *, const char *, u32) throw();
extern s32 D_006A3318;
extern Name D_006F6CC0, D_006F6CE0, D_006F6D00, D_006F6D20, D_006F6D40, D_006F6D60, D_006F6D80;
extern Name D_006F6DA0, D_006F6DC0, D_006F6DE0, D_006F6E00, D_006F6E20, D_006F6E40, D_006F6E60;
extern char D_006F6C90[];
extern char D_006F6C98[];
}

static inline Name Lookup(void *x, Name key) { return func_003714A0(x, key); }

static inline bool EqW(v4si a, v4si b) {
    s32 r;
    v4si eq = __builtin_mips5900_pceqw(a, b);
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}
static inline bool Same(const v4si *x, Name y) { return EqW(x[0], y.v[0]) && EqW(x[1], y.v[1]); }

struct Panel {
    Group *group;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    s32 pad14[2];
    s32 id1C;
    s32 id20;
    s32 id24;
    s32 id28;
    s32 id2C;
    s32 id30;
    s32 id34;
    s32 id38;
    s32 id3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 id4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    f32 unk64;
    f32 unk68;
};

extern "C" void func_002ADBE0(Panel *p);

void func_002ADBE0(Panel *p) {
    Stats *st;
    f32 scale;
    s32 special;

    if (Same((v4si *)func_00207F78(), D_006F6CC0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6CE0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6D00)) return;
    if (Same((v4si *)func_00207F78(), D_006F6D20)) return;
    if (Same((v4si *)func_00207F78(), D_006F6D40)) return;
    if (Same((v4si *)func_00207F78(), D_006F6D60)) return;
    if (Same((v4si *)func_00207F78(), D_006F6D80)) return;
    if (Same((v4si *)func_00207F78(), D_006F6DA0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6DC0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6DE0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6E00)) return;
    if (Same((v4si *)func_00207F78(), D_006F6E20)) return;
    if (Same((v4si *)func_00207F78(), D_006F6E40)) return;
    if (func_002366F0()) return;
    st = (Stats *)func_0029157C();
    Name name = Lookup(func_002716BC(), D_006F6E60);
    special = (strcmp(D_006F6C90, (const char *)&name) == 0) & (strncmp(D_006F6C90, (const char *)func_00207F78(), 4) == 0);
    if ((strcmp(D_006F6C98, (const char *)&name) == 0) & (strncmp(D_006F6C98, (const char *)func_00207F78(), 5) == 0)) {
        special = 1;
    }
    if (special) {
        func_0038D9CC(p->group, 8);
        func_0038EFC8(p->group, p->unk10);
        { f32 a = p->unk10 + 90.0f; f32 b = p->group->info->unk8 - 1.0f; func_0038F028(p->group, p->id2C, a <? b); }
        func_0038DAC8(p->group, p->id4C, 0xC);
        func_0038DAC8(p->group, p->id1C, 0xC);
        func_0038DAC8(p->group, p->id20, 0xC);
        func_0038DAC8(p->group, p->id24, 0xC);
        func_0038DAC8(p->group, p->id28, 0xC);
        func_0038DAC8(p->group, p->id3C, 0xC);
        func_0038DAC8(p->group, p->id34, 0xC);
        func_0038DAC8(p->group, p->id38, 0xC);
        func_0038F028(p->group, p->id2C, (f32)p->unk54);
        func_0038EC34(p->group, p->id2C, 0.0f, func_0038F340(p->group, p->id30));
        func_0038F5D4(p->group, p->id30, 0.0f);
        func_0038DBF8(p->group, func_002ABCB4(D_006A3318), 0);
    } else {
        scale = 1.0f;
        func_0038D9CC(p->group, 8);
        func_0038EFC8(p->group, p->unk10);
        func_0038DAC8(p->group, p->id2C, 0xC);
        if (st->unk1 == 0) {
            func_0038DA5C(p->group, 0xC);
        } else if (st->unk1 == 1) {
            func_0038DAC8(p->group, p->id34, 0xC);
            func_0038DAC8(p->group, p->id38, 0xC);
            func_0038DAC8(p->group, p->id3C, 0xC);
            func_0038DAC8(p->group, p->id1C, 0xC);
            func_0038DAC8(p->group, p->id24, 0xC);
            func_0038DAC8(p->group, p->id28, 0xC);
            if (p->unk8 == 0) {
                f32 y;
                func_0038DAC8(p->group, p->id20, 0xC);
                func_0038F028(p->group, p->id4C, 30.0f - p->unk64 * 30.0f);
                func_0038DB5C(p->group, p->id4C, p->unk64 * 0.5f);
                func_0038EC34(p->group, p->id4C, p->unk64 * 0.4f + -0.4f, 0.0f);
                y = -func_0038F340(p->group, p->id30);
                scale = p->unk64 * 0.5f;
                func_0038DC78(p->group, p->id30, 0, scale);
                func_0038EC34(p->group, p->id30, 0.4f - p->unk64 * 0.4f, y);
                func_0038F5D4(p->group, p->id30, 1.0f);
                func_0038F6A8(p->group, p->id30, 0.0f, 1.0f, 0.0f, 0.0f);
            } else {
                f32 s;
                func_0038DAC8(p->group, p->id4C, 0xC);
                if (p->unk68 >= 1.0f) {
                    s = (p->unk68 - 1.0f) * 0.6f + 1.0f;
                    func_0038F028(p->group, p->id20, (f32)p->unk58);
                    func_0038F998(p->group, p->id20, s, s);
                    func_0038DB5C(p->group, p->id20, p->unk68);
                    func_0038EC34(p->group, p->id20, 0.0f, func_0038F340(p->group, p->id30));
                } else {
                    func_0038DAC8(p->group, p->id20, 0xC);
                }
                s = (p->unk64 - 1.0f) * 0.6f + 1.0f;
                func_0038F998(p->group, p->id30, s, s);
                func_0038DB5C(p->group, p->id30, p->unk64);
                func_0038F5D4(p->group, p->id30, 1.0f);
                func_0038F6A8(p->group, p->id30, 0.0f, 1.0f, 0.0f, 0.0f);
            }
        } else {
            if (st->unk1 >= 5) {
                func_0038F028(p->group, p->id1C, (p->unk10 + 90.0f) <? (p->group->info->unk8 - 1.0f));
                func_0038DAC8(p->group, p->id4C, 0xC);
                func_0038DAC8(p->group, p->id20, 0xC);
                func_0038DAC8(p->group, p->id24, 0xC);
                func_0038DAC8(p->group, p->id28, 0xC);
                if (st->unk1 >= 99) {
                    p->unk44 = 9;
                    p->unk48 = 9;
                } else {
                    p->unk44 = st->unk1 / 10u;
                    p->unk48 = st->unk1 % 10u;
                }
                func_0038F028(p->group, p->id1C, (f32)p->unk54);
                func_0038EC34(p->group, p->id1C, 0.0f, func_0038F340(p->group, p->id30));
                func_0038F5D4(p->group, p->id38, (f32)p->unk44);
                func_0038F5D4(p->group, p->id3C, (f32)p->unk48);
                func_0038F5D4(p->group, p->id30, 0.0f);
            } else {
                f32 y;
                func_0038DAC8(p->group, p->id4C, 0xC);
                func_0038DAC8(p->group, p->id34, 0xC);
                func_0038DAC8(p->group, p->id38, 0xC);
                func_0038DAC8(p->group, p->id3C, 0xC);
                switch (st->unk1) {
                case 1:
                    func_0038DAC8(p->group, p->id20, 0xC);
                case 2:
                    func_0038DAC8(p->group, p->id24, 0xC);
                case 3:
                    func_0038DAC8(p->group, p->id28, 0xC);
                    break;
                }
                func_0038F028(p->group, p->id1C, (f32)p->unk54);
                func_0038F028(p->group, p->id20, (f32)p->unk58);
                func_0038F028(p->group, p->id24, (f32)p->unk5C);
                func_0038F028(p->group, p->id28, (f32)p->unk60);
                y = func_0038F340(p->group, p->id30);
                func_0038EC34(p->group, p->id1C, 0.0f, y);
                func_0038EC34(p->group, p->id20, 0.0f, y);
                func_0038EC34(p->group, p->id24, 0.0f, y);
                func_0038EC34(p->group, p->id28, 0.0f, y);
                func_0038F5D4(p->group, p->id30, 0.0f);
            }
        }
        func_0038DBF8(p->group, func_002ABCB4(D_006A3318), 0);
        if (st->unk1 == 1) {
            func_0038DC78(p->group, p->id30, 0, scale * func_002ABCB4(D_006A3318));
        }
    }
}
