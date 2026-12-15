#include "common.h"

struct Entry {
    u8 pad[0x10];
    char name[1];
};

struct Iter {
    Entry **p;
    Iter() : p(0) {}
    Iter(Entry **q) : p(q) {}
    Entry *operator*() const { return *p; }
    Iter &operator++()
    {
        p++;
        return *this;
    }
    bool operator!=(const Iter &o) const { return p != o.p; }
};

struct Reg {
    void *L;
    u8 pad4[4];
    Entry **begin_;
    Entry **end_;
    Iter begin() { return Iter(begin_); }
    Iter end() { return Iter(end_); }
};

extern "C" {
extern Reg *D_00649680;
void lua_pushstring(void *, const char *);
void lua_pushcclosure(void *, s32 (*)(void *), s32);
void lua_settable(void *, s32);
s32 func_00255E30(void *);
}

extern "C" void func_00255E98(void *L)
{
    Iter it;
    Reg *r = D_00649680;
    r->L = L;
    for (it = r->begin(); it != r->end(); ++it) {
        lua_pushstring(r->L, (*it)->name);
        lua_pushstring(r->L, (*it)->name);
        lua_pushcclosure(r->L, func_00255E30, 1);
        lua_settable(r->L, -10001);
    }
}
