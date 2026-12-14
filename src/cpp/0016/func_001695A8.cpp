#include "common.h"

// Constructor kept twice by retail: base-object copy (C2) at 0x001695A8, complete-object copy (C1) at 0x0016984C.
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


extern char D_006A60A8[];
extern "C" void func_0049C598(void *) throw();
struct Base {
    void *table;
    u8 pad[0xC];
    Base() { func_0016612C(this); }
};
struct Color {
    u128 data[6];
    explicit Color(void *) { func_0049C598(this); }
};
struct B_001695A8 : Base {
    Color color;
    Tracker size2, height, height2;
    struct Div { s8 v; Div() : v(3) {} } divisions;
    B_001695A8();
};

B_001695A8::B_001695A8() : color(table = D_006A60A8)
{
    func_001662E0(this, (s32)new (0) ColorParam(Name("PtColor2"), &color)),
    func_001662E0(this, (s32)new (0) TrackerParam(Name("PtSize2"), &size2, 0, 100.0f, 0.01f, 1.0f)),
    func_001662E0(this, (s32)new (0) TrackerParam(Name("PtHeight"), &height, -100.0f, 100.0f, 0.1f, 0)),
    func_001662E0(this, (s32)new (0) TrackerParam(Name("PtHeight2"), &height2, -100.0f, 100.0f, 0.1f, 0)),
    func_001662E0(this, (s32)new (0) ByteParam(Name("PtDiv"), &divisions.v, 3, 32, 6));
}
