#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    /* matching device: nor/sltiu all-ones test */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Entry {
    Name key;
    Name val;
};

struct Vec {
    Entry *begin;
    Entry *end;
    u32 size() const { return end - begin; }
};

struct Obj {
    u8 pad[0x4C];
    Vec *vec;
};

extern "C" bool func_00252F2C(Obj *self, const Name *key, Name *out)
{
    Vec *v = self->vec;
    u32 i = 0;
    if (v == 0) {
    fail:
        return false;
    }
loop:
    if (!(i < v->size()))
        goto fail;
    {
        Entry *e = &v->begin[i];
        i++;
        if (e->key == *key) {
            *out = e->val;
            return true;
        }
    }
    goto loop;
}
