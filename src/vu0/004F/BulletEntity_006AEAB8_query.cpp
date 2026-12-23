#include "game/entity/BulletEntity_006AEAB8.h"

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
struct Block { s128 data[0x1D0 / 16]; };
extern "C" v4si D_006E9C10;
extern "C" void func_004FC0EC(BulletParams *) throw();

extern "C" BulletEntity_006AEAB8Link *BulletEntity_006AEAB8_query(BulletEntity_006AEAB8 *self, v4si key)
{
    if (!Eq128(key, D_006E9C10))
        return 0;
    if (!self->ownParams) {
        BulletParams *p = new BulletParams;
        func_004FC0EC(p);
        self->ownParams = p;
        *(Block *)p = *(Block *)self->params;
        self->params = self->ownParams;
        self->link.params = self->ownParams;
        self->link.shot = 0;
    }
    return &self->link;
}
