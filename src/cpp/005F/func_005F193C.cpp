#include "m2c_ee_packed.h"

/* The four word lanes of a and b are equal. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: keep the inversion and the final zero test together. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Name {
    s128 lo, hi;
    s32 empty() const { return equal(lo, 0) && equal(hi, 0); }
    bool any() const { return !empty(); }
};
struct Actor { u8 pad[0x50]; bool called; };

extern "C" {
extern const Name D_0071A6C0, D_0071A6E0; /* genie_jar_0, genie_jar_1 */
Actor *func_0032D214();
Actor *entities_find_0020B130(const Name &);
void func_0037C384(void *);
void func_0037BF20(Name *, const Name &, const Name &);

/* Marks the actor of func_0032D214 and the actors named by the two jar settings as called. */
void func_005F193C(void *self)
{
    Name key, name, empty;
    Actor *actor = func_0032D214();
    if (actor)
        actor->called = true;
    func_0037C384(self);
    for (s32 i = 0; i < 2; i++) {
        if (i == 0)
            key = D_0071A6C0;
        else
            key = D_0071A6E0;
        empty.hi = empty.lo = 0;
        func_0037BF20(&name, key, empty);
        empty.lo = 0;
        empty.hi = 0;
        if (name.any()) {
            actor = entities_find_0020B130(name);
            if (actor)
                actor->called = true;
        }
    }
}
}
