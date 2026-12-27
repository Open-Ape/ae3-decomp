/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
#include "game/entity/BulletEntity_Cannon.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU0 constant register. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" void Matrix_construct(Matrix *);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    Matrix_construct(&m);
    v4sf w;
    /* matching device: allocate the destination overwritten by the paired moves. */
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

extern "C" s32 Model_setMatrix(void *, Matrix);

/* Takes over the new position, keeps the last one and the way between them, and moves the model there. */
extern "C" void BulletEntity_Cannon_preDraw(BulletEntity_Cannon *self)
{
    v4sf pos = self->position;
    v4sf old = self->lastPosition;
    /* matching device: hold the replacement separately from the object pointer. */
    register u128 copy asm("t7") = self->transform.position;
    v4sf delta = __builtin_mips5900_vsub(15, pos, old, old);

    u8 *model = (u8 *)self->model;

    self->position.quad = copy;
    self->lastPosition = pos;
    /* matching device: reuse t7 for the flag after loading the model. */
    register int one asm("t7") = 1;
    __asm__("" : "+r"(one) : "r"(model));
    (u8 &)self->moved = one;
    self->movement = delta;
    if (model) {
        model[0x30] = 1;
        Model_setMatrix(self->model, Translate(self->position));
    }
}
