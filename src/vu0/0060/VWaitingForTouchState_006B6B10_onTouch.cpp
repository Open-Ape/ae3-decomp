/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU zero and one lanes from vf0. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" void func_00441F40(Matrix *);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
    /* matching device: reserve a VU destination overwritten by the two masked moves. */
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

/* Field offsets inferred from the virtual call and four matrix stores. */
struct Block { u128 rows[4]; };
typedef void (*Method)(void *, int);
struct Owner {
    u8 pad[0x284];
    Method *vt;
    u8 gap[0x18];
    Block mat;
};
struct VWaitingForTouchState_006B6B10 {
    u8 pad[0x14];
    Owner *owner;
    u8 gap[0x2C];
    u8 active;
};
extern "C" {
extern Owner *D_006999F0;
s32 func_0037A8AC(void *);
void *_Znwj(u32);
void VBindingState_construct(void *, s32, u128, Owner *);
void func_003781D0(VWaitingForTouchState_006B6B10 *, void *);

void VWaitingForTouchState_006B6B10_onTouch(VWaitingForTouchState_006B6B10 *self, void *arg, s32 input, u128 position)
{
    s32 id = input;
    if (func_0037A8AC(arg) && !D_006999F0) {
        Owner *owner = self->owner;
        void *slot = &owner->vt;
        Method *vt = owner->vt;
        self->active = 1;
        id -= 100;
        vt[0](slot, 1);
        Owner *target = self->owner;
        Matrix m = Translate(position);

        target->mat.rows[0] = (u128)m.x;
        target->mat.rows[1] = (u128)m.y;
        target->mat.rows[2] = (u128)m.z;
        target->mat.rows[3] = (u128)m.w;
        void *child = _Znwj(0xA0);
        VBindingState_construct(child, id, position, self->owner);
        func_003781D0(self, child);
        D_006999F0 = self->owner;
    }
}
}
