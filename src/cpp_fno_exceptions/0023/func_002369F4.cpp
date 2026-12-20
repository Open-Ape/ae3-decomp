/* matching device: use -Os -G0 -fno-exceptions to reproduce the instruction schedule. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline bool Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    u64 n = ~lo;
    /* matching device: test all packed comparisons without branching. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

/* Names are compared as two consecutive quadwords. */
struct Name {
    u128 a, b;
    Name() {}
    bool operator!=(const Name &o) const { return !(*this == o); }
    Name(const Name &o) { a = o.a; b = o.b; }
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

extern "C" {
extern Name D_006E8D70, D_006E8D90, D_006E8DB0;
void *func_00207F78(void);
struct Info { u8 pad[0x68]; const Name *current; };
void *func_00290F68(s32);
s32 *func_002716BC(void);
Name func_003714A0(s32 *, Name);
}

extern "C" bool func_002369F4(void)
{
    const Name *current = static_cast<Info *>(func_00290F68((s32)func_00207F78()))->current;
    Name key = func_003714A0(func_002716BC(), D_006E8D70);
    if (*current != key)
        return false;
    Name first, second;
    return key == (first = D_006E8D90) || key == (second = D_006E8DB0);
}
