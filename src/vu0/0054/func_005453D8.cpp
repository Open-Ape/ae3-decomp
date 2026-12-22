/* Moves the player to the point that the current handler computes from their position. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register Vec unit asm("vf0");

struct Matrix;
extern "C" void func_00441F40(Matrix *);

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};

struct Component {
    virtual void move(const Matrix &m, s32 mode);
    virtual void unk4();
    virtual Component *find(u128 name);
    virtual s32 matrix(u128 name, Matrix *out);
};

/* The kind selects a handler; the parameter is passed on to it. */
struct Trigger {
    u8 pad[0xB0];
    s32 kind, unkB4;
    s32 parameter;
};

extern "C" {
extern const u128 D_006F9B50, D_006F9B60;
typedef s32 (*Handler)(u128 *, s32, u128);
extern Handler D_006939F8[];
Component *func_00221644();
s32 func_0054558C(Trigger *);
}

static inline Matrix Translate(Vec t)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    /* matching device: the rows are held as quadwords, which orders the row stores as in the game. */
    u128 r3 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((Pair)r3, zero);
    u128 r0 = (u128)__builtin_mips5900_prot3w((Words)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((Words)r0);
    m.w = (u128)w;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

extern "C" void func_005453D8(Trigger *self)
{
    if (func_0054558C(self)) {
        Matrix place;
        Component *player = func_00221644();
        player->matrix(D_006F9B50, &place);
        u128 point;
        Handler handler = D_006939F8[self->kind];
        if (handler(&point, self->parameter, place.w)) {
            player->find(D_006F9B60)->move(Translate((Vec)point), 3);
        }
    }
}
