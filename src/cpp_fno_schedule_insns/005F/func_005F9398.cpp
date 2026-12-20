/* Clears the "used" flag of a table of five names and sets it again if any name differs from the empty name.
   matching device: -fno-schedule-insns keeps the name load ahead of the empty name's stores, as in retail. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: 128-bit equality as builtin pceqw and ppach with the nor/sltiu tail in asm (the compiler has no
   128-bit compare). */
static inline int Same(u128 a, u128 b) {
    v4si c = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    __int128_t w = (__int128_t)__builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)(__int128_t)c);
    u64 lo = w;
    int result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(lo));
    return result;
}
/* matching device: the same compare, with a t6 clobber that keeps the clearing of the combined result (in t6)
   after the first compare, where retail has it (in the branch delay slot). */
static inline int SameFirst(u128 a, u128 b) {
    v4si c = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    __int128_t w = (__int128_t)__builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)(__int128_t)c);
    u64 lo = w;
    int result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(lo) : "t6");
    return result;
}
struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
    static bool equals(u128 x, const u128 &y, const Name &v) {
        int first = SameFirst(x, v.a);
        bool r = false;
        if (first) r = Same(y, v.b);
        return r;
    }
    bool active() const {
        u128 first = a;
        Name zero;
        return !equals(first, b, zero);
    }
};

struct Table { u8 used; Name names[5]; };

extern "C" void func_005F9398(Table *t)
{
    t->used = false;
    if (t->names[0].active()) t->used = true;
    if (t->names[1].active()) t->used = true;
    if (t->names[2].active()) t->used = true;
    if (t->names[3].active()) t->used = true;
    if (t->names[4].active()) t->used = true;
}
