// Constructor of a menu object built on the "rgcs" model ("/static", "ui_static"): looks up 16 model parts, creates
// two rows of six sprites and reads the parts' start vectors. Retail keeps both constructor copies: the base-object
// one (C2) at 0x002B5C44 and the complete-object one (C1) at 0x002B6294, each with its own float literals.
// Needed for the match: the class is 4-byte aligned (vectors are four floats, written through a 128-bit cast, so a
// pointer array at 0x1C8 is addressed as 0x1C8(this + 4 * i)); f124 and f148 are pointers (their null stores do not
// wait for the s32 loads that follow); sprite fields are set through small inline setters.
#include "common.h"

struct Vec {
    f32 x, y, z, w;
    Vec() {}
    void operator=(u128 a) { *(u128 *)this = a; }
};
struct Model {
    s32 f0, f4, f8, fC, f10, f14, f18;
    void Clear()
    {
        f0 = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};
struct Loader {
    u8 pad;
};
struct Part {
    u8 pad0[0x20];
    char name[0x40];
    f32 f60, f64, f68, f6C;
    u8 pad70[8];
    f32 f78, f7C;
    u8 pad80[8];
    f32 f88, f8C, f90, f94;
};
struct Sprite {
    s32 f0;
    s32 f4;
    u8 pad8[0x30];
    f32 f38, f3C, f40, f44, f48;
    u8 pad4C[0x18];
    f32 f64, f68, f6C, f70;
    s32 f74, f78, f7C, f80;
    u8 pad84;
    s8 f85;
    void SetSize(f32 w, f32 h)
    {
        f38 = w;
        f3C = h;
    }
    void SetScale(f32 x, f32 y)
    {
        f44 = x;
        f48 = y;
    }
    void SetColor(s32 c)
    {
        f74 = c;
        f78 = c;
        f7C = c;
        f80 = c;
    }
    void SetRect(f32 x0, f32 y0, f32 x1, f32 y1)
    {
        f70 = y1;
        f64 = x0;
        f68 = y0;
        f6C = x1;
    }
};
struct Config {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x6C];
    s32 f7C;
    s32 Get7C() { return f7C; }
};

extern "C" {
extern Loader *D_006A3320;
extern Config D_00649910;
extern u8 D_00698E48[];
bool func_00288498(s32, s32, s32);
s32 func_002885D8(s32, const char *);
s32 func_00288684(s32, const char *);
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
void func_002889A8(Sprite *, f32, f32, f32, f32);
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038E0F4(Model *, s32);
s32 func_0038E4BC(Model *, const char *);
s32 func_0038E4E0(Model *, s32);
u128 func_0038EE1C(Model *, s32, s32);
void func_0038F6A8(Model *, s32, f32, f32, f32, f32);
s32 func_0036F4AC(void *);
}

struct B_002B5C44 {
    Model *model;
    s8 base[4];
    s8 frame[4];
    s8 gm[4];
    s8 sa[4];
    s8 f14;
    f32 f18[4];
    u8 pad28[0x18];
    Vec f40[4];
    f32 f80, f84, f88;
    s8 f8C;
    s32 f90, f94;
    u8 pad98[8];
    Vec fA0[4];
    Vec fE0[4];
    s32 f120;
    void *f124;
    f32 f128[4];
    f32 f138[4];
    void *f148;
    s32 f14C[4];
    s32 f15C[4];
    f32 f16C;
    u8 pad170[0x58];
    Sprite *f1C8[6];
    Sprite *f1E0[6];
    u8 pad1F8[4];
    s32 f1FC;
    B_002B5C44();
};

B_002B5C44::B_002B5C44()
{
    s32 i;
    s32 tex;
    Part *part;
    Model *m;

    func_00288498(9, 0x10, 0x10);
    m = new Model;
    m->Clear();
    model = m;
    if (!D_006A3320) {
        D_006A3320 = new Loader;
    }
    func_0038D2DC(m, func_0038FCC4(D_006A3320, "rgcs", "/static", "ui_static"));
    func_0038D610(m, 9);
    func_0038DA5C(model, 0xC);
    func_0038E0F4(model, 5);
    base[0] = func_0038E4BC(model, "base_ci");
    base[1] = func_0038E4BC(model, "base_cr");
    base[2] = func_0038E4BC(model, "base_sq");
    base[3] = func_0038E4BC(model, "base_tr");
    frame[0] = func_0038E4BC(model, "f_ci");
    frame[1] = func_0038E4BC(model, "f_cr");
    frame[2] = func_0038E4BC(model, "f_sq");
    frame[3] = func_0038E4BC(model, "f_tr");
    gm[0] = func_0038E4BC(model, "gm_ci");
    gm[1] = func_0038E4BC(model, "gm_cr");
    gm[2] = func_0038E4BC(model, "gm_sq");
    gm[3] = func_0038E4BC(model, "gm_tr");
    sa[0] = func_0038E4BC(model, "sa_ci");
    sa[1] = func_0038E4BC(model, "sa_cr");
    sa[2] = func_0038E4BC(model, "sa_sq");
    sa[3] = func_0038E4BC(model, "sa_tr");
    f120 = 0;
    part = (Part *)func_0038E4E0(model, gm[0]);
    func_002885D8(9, part->name);
    tex = func_00288684(9, part->name);
    for (i = 0; i < 6; i++) {
        f1C8[i] = func_002886C0(9);
        func_00288AB0(f1C8[i], tex, -1, -1);
        f1C8[i]->f4 &= ~0xE;
        func_00288BD4(f1C8[i], 1, 1);
        f1C8[i]->f85 = 5;
        f1C8[i]->SetScale(0.5f, 0.5f);
        f1C8[i]->SetColor(0x80808080);
        f1C8[i]->SetSize(part->f78, part->f7C);
        f1C8[i]->f40 = 1.0f;
        func_002889A8(f1C8[i], part->f60, part->f64, part->f68, part->f6C);
        f1C8[i]->SetRect(part->f88 + 0.004f, part->f8C + 0.004f, part->f90 - 0.004f, part->f94 - 0.004f);
    }
    func_002885D8(9, "ui_cs_timelarge_pach");
    tex = func_00288684(9, "ui_cs_timelarge_pach");
    for (i = 0; i < 6; i++) {
        f1E0[i] = func_002886C0(9);
        func_00288AB0(f1E0[i], tex, -1, -1);
        f1E0[i]->f4 &= ~0xE;
        func_00288BD4(f1E0[i], 0, 1);
        f1E0[i]->f85 = 5;
        f1E0[i]->SetSize(0.5f, 0.5f);
        f1E0[i]->f40 = 1.0f;
        func_002889A8(f1E0[i], 0.0f, 0.0f, 0.046875f, 0.0714285671710968f);
        f1E0[i]->SetRect(0.0f, 0.0f, 0.09375f, 1.0f);
    }
    f80 = 1.0f;
    f84 = 1.0f;
    f88 = 0.0f;
    f8C = 0;
    for (i = 0; i < 4; i++) {
        f40[i] = func_0038EE1C(model, base[i], 4);
        f18[i] = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        f32 r = func_0036F4AC(D_00698E48) % 314;

        fE0[i] = func_0038EE1C(model, gm[i], 4);
        f14C[i] = 0;
        f15C[i] = 0;
        f128[i] = r * 0.01f;
        f138[i] = f128[i] + 1.57f;
    }
    f90 = 0;
    f94 = 0;
    for (i = 0; i < 4; i++) {
        fA0[i] = func_0038EE1C(model, frame[i], 4);
        func_0038F6A8(model, frame[i], 0.0f, 1.0f, 0.0f, 0.0f);
    }
    f16C = 0.0f;
    f148 = 0;
    f124 = 0;
    f14 = D_00649910.Get7C();
    f1FC = D_00649910.fC;
}
