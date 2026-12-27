/* matching device: enable VU0 vector operations with -mvu0-use-vf1-vf31. */
#include "game/entity/ButtonEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU0 constant register. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    union { v4sf w; v4si wBits; };
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

extern "C" void Matrix_construct(void *);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    Matrix_construct(&m);
    v4sf w;
    /* matching device: reserve a VU destination. The two moves define all lanes before use. */
    __asm__ volatile("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Matrix(m);
}

extern "C" u128 D_00716B50, D_00716B60, D_00716B70;

/* The three key paths select a stored matrix or a translation from position. */
extern "C" s32 ButtonEntity_getMatrix(ButtonEntity *self, u128 key, Matrix *out)
{
    if (sameName(key, D_00716B50)) {
        out->x = (v4si)self->motionMatrix[0].quad;
        out->y = (v4si)self->motionMatrix[1].quad;
        out->z = (v4si)self->motionMatrix[2].quad;
        out->wBits = (v4si)self->motionMatrix[3].quad;
        return 1;
    }
    if (sameName(key, D_00716B60)) {
        /* matching device: use t5 for the offset until the vector is ready. */
        register u128 offset asm("t5") = (u128)vz;
        /* matching device: materialize the default offset before the mode tests. */
        __asm__("" : "+r"(offset));
        s32 mode = (u8 &)self->settings.lever ? 1 : ((u8 &)self->settings.playerOnly ? 2 : 0);
        /* matching device: pack the Y offset from scalar words. */
        if (mode == 1)
            offset = m2c_ee_vec4_bits(0.0f, 7.0f, 0.0f, 0.0f);
        /* matching device: keep the sampled position for the matrix constructor. */
        register u128 bits asm("s0") = self->position;
        /* matching device: hold the offset in vf2 so the sum can reuse vf1. */
        register v4sf delta asm("vf2") = (v4sf)offset;
        v4sf p = (v4sf)bits;
        v4sf r = __builtin_mips5900_vadd(15, p, delta, p);
        *out = Translate((u128)r);
        return 1;
    }
    if (sameName(key, D_00716B70)) {
        *out = Translate(self->position);
        return 1;
    }
    return 0;
}
