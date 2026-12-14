// func_0033BE88 and func_0033BFB8: constructor of the class whose vtable is at 0x006B3328 (base-object and
// complete-object copies): creates its state object, loads it when a name is given, then its controller and
// listener. (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"
typedef unsigned int size_t;
typedef int v4si __attribute__((vector_size(16)));

void *operator new(size_t);

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    bool IsZero() const { return Eq128(a, (v4si)(__int128_t)0) && Eq128(b, (v4si)(__int128_t)0); }
};

struct C_006B3328;
struct Listener;

struct B_0033A08C {
    u8 pad00[0x30];
    Listener *listener;
    B_0033A08C() throw();
};

struct B_0033BC08 {
    u8 pad00[0x30];
    B_0033BC08(B_0033A08C *state) throw();
};

extern "C" {
extern char D_006B3320[];
extern void func_0033A270(B_0033A08C *, const Name *, const Name *, s32) throw();
}

struct Listener {
    void *vtbl;
    C_006B3328 *owner;
    Listener(C_006B3328 *o) : vtbl(D_006B3320), owner(o) {}
};

struct Slot {
    s32 f00;
    s32 f04;
    u8 pad08[0xC];
    void Clear() { f00 = 0; f04 = 0; }
};

struct C_006B3328 {
    B_0033A08C *state;
    s32 f08;
    B_0033BC08 *controller;
    Listener *listener;
    bool f14;
    u8 pad15[0x1B];
    Slot slots[3];
    C_006B3328(const Name &a, const Name &b, s32 c);
    virtual void key();
};

C_006B3328::C_006B3328(const Name &a, const Name &b, s32 c)
{
    state = new B_0033A08C;
    f08 = 0;
    f14 = false;
    if (!a.IsZero()) {
        func_0033A270(state, &a, &b, c);
    }
    controller = new B_0033BC08(state);
    for (s32 i = 0; i < 3; i++) {
        slots[i].Clear();
    }
    listener = new Listener(this);
    state->listener = listener;
}
