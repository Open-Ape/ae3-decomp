#include "common.h"
#include "m2c_ee_packed.h"

static inline s128 setW(s128 v, f32 w)
{
    /* matching device: insert the scalar as the fourth lane. */
    s128 pair = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), v);
}

typedef struct Source Source;
typedef s128 (*ReadVector)(Source *);
struct Source { ReadVector *vtable; };

void func_0031CA40(u8 *self)
{
    Source *src = *(Source **)(self + 0x8C);
    s128 position = setW(src->vtable[2](src), 1.0f);
    src = *(Source **)(self + 0x8C);
    s128 direction = setW(src->vtable[3](src), 0.0f);
    *(s128 *)(self + 0x3B0) = position;
    *(s128 *)(self + 0x3C0) = direction;
    *(s128 *)(self + 0x3D0) = direction;
    *(s128 *)(self + 0x3E0) = 0;
}
