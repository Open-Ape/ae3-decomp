#include "common.h"

/* The virtual slot selects a service by a 128-bit identifier. The two queries share their output. */
struct Name { u128 lo, hi; };
struct Self {
    void *(**vt)(Self *, s128);
    void *get(s128 id) { return vt[2](this, id); }
};

extern "C" {
extern const s128 D_00718220, D_00718230;
extern const char D_00718240[], D_00718248[];
void func_0037580C(void *);
void func_0035AB88(Name *, const char *);
s32 func_0037E28C(void *, const Name &, Name *);
void func_00375730(void *, Name *, bool);

void func_005D8974(Self *self)
{
    Name result, first, second;
    s128 target = D_00718220;
    func_0037580C(self->get(target));
    s128 source = D_00718230;
    /* matching device: hold the first query receiver in s1 during name construction. */
    register void *service asm("s1") = self->get(source);
    __asm__("" : "+r"(service));
    func_0035AB88(&first, D_00718240);
    if (func_0037E28C(service, first, &result)) {
        func_00375730(self->get(target), &result, 0);
    } else {
        /* matching device: reuse s0 after the final source lookup. */
        register void *other asm("s0") = self->get(source);
        __asm__("" : "+r"(other));
        func_0035AB88(&second, D_00718248);
        if (func_0037E28C(other, second, &result))
            func_00375730(self->get(target), &result, 1);
    }
}
}
