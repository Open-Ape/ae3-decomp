#include "common.h"
typedef unsigned int size_t;

extern "C" {
extern s32 D_006A5C90;
extern s32 D_006A5CA0;
extern s32 D_006A5CD8;
extern s32 func_0016612C(void *) throw();
extern s32 func_0015E884(void *) throw();
extern void *func_0041B800(size_t) throw();
extern s32 Octaword_fromText(void *, const char *) throw();
extern s32 func_0049C5CC(void *, const void *) throw();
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
    static void *operator new(size_t n) { return func_0041B800(n); }
    Param(const Name &n) { func_0049C5CC(this, &n); }
};

struct FloatParam : Param {
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4C[4];
    FloatParam(const Name &n, f32 *t, f32 step, f32 max, f32 def) : Param(n) {
        vtbl = &D_006A5CA0;
        target = t;
        f3C = 0.0f;
        f40 = max;
        f44 = step;
        f48 = def;
    }
};

struct BoolParam : Param {
    s8 f3C;
    s8 f3D;
    s8 f3E;
    s8 f3F;
    BoolParam(const Name &n, s8 *t, s8 def) : Param(n) {
        vtbl = &D_006A5CD8;
        target = t;
        f3C = 0;
        f3D = 1;
        f3E = 1;
        f3F = def;
    }
};

struct Obj {
    void *vtbl;
    s32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    s8 f14;
    s8 f15;
    s8 f16;
    s8 f17;
};


extern "C" void func_0015E224(Obj *self) {
    Name n0, n1, n2, n3, n4, n5, n6;
    FloatParam *fp;
    BoolParam *bp;

    func_0016612C(self);
    self->vtbl = &D_006A5C90;
    func_0015E884(self);

    fp = new FloatParam(mk(n0, "BgColorR"), &self->f08, 0.003921568394f, 1.0f, 0.5f);
    self->f08 = 0.5f;
    func_001662E0(self, fp);
    fp = new FloatParam(mk(n1, "BgColorG"), &self->f0C, 0.003921568394f, 1.0f, 0.5f);
    self->f0C = 0.5f;
    func_001662E0(self, fp);
    fp = new FloatParam(mk(n2, "BgColorB"), &self->f10, 0.003921568394f, 1.0f, 0.5f);
    self->f10 = 0.5f;
    func_001662E0(self, fp);

    bp = new BoolParam(mk(n3, "DispBG"), &self->f14, 1);
    self->f14 = 1;
    func_001662E0(self, bp);
    bp = new BoolParam(mk(n4, "DispGrid"), &self->f15, 1);
    self->f15 = 1;
    func_001662E0(self, bp);
    bp = new BoolParam(mk(n5, "DispCenter"), &self->f16, 1);
    self->f16 = 1;
    func_001662E0(self, bp);
    bp = new BoolParam(mk(n6, "DispBound"), &self->f17, 0);
    self->f17 = 0;
    func_001662E0(self, bp);
}
