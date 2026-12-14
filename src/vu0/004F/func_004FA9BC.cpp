#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));



typedef short v8hi __attribute__((vector_size(16)));

static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    s64 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(p));
    return r;
}

struct Block { s128 data[0x240 / 16]; };
struct Result { int id; Block *data; };
struct Owner {
    u8 pad[0x350];
    Block *current, *copy;
    Result result;
};
extern "C" v4si D_006E9C10;
extern "C" void func_004FC11C(Block *) throw();

extern "C" Result *func_004FA9BC(Owner *self, v4si key)
{
    if (!Eq128(key, D_006E9C10))
        return 0;
    if (!self->copy) {
        Block *p = new Block;
        func_004FC11C(p);
        self->copy = p;
        *p = *self->current;
        self->result.id = 6;
        self->current = self->copy;
        self->result.data = self->copy;
    }
    return &self->result;
}
