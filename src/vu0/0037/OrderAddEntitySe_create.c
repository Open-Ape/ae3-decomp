#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the VU constant for both default vectors. */
register v4sf vf0 asm("vf0");

void *_Znwj(u32);
extern char OrderAddEntitySe_vtable[];

/* Makes the order that gives an object a sound effect, for example one that follows a turning handle. */
void *OrderAddEntitySe_create(const s128 *src)
{
    void *p = _Znwj(0xD0);

    M2C_FIELD(p, v4sf *, 0x20) = vf0;
    M2C_FIELD(p, s32 *, 0x40) = 0;
    M2C_FIELD(p, void **, 0) = OrderAddEntitySe_vtable;
    M2C_FIELD(p, v4sf *, 0x10) = vf0;
    /* matching device: finish both vector stores before copying the payload. */
    __asm__ volatile("" ::: "memory");
    M2C_FIELD(p, s32 *, 0x30) = 0;

    M2C_FIELD(p, s128 *, 0x50) = src[0];
    M2C_FIELD(p, s128 *, 0x60) = src[1];
    M2C_FIELD(p, s128 *, 0x70) = src[2];
    M2C_FIELD(p, s128 *, 0x80) = src[3];
    M2C_FIELD(p, s128 *, 0x90) = src[4];
    M2C_FIELD(p, s128 *, 0xA0) = src[5];
    M2C_FIELD(p, s128 *, 0xB0) = src[6];
    M2C_FIELD(p, s128 *, 0xC0) = src[7];
    return p;
}
