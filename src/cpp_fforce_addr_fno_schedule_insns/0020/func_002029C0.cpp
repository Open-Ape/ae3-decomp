/* matching device: -fforce-addr -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: nor/sltiu tail of the 128-bit compare */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    v4si a, b;
    Name() { a = (v4si)(__int128_t)0; b = (v4si)(__int128_t)0; }
    Name(const Name &o) : a(o.a), b(o.b) {}
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Rec202 {
    u8 pad[0x20];
    Name name;
};

extern "C" {
extern Name D_006DDFF0;
void *func_00290F68(s32 id);
}

/* Name of record id, or the empty name when the record carries the null name. */
extern "C" Name func_002029C0(s32 id)
{
    Rec202 *r = (Rec202 *)func_00290F68(id);
    Name null(D_006DDFF0);
    if (r->name == null) {
        return Name();
    }
    return r->name;
}
