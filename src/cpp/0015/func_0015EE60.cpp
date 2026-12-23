#include "common.h"
typedef unsigned int size_t;

extern "C" {
extern s32 D_006A5CA0;
extern s32 D_006A5CD8;
extern f32 D_0063D55C;
extern f32 func_0049C590(void) throw();
extern void *func_0041B800(size_t) throw();
extern s32 Octaword_fromText(void *, const char *) throw();
extern s32 func_0049C5CC(void *, const void *) throw();
extern s32 func_0049C6D8(void *, const void *, void *, f32, f32, f32, f32) throw();
extern s32 func_0049C930(void *, const void *, void *, f32, f32, f32, f32) throw();
extern s32 func_001662E0(void *, void *) throw();
}

struct Name {
    u8 buf[0x20];
};

static inline const Name &mk(Name &n, const char *s) { Octaword_fromText(&n, s); return n; }

struct Param {
    void *vtbl;
    u8 pad04[0x34];
    void *target;
    static void *operator new(size_t n, int) { return func_0041B800(n); }
    Param(const Name &n) { func_0049C5CC(this, &n); }
};

struct FloatParam : Param {
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4C[4];
    FloatParam(const Name &n, f32 *t, const f32 min, const f32 max, const f32 step, const f32 def) : Param(n) {
        vtbl = &D_006A5CA0;
        target = t;
        f3C = min;
        f40 = max;
        f44 = step;
        f48 = def;
    }
};

struct ByteParam : Param {
    s8 f3C;
    s8 f3D;
    s8 f3E;
    s8 f3F;
    ByteParam(const Name &n, s8 *t, const s8 max, const s8 def) : Param(n) {
        vtbl = &D_006A5CD8;
        target = t;
        f3C = 0;
        f3D = max;
        f3E = 1;
        f3F = def;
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

struct Flag {
    s8 v;
    Flag() : v(0) {}
};
struct Elem {
    f32 (*fn)(void);
    Flag a;
    Flag b;
    Flag c;
    Elem() : fn(func_0049C590) {}
};

struct ElemSet {
    Elem e[4];
    u8 pad[0x40];
    ElemSet() throw();
};

struct Flt {
    f32 v;
    Flt(const f32 x) : v(x) {}
};

struct B_001661EC {
    B_001661EC() throw();
    virtual void key();
    virtual ~B_001661EC() throw();
    u8 pad04[0xC];
};

struct C_006A5C78 : B_001661EC {
    C_006A5C78() throw();
    virtual void key();
    virtual ~C_006A5C78() throw();
    ElemSet f10;
    Elem f70;
    u8 pad78[0x10];
    Flt f88;
    Flt f8C;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    s8 fA0;
    s8 fA1;
    s8 fA2;
};

C_006A5C78::C_006A5C78() throw() : f88(10.0f), f8C(0.0f) {
    Name n0, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11;
    FloatParam *fp;
    ByteParam *bp;
    TrackerParam *tp;
    ScaleParam *sp;
    f32 frame = D_0063D55C;
    f32 tmax = frame * 999.0f;
    f32 tstep = frame * 1.0f;
    f32 tdef = frame * 60.0f;

    fp = new (0) FloatParam(mk(n0, "TotalTime"), &f90, frame, tmax, tstep, tdef);
    f90 = tdef;
    func_001662E0(this, fp);
    fp = new (0) FloatParam(mk(n1, "Loop"), &f9C, 0.0f, 999.0f, 1.0f, 1.0f);
    f9C = 1.0f;
    func_001662E0(this, fp);
    bp = new (0) ByteParam(mk(n2, "LoopBehav"), &fA0, 3, 0);
    fA0 = 0;
    func_001662E0(this, bp);
    bp = new (0) ByteParam(mk(n3, "Dynamic"), &fA1, 1, 0);
    fA1 = 0;
    func_001662E0(this, bp);
    bp = new (0) ByteParam(mk(n4, "ForceFront"), &fA2, 1, 0);
    fA2 = 0;
    func_001662E0(this, bp);
    tp = new (0) TrackerParam(mk(n5, "Tracker"), &f70, 0.0f, 5.0f, 0.01f, 1.0f);
    func_001662E0(this, tp);
    fp = new (0) FloatParam(mk(n6, "Quantize"), &f94, 0.0f, 10.0f, 0.01f, 0.0f);
    f94 = 0.0f;
    func_001662E0(this, fp);
    sp = new (0) ScaleParam(mk(n7, "Scale"), &f10, 0.0f, 10.0f, 0.01f, 1.0f);
    func_001662E0(this, sp);
    fp = new (0) FloatParam(mk(n8, "LodThre"), &f98, 0.0f, 1.0f, 0.001f, 0.0f);
    f98 = 0.0f;
    func_001662E0(this, fp);
    fp = new (0) FloatParam(mk(n9, "BndSphere"), &f88.v, 0.0f, 300.0f, 1.0f, 10.0f);
    f88.v = 10.0f;
    func_001662E0(this, fp);
    fp = new (0) FloatParam(mk(n10, "BndOffsY"), &f8C.v, -100.0f, 100.0f, 1.0f, 0.0f);
    f8C.v = 0.0f;
    func_001662E0(this, fp);
    bp = new (0) ByteParam(mk(n11, "ForceTerm"), &fA0, 1, 0);
    fA0 = 0;
    func_001662E0(this, bp);
}
