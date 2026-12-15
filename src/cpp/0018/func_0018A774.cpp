#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppach/nor/sltiu asm tail of the 128-bit compare (pceqw result to bool), as retail */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Obj_18A774 {
    Name *name;
};
struct Entry_18A774 {
    Obj_18A774 *obj;
    s32 value;
};
struct Table_18A774 {
    s32 p0;
    s32 count;
    Entry_18A774 *entries;
};

extern "C" Table_18A774 D_0063DD10;

extern "C" Obj_18A774 *func_0018A774(const Name *key, s32 *out)
{
    s32 i;
    for (i = 0; i < D_0063DD10.count; i++) {
        Obj_18A774 *o = D_0063DD10.entries[i].obj;
        if (*o->name == *key) {
            *out = D_0063DD10.entries[i].value;
            return o;
        }
    }
    *out = 0;
    return 0;
}
