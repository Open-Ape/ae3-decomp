#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: pceqw result reduction */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

template <class _Tp>
struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    u32 size() const { return _M_finish - _M_start; }
    _Tp &operator[](u32 n) { return *(_M_start + n); }
};

struct Registry_0050C934 {
    s32 pad0;
    vector<Name *> names;
};

extern "C" s32 func_0050C934(Registry_0050C934 *self, const Name &key)
{
    u32 i = 0;
    goto test;
body:
    if (*self->names[i] == key)
        return i;
    i++;
test:
    if (i < self->names.size())
        goto body;
    return -1;
}
