/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() throw();
};

struct Node {
    void (**vt)(Node *, const Matrix &, s32);
};

struct Target {
    Node *(**vt)(Target *, u128);
};

struct Actor {
    u8 pad[0x60];
    u128 key;
};

extern "C" {
extern const u128 D_006FCFA0;
Target *func_00221644() throw();
s32 func_002D2D8C(u128 *, u128) throw();
}

/* An identity rotation and a position. */
static inline Matrix Translate(u128 t)
{
    Matrix m;
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.w = (u128)w;
    m.x = (u128)r0;
    m.y = (u128)r1;
    m.z = (u128)r2;
    return Matrix(m);
}

/* Moves the named part of the player to the point looked up for the actor. */
extern "C" void func_0054F224(Actor *self)
{
    u128 point;
    if (func_002D2D8C(&point, self->key)) {
        Target *target = func_00221644();
        Node *node = target->vt[2](target, D_006FCFA0);
        node->vt[0](node, Translate(point), 3);
    }
}
