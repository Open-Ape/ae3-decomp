#include "common.h"

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
};

extern "C" {
extern char D_006B2A60[];
s32 func_003447D4(s32) throw();
void *func_00332708(u32) throw();
void *func_003327B0(void *, s32) throw();
void func_0033BE88(void *, const Name &, const Name &, s32) throw();
void *func_0033370C(void *, s32) throw();
void *func_00333760(void *, s32) throw();
}

static inline void NameOf(Name &name, s32 o)
{
    func_003327B0(&name, (s32)func_00332708(func_003447D4(o)));
}

struct B_00332BD4 {
    void *table;
    char pad[0x6C];
    u128 first[2], second[2];
    void *data;
    s32 owner, count;
    char gap[0x24];
    s16 a, b;
    B_00332BD4(void *, s32);
};

B_00332BD4::B_00332BD4(void *p, s32 o)
{
    // Retail leaves two 32-byte slots unused below the two name results.
    struct Slot { u128 a, b; };
    Slot firstSlot, secondSlot;
    Name left, right;
    NameOf(left, o);
    NameOf(right, o);
    /* matching device: sequence memory accesses */
    __asm__ volatile ("" ::: "memory");
    func_0033BE88(this, left, right, 0);
    table = D_006B2A60;
    func_0033370C(first, o);
    func_00333760(second, o);
    data = p;
    owner = o;
    count = 0;
    a = -1;
    b = -1;
}
