#include "common.h"

struct Small_0025EFDC {
    s32 a, b, c;
    Small_0025EFDC() : a(0), b(0), c(0) {}
};

struct Big_0025EFDC {
    u8 pad[0x24];
    u8 grid[0x10];
    Small_0025EFDC *small;
};

extern "C" void func_0050ECB0(Big_0025EFDC *p, s32 n);
extern "C" void func_0036F150(void *p, s32 w, s32 h, s32 f) throw();

struct Scope_0025EFDC {
    Scope_0025EFDC() {}
    Scope_0025EFDC(const Scope_0025EFDC &) {}
    ~Scope_0025EFDC() {}
};

static inline void InitGrid(void *p, s32 w, s32 h, s32 f, const Scope_0025EFDC & = Scope_0025EFDC())
{
    func_0036F150(p, w, h, f);
}

extern "C" void func_0025EFDC(Big_0025EFDC **out)
{
    Big_0025EFDC *o = (Big_0025EFDC *)operator new(0x38);

    func_0050ECB0(o, 0x200);
    InitGrid(o->grid, 0x40, 0x40, 0);
    Small_0025EFDC *s = new Small_0025EFDC;
    *out = o;
    o->small = s;
}
