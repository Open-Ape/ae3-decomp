#include "common.h"

/* Fields inferred from the quadword, float and byte copies. */
struct Pair {
    u128 a;
    u128 b;
};

struct Sub {
    void *vtable;
    u8 pad04[4];
    f32 x;
    f32 y;
    u8 kind;
    s8 c0;
    s8 c1;
    s8 c2;
};

struct Obj {
    void *vtable;
    u8 pad04[0xC];
    Pair p;
    Sub sub;
    u8 pad44[4];
    s32 w48;
    s32 w4C;

    /* matching device: inline the copy and limit the pending list to seven entries. */
    __attribute__((always_inline)) Obj &operator=(const Obj &o) {
        if (this != &o) {
            p = o.p;
            w48 = o.w48;
            w4C = o.w4C;
            /* matching device: finish both word stores before reading the subobject. */
            asm("" : : "m"(w4C) : "memory");

            f32 x = o.sub.x, y = o.sub.y;
            u8 type = o.sub.kind;
            /* matching device: finish the float and kind loads before reading the three bytes. */
            asm("" : : "f"(x), "f"(y), "r"(type) : "memory");
            /* matching device: bind the three byte copies to t1 through t3. */
            register s32 g asm("t2") = o.sub.c1;
            register s32 b asm("t3") = o.sub.c2;
            register s32 r asm("t1") = o.sub.c0;
            sub.c1 = g;
            sub.c2 = b;
            sub.c0 = r;
            sub.x = x;
            sub.y = y;
            /* matching device: store the kind after both floats. */
            asm("sb %1,%0" : "=m"(sub.kind) : "r"(type), "m"(sub.x), "m"(sub.y));
        }
        return *this;
    }
};

extern "C" {
extern u8 D_006A5DC0[];
extern u8 D_006CDF18[];
void Octaword_fromText(void *, void *);
void func_00160918(void *);

void func_0049FAC0(Obj *self, const Obj *src) {
    /* matching device: hold the source in s1 across both initializers. */
    register const Obj *other asm("s1") = src;
    self->vtable = D_006A5DC0;
    Octaword_fromText(&self->p, D_006CDF18);
    func_00160918(&self->sub);
    *self = *other;
}
}
