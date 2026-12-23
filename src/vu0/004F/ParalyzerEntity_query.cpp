#include "game/entity/ParalyzerEntity.h"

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

/* matching device: the record is copied as quadwords. */
struct Block { s128 data[0x1A0 / 16]; };
extern "C" v4si D_006E9C10;
extern "C" void func_004FC114(ParalyzerEntityParams *) throw();

extern "C" ParalyzerEntityLink *ParalyzerEntity_query(ParalyzerEntity *self, v4si key)
{
    if (!Eq128(key, D_006E9C10))
        return 0;
    if (!self->ownParams) {
        ParalyzerEntityParams *p = new ParalyzerEntityParams;
        func_004FC114(p);
        self->ownParams = p;
        *(Block *)p = *(Block *)self->params;
        self->link.shot = 5;
        self->params = self->ownParams;
        self->link.params = self->ownParams;
    }
    return &self->link;
}
