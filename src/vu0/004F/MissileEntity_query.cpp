#include "game/entity/MissileEntity.h"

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

extern "C" v4si D_006E9C10;
extern "C" void func_004FC0F4(MissileEntityParams *) throw();

extern "C" MissileEntityLink *MissileEntity_query(MissileEntity *self, v4si key)
{
    if (!Eq128(key, D_006E9C10))
        return 0;
    if (!self->ownParams) {
        MissileEntityParams *p = new MissileEntityParams;
        func_004FC0F4(p);
        self->ownParams = p;
        *p = *self->params;
        self->link.shot = 2;
        self->params = self->ownParams;
        self->link.params = self->ownParams;
    }
    return &self->link;
}
