// Constructor of a particle emitter description (vtable D_006A5E68): registers its twenty editable parameters
// ("PtLife" ... "LodInfl"). Retail keeps both constructor copies: the base-object one (C2) at 0x00160B2C and the
// complete-object one (C1) at 0x0016142C, each with its own float literals.
// Needed for the match: all registrations form one comma expression, so each Name temporary keeps its own stack
// slot; Name is copied by the default assignment (a user operator= keeps the address of the copied member in a
// saved register, which changes the register allocation of the whole function); the frame-based default of the
// first parameter is computed before the first allocation.
#include "common.h"
typedef unsigned int size_t;

struct Name {
    u128 a, b;
    Name() {}
    Name(const char *s) throw();
};

extern "C" {
extern char D_006A5CA0[];
extern char D_006A5CD8[];
extern char D_006A5D98[];
extern char D_006A5DF8[];
extern f32 D_0063D55C;
extern f32 func_0049C590(void) throw();
extern void *func_0041B800(size_t) throw();
extern void func_0049C5CC(void *, const void *) throw();
extern void func_0049C6D8(void *, const void *, void *, f32, f32, f32, f32) throw();
extern void func_0049C930(void *, const void *, void *, f32, f32, f32, f32) throw();
extern void func_0049DBEC(void *, const void *, void *) throw();
extern void func_001662E0(void *, void *) throw();
extern void func_0016DEFC(void *, void *) throw();
}

struct Param {
    void *vtbl;
    u8 pad04[0xC];
    Name name;
    bool f30;
    s32 f34;
    void *target;
    static void *operator new(size_t n, int) { return func_0041B800(n); }
    Param() : vtbl(D_006A5D98), name("")
    {
        f30 = false;
        f34 = 0;
    }
    Param(const Name &n) { func_0049C5CC(this, &n); }
};

struct FloatParam : Param {
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4C[4];
    FloatParam(const Name &n, f32 *t, const f32 min, const f32 max, const f32 step, const f32 def) : Param(n) {
        vtbl = D_006A5CA0;
        target = t;
        f3C = min;
        f40 = max;
        f44 = step;
        f48 = def;
        *t = def;
    }
};

struct ByteParam : Param {
    s8 f3C;
    s8 f3D;
    s8 f3E;
    s8 f3F;
    ByteParam(const Name &n, s8 *t, const s8 min, const s8 max, const s8 def) : Param(n) {
        vtbl = D_006A5CD8;
        target = t;
        f3C = min;
        f3D = max;
        f3E = 1;
        f3F = def;
        *t = def;
    }
};

struct NameParam : Param {
    NameParam(const Name &n, Name *t) {
        target = t;
        name = n;
        vtbl = D_006A5DF8;
    }
};

struct TrackerParam {
    u8 pad[0x2C0];
    static void *operator new(size_t n, int) { return func_0041B800(n); }
    TrackerParam(const Name &n, void *t, f32 min, f32 max, f32 step, f32 def) {
        func_0049C6D8(this, &n, t, min, max, step, def);
    }
};

struct ScaleParam {
    u8 pad[0xA40];
    static void *operator new(size_t n, int) { return func_0041B800(n); }
    ScaleParam(const Name &n, void *t, f32 min, f32 max, f32 step, f32 def) {
        func_0049C930(this, &n, t, min, max, step, def);
    }
};

struct ColorParam {
    u8 pad[0xA40];
    static void *operator new(size_t n, int) { return func_0041B800(n); }
    ColorParam(const Name &n, void *t) {
        func_0049DBEC(this, &n, t);
    }
};

struct Flag {
    s8 v;
    Flag() : v(0) {}
};
struct Tracker {
    f32 (*fn)(void);
    Flag a;
    Flag b;
    Flag c;
    u8 pad[0x10];
    Tracker() : fn(func_0049C590) {}
};

struct ElemSet {
    u8 pad[0x60];
    ElemSet() throw();
};

struct B_001661EC {
    B_001661EC() throw();
    virtual void key();
    virtual ~B_001661EC() throw();
    u8 pad04[0xC];
};

struct C_006A5E60 : B_001661EC {
    C_006A5E60() throw();
    virtual void key();
    virtual ~C_006A5E60() throw();
    Name texName;
    ElemSet f30;
    ElemSet f90;
    ElemSet fF0;
    ElemSet gravity;
    ElemSet color;
    Tracker life;
    Tracker birthRate;
    Tracker birthItvl;
    Tracker angle;
    Tracker posW;
    Tracker dist;
    Tracker size;
    Tracker distScl;
    Tracker sizeScl;
    Tracker rotZ;
    Tracker uvSpeed;
    Flag texDivU;
    Flag texDivV;
    s8 uvRndIdx;
    s8 blendType;
    s8 rotGravity;
    f32 lodInfl;
    s32 f324;
};

C_006A5E60::C_006A5E60() throw() : texName(""), f324(0) {
    FloatParam *fp;
    ByteParam *bp;
    TrackerParam *tp;
    ScaleParam *sp;
    ColorParam *cp;
    NameParam *np;
    f32 frame = D_0063D55C;
    f32 tdef;

    func_0016DEFC(&f30, this);
    tdef = frame * 10.0f;
    func_001662E0(this, new (0) TrackerParam(Name("PtLife"), &life, 0.0f, frame * 999.0f, frame, tdef)),
    func_001662E0(this, new (0) TrackerParam(Name("BirthRate"), &birthRate, 0.0f, 100.0f, 0.01f, 1.0f)),
    func_001662E0(this, new (0) TrackerParam(Name("BirthItvl"), &birthItvl, frame, frame * 999.0f, frame, frame)),
    func_001662E0(this, new (0) TrackerParam(Name("Angle"), &angle, 0.0f, 1.0f, 0.001f, 0.0f)),
    func_001662E0(this, new (0) TrackerParam(Name("PtPosW"), &posW, 0.0f, 1.0f, 0.01f, 1.0f)),
    func_001662E0(this, new (0) TrackerParam(Name("PtDist"), &dist, -100.0f, 100.0f, 0.01f, 0.0f)),
    func_001662E0(this, new (0) TrackerParam(Name("PtDistScl"), &distScl, 0.0f, 10.0f, 0.01f, 1.0f)),
    func_001662E0(this, new (0) TrackerParam(Name("PtSize"), &size, 0.0f, 100.0f, 0.01f, 2.0f)),
    func_001662E0(this, new (0) TrackerParam(Name("PtSizeScl"), &sizeScl, 0.0f, 10.0f, 0.01f, 1.0f)),
    func_001662E0(this, new (0) TrackerParam(Name("PtRotZ"), &rotZ, -10.0f, 10.0f, 0.001f, 0.0f)),
    func_001662E0(this, new (0) ScaleParam(Name("Gravity"), &gravity, -100.0f, 100.0f, 0.1f, 0.0f)),
    func_001662E0(this, new (0) ByteParam(Name("RotGravity"), &rotGravity, 0, 1, 0)),
    func_001662E0(this, new (0) ColorParam(Name("PtColor1"), &color)),
    func_001662E0(this, new (0) ByteParam(Name("BlendType"), &blendType, 0, 9, 1)),
    func_001662E0(this, new (0) NameParam(Name("TexName"), &texName)),
    func_001662E0(this, new (0) TrackerParam(Name("UvSpeed"), &uvSpeed, 0.0f, 10.0f, 0.01f, 0.0f)),
    func_001662E0(this, new (0) ByteParam(Name("UvRndIdx"), &uvRndIdx, 0, 1, 0)),
    func_001662E0(this, new (0) ByteParam(Name("TexDivU"), &texDivU.v, 1, 16, 1)),
    func_001662E0(this, new (0) ByteParam(Name("TexDivV"), &texDivV.v, 1, 16, 1)),
    func_001662E0(this, new (0) FloatParam(Name("LodInfl"), &lodInfl, 0.0f, 3.0f, 0.01f, 0.0f));
}
