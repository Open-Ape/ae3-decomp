#include "common.h"

// Constructor kept twice by retail: base-object copy (C2) at 0x00160754, complete-object copy (C1) at 0x00160918.
typedef unsigned int size_t;

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &n) : a(n.a), b(n.b) {}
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
extern void func_001662E0(void *, s32) throw();
extern void func_0016612C(void *) throw();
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
    ByteParam(Name n, s8 *t, const s8 min, const s8 max, const s8 def) : Param(n) {
        vtbl = D_006A5CD8;
        target = t;
        f3C = min;
        f3D = max;
        f3E = 1;
        f3F = def;
        *t = def;
    }
};


extern char D_006A5DE8[];
struct Base {
    void *table;
    int pad;
    Base() { func_0016612C(this); }
};
struct B_00160754 : Base {
    f32 birthTime, life;
    struct Flag { s8 v; Flag() : v(0) {} } mask;
    B_00160754();
};

B_00160754::B_00160754()
{
    table = D_006A5DE8;
    f32 frame = D_0063D55C;
    f32 lifespan;
    func_001662E0(this, (s32)new (0) FloatParam(Name("BirthTime"), &birthTime, 0, frame * 999.0f, frame, 0)),
    lifespan = frame * 60.0f,
    func_001662E0(this, (s32)new (0) FloatParam(Name("Life"), &life, 0, frame * 999.0f, frame, lifespan)),
    func_001662E0(this, (s32)new (0) ByteParam(Name("Mask"), &mask.v, 0, 1, 0));
}
