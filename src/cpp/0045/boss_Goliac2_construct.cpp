#include "game/entity/boss_bossBase.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of float words before combining the four lanes. */
static inline Vec vec(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 lo, hi; };
struct Labels { const char *text[3]; };
struct Node { u8 pad[0x30]; u8 enabled; };
struct Data { u8 pad[0x24]; f32 value; };
struct Model { u8 pad[0x114]; f32 f114; u8 gap[0x5E]; bool visible; u8 gap177[0x79]; };

extern "C" {
extern u8 D_006304B8[], D_00630518[];
extern u8 D_006A31C0[], boss_Goliac2_vtable[], D_006A4150[], D_006A4160[], D_006A4170[], D_006A4180[], boss_CameraCtrl_vtable[], boss_StreamManagerGA2_vtable[];
extern const char D_006BB680[], D_006BB7D0[], D_006BB878[], D_006BB880[], D_006BB890[], D_006BB8A0[], D_006BB8B0[];
extern const char D_006BB8C0[], D_006BB8D0[], D_006BB8E0[], D_006BB8F0[], D_006BB900[], D_006BB910[], D_006BB920[];
extern const char D_006BB930[];
extern const Labels D_006BB868;
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, Vec, s32);
/* matching device: the caller uses the result through its own type. */
s32 func_00103E60(void *, const char *, const char *);
/* matching device: argument types as this caller passes them. */
void func_001043E8(void *, s32, s32);
/* matching device: argument types as this caller passes them. */
void func_00105FD4(Vec);
/* matching device: pointer types of this caller. */
void func_001072A4(Data *, const char *);
/* matching device: pointer types of this caller. */
s32 func_00107898(Data *, const char *);
void func_00108EB0(void *);
/* matching device: pointer types of this caller. */
void func_0010CD14(void *);
/* matching device: pointer types of this caller. */
void func_0010D3DC(void *);
void func_0010D530(void *);
/* matching device: pointer types of this caller. */
void func_0010E4CC(Model *, void *, const Name &, void *, s32);
/* matching device: pointer types of this caller. */
void func_0010EFE0(Model *, const char *);
/* matching device: argument types as this caller passes them. */
void func_00275DD8(Model *, const Name &);
/* matching device: argument types as this caller passes them. */
void func_00275E64(Model *, const Name &);
void func_004432CC(void *);
/* matching device: the caller uses the result through its own type. */
Vec func_0044BD3C(f32, f32, f32, f32);
/* matching device: argument types as this caller passes them. */
void boss_WeakPointGoli2_construct(void *, void *, const char *);
/* matching device: pointer types of this caller. */
void func_0045B04C(void *);
void func_0045B8D4(void *);
}

#define AT(type, offset) (*(type *)(self + (offset)))
#define BASE ((boss_bossBase *)self)

inline void *operator new(unsigned int, void *p) { return p; }

/* Three 0x40-byte records at +0x170. */
struct Record {
    void *table;
    s128 f10;
    s32 f20, f24;
    f32 f28, f2C;
    s32 f30, f34, f38;
    Record() : f20(0), f24(1), f28(1), f2C(1), f30(0), f34(0), f38(0) { f10 = 0; table = D_006A31C0; }
};
struct Table {
    u8 pad[0x290];
    Table() { func_004432CC(this); }
};
struct Records { Record item[3]; };
struct Tables { Table item[3]; };

/* The settings at +0x3600 share this start; each derived class sets its own limit and table. */
struct Setting {
    void *table;
    s32 value, limit;
    bool active, enabled;
};
struct Range : Setting { s32 f10; bool f14; };
struct Counter : Setting {
    bool fE, fF;
    s32 f10;
    Counter() { value = 0; active = false; enabled = true; fE = false; fF = false; f10 = 0; table = D_006A4150; }
};
struct Counters { Counter item[6]; };

/* A child with a data block and three looked-up values. */
struct boss_CameraCtrl : boss_bossBase {
    Data *data;
    s32 f128, f12C, f130;
    u8 gap134[0xC];
    Vec f140;
    f32 f150, f154;
    bool f158;

    boss_CameraCtrl();
    void init()
    {
        Vec origin = func_0044BD3C(0, 0, 0, 0);
        boss_bossBase_construct_base(this, Octaword_fromText(D_006BB880), origin, 6);
        *(void **)this = boss_CameraCtrl_vtable;
        data = newData(D_006BB890);
        f128 = func_00107898(data, D_006BB8A0);
        f12C = func_00107898(data, D_006BB8B0);
        f130 = func_00107898(data, D_006BB8C0);
        f140 = func_0044BD3C(0, 0, 0, 0);
        f154 = f150 = 3.4028234663852886e+38f;
        f158 = false;
    }
    static Data *newData(const char *name)
    {
        Data *p = (Data *)::operator new(0x30);
        func_001072A4(p, name);
        return p;
    }
};

struct boss_StreamManagerGA2 : boss_bossBase {
    f32 f124, f128;
    s32 f12C;
    f32 f130;
    bool f134, f135;
    s64 f138;

    boss_StreamManagerGA2();
    void init(u8 *self)
    {
        Vec origin = func_0044BD3C(0, 0, 0, 0);
        boss_bossBase_construct_base(this, Octaword_fromText(D_006BB930), origin, 6);
        *(void **)this = boss_StreamManagerGA2_vtable;
        f128 = 0;
        f124 = 0;
        f130 = 0;
        f12C = -1;
        f134 = false;
        f135 = false;
        f128 = AT(boss_CameraCtrl *, 0x134)->data->value;
    }
};
struct boss_WeakPointGoli2 : boss_bossBase {
    u8 pad124[0x130 - 0x124];
    f32 f130;

    boss_WeakPointGoli2();
};

extern "C" void boss_Goliac2_construct(u8 *self, s32 mode)
{
    boss_bossBase_construct_base(self, Octaword_fromText(D_006BB878), vec(0, 0, 0, 0), 6);
    AT(void *, 0) = boss_Goliac2_vtable;
    new (self + 0x170) Records;
    func_0010D3DC(self + 0x250);
    func_0010D3DC(self + 0x330);
    func_0010D3DC(self + 0x410);
    func_0010D3DC(self + 0x4F0);
    func_0010D3DC(self + 0x5D0);
    func_0010D3DC(self + 0x6B0);
    func_0010D3DC(self + 0x790);
    func_0010D3DC(self + 0x870);
    func_0010D3DC(self + 0x950);
    func_0010D3DC(self + 0xA30);
    func_0010D3DC(self + 0xB10);
    func_0010D530(self + 0xBF0);
    func_0010D530(self + 0xC70);
    func_0010D530(self + 0xCF0);
    func_0010D530(self + 0xD70);
    func_0010D530(self + 0xDF0);
    func_0010D530(self + 0xE70);
    func_0010D530(self + 0xEF0);
    func_0010D530(self + 0xF70);
    func_0010D530(self + 0xFF0);
    func_0010D530(self + 0x1070);
    func_0010D530(self + 0x10F0);
    func_0010D530(self + 0x1170);
    func_0010D530(self + 0x11F0);
    func_0010D530(self + 0x1270);
    func_0010D530(self + 0x12F0);
    func_0010D530(self + 0x1370);
    func_0010D530(self + 0x13F0);
    func_0010D530(self + 0x1470);
    func_0010D530(self + 0x14F0);
    func_0010D530(self + 0x1570);
    func_0010D530(self + 0x15F0);
    func_0010D530(self + 0x1670);
    func_0010D530(self + 0x16F0);
    func_0010D530(self + 0x1770);
    func_0010D530(self + 0x17F0);
    func_0010D530(self + 0x1870);
    func_0010D530(self + 0x18F0);
    func_0010D530(self + 0x1970);
    func_0010D530(self + 0x19F0);
    func_0010D530(self + 0x1A70);
    func_0010D530(self + 0x1AF0);
    func_0010D530(self + 0x1B70);
    func_0010D530(self + 0x1BF0);
    func_0010D530(self + 0x1C70);
    func_0010D530(self + 0x1CF0);
    func_0010D530(self + 0x1D70);
    func_0010D530(self + 0x1DF0);
    func_0010D530(self + 0x1E70);
    func_0010D530(self + 0x1EF0);
    func_0010D530(self + 0x1F70);
    func_0010D530(self + 0x1FF0);
    func_0010D530(self + 0x2070);
    func_0010D530(self + 0x20F0);
    func_0010D530(self + 0x2170);
    func_0010D530(self + 0x21F0);
    new (self + 0x2270) Tables;
    func_00108EB0(self + 0x2A20);
    func_0045B8D4(self + 0x2E30);
    AT(Setting, 0x3600).value = 0;
    AT(Setting, 0x3600).active = false;
    AT(Setting, 0x3600).enabled = true;
    AT(Setting, 0x3600).table = D_006A4180;
    AT(Setting, 0x3600).limit = 1;
    AT(Range, 0x3610).value = 0;
    AT(Range, 0x3610).active = false;
    AT(Range, 0x3610).enabled = true;
    AT(Range, 0x3610).table = D_006A4170;
    AT(Range, 0x3610).f14 = false;
    AT(Range, 0x3610).limit = 8;
    AT(Range, 0x3628).value = 0;
    AT(Range, 0x3628).active = false;
    AT(Range, 0x3628).enabled = true;
    AT(Range, 0x3628).table = D_006A4160;
    AT(Range, 0x3628).f14 = false;
    AT(Range, 0x3628).limit = 10;
    new (self + 0x3640) Counters;

    /* matching device: the flag set below is held in a register from here on. */
    bool on = true;
    AT(f32, 0x23C) = 3.0f;
    AT(s32, 0x240) = 2;
    boss_CameraCtrl *cursor = (boss_CameraCtrl *)::operator new(sizeof(boss_CameraCtrl));
    cursor->init();
    AT(boss_CameraCtrl *, 0x134) = cursor;

    Model *first = (Model *)::operator new(sizeof(Model));
    func_0010E4CC(first, self, Octaword_fromText(D_006BB8D0), D_006304B8, 6);
    BASE->model = first;
    func_0010EFE0(first, D_006BB680);
    func_00275DD8((Model *)BASE->model, Octaword_fromText(D_006BB8D0));
    func_00275E64((Model *)BASE->model, Octaword_fromText(D_006BB8D0));
    Model *second = (Model *)::operator new(sizeof(Model));
    func_0010E4CC(second, self, Octaword_fromText(D_006BB8E0), D_00630518, 4);
    AT(Model *, 0x124) = second;
    second->f114 = 0;
    func_0010EFE0(second, D_006BB680);
    ((Model *)BASE->model)->visible = false;
    AT(Model *, 0x124)->visible = false;
    func_0045B04C(self);
    {
        void *panel = ::operator new(0x8A0);
        boss_WeakPointGoli2_construct(panel, self, D_006BB8F0);
        AT(void *, 0x128) = panel;
    }
    {
        void *panel = ::operator new(0x8A0);
        boss_WeakPointGoli2_construct(panel, self, D_006BB900);
        AT(void *, 0x12C) = panel;
    }
    {
        void *panel = ::operator new(0x8A0);
        boss_WeakPointGoli2_construct(panel, self, D_006BB910);
        AT(void *, 0x130) = panel;
    }
    BASE->f7A = on;
    BASE->f79 = on;
    {
        Data *data = (Data *)::operator new(0x30);
        func_001072A4(data, D_006BB920);
        AT(Data *, 0x150) = data;
    }
    AT(f32, 0x154) = 0;
    for (s32 i = 0; i < 6; i++)
        AT(s32, 0x138 + i * 4) = 0;
    f32 zero = 0;
    func_00105FD4(vec(zero, 14, zero, zero));
    AT(s32, 0x158) = 0;
    func_0010CD14(self + 0x1470);
    boss_StreamManagerGA2 *gauge = (boss_StreamManagerGA2 *)::operator new(sizeof(boss_StreamManagerGA2));
    gauge->init(self);
    AT(boss_StreamManagerGA2 *, 0x160) = gauge;
    Labels labels = D_006BB868;
    /* matching device: +0x138 is never set here; naming it keeps gauge live past the store above. */
    asm("" : "=m"(gauge->f138));
    for (s32 i = 0; i < 3; i++) {
        s32 part = func_00103E60(self, D_006BB7D0, labels.text[i]);
        AT(s32, 0x164 + i * 4) = part;
        AT(s32, 0x1A8 + i * 0x40) = part;
    }
    if (mode)
        func_001043E8(self, mode, 1);
    else
        func_001043E8(self, 1, 1);
    AT(s32, 0x238) = 0;
    AT(s32, 0x230) = 0;
    if (mode >= 5) {
        boss_WeakPointGoli2 *panel = AT(boss_WeakPointGoli2 *, 0x12C);
        panel->f130 = 50.0f;
        ((Node *)panel->scenery)->enabled = 0;
    }
    if (mode >= 7) {
        boss_WeakPointGoli2 *panel = AT(boss_WeakPointGoli2 *, 0x128);
        panel->f130 = 50.0f;
        ((Node *)panel->scenery)->enabled = 0;
    }
    if (mode >= 9) {
        boss_WeakPointGoli2 *panel = AT(boss_WeakPointGoli2 *, 0x130);
        panel->f130 = 50.0f;
        ((Node *)panel->scenery)->enabled = 0;
    }
}
