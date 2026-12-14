// Constructor of a particle history description (vtable D_006A6118): registers "PtColor2", "PtHistory",
// "PtHistStep", "PtHistDiv", "PtMoveWhole" and "PtDirectional". Retail keeps both constructor copies: the
// base-object one (C2) at 0x0016ACB4 and the complete-object one (C1) at 0x0016AF48.
// Needed for the match: the ranged byte parameter takes its target before its name and binds it after the range
// fields (this decides the saved registers of the name temporaries); the two on/off parameters are a second
// class that takes the name first; all registrations form one comma expression.
#include "common.h"
typedef unsigned int size_t;

struct Name {
    u128 a, b;
    Name() {}
    Name(const char *s) throw();
};

extern "C" {
extern char D_006A5CD8[];
extern void func_0049C5CC(void *, const void *) throw();
extern void func_0049DBEC(void *, const void *, void *) throw();
extern void func_001662E0(void *, void *) throw();
}
extern "C" void *func_0041B800(size_t) throw();

struct Param {
    void *vtbl;
    u8 pad04[0x34];
    void *target;
    static void *operator new(size_t n, int) { return func_0041B800(n); }
    Param(const Name &n) { func_0049C5CC(this, &n); }
};

struct ByteParam : Param {
    s8 f3C;
    s8 f3D;
    s8 f3E;
    s8 f3F;
    ByteParam(s8 *t, const Name &n, const s8 min, const s8 max, const s8 def) : Param(n) {
        vtbl = D_006A5CD8;
        f3C = min;
        f3D = max;
        f3E = 1;
        f3F = def;
        target = t;
        *t = def;
    }
};

struct BoolParam : Param {
    s8 f3C;
    s8 f3D;
    s8 f3E;
    s8 f3F;
    BoolParam(const Name &n, s8 *t, const s8 def) : Param(n) {
        vtbl = D_006A5CD8;
        target = t;
        f3C = 0;
        f3D = 1;
        f3E = 1;
        f3F = def;
        *t = def;
    }
};

struct ColorParam {
    u8 pad[0xA40];
    static void *operator new(size_t n, int) { return func_0041B800(n); }
    ColorParam(const Name &n, void *t) {
        func_0049DBEC(this, &n, t);
    }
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

struct C_006A6110 : B_001661EC {
    C_006A6110() throw();
    virtual void key();
    virtual ~C_006A6110() throw();
    ElemSet color2;
    s8 history;
    s8 histStep;
    s8 histDiv;
    s8 moveWhole;
    s8 directional;
};

C_006A6110::C_006A6110() throw() : history(1), histStep(0), histDiv(1) {
    func_001662E0(this, new (0) ColorParam(Name("PtColor2"), &color2)),
    func_001662E0(this, new (0) ByteParam(&history, Name("PtHistory"), 1, 64, 1)),
    func_001662E0(this, new (0) ByteParam(&histStep, Name("PtHistStep"), 0, 99, 0)),
    func_001662E0(this, new (0) ByteParam(&histDiv, Name("PtHistDiv"), 1, 16, 1)),
    func_001662E0(this, new (0) BoolParam(Name("PtMoveWhole"), &moveWhole, 0)),
    func_001662E0(this, new (0) BoolParam(Name("PtDirectional"), &directional, 0));
}
