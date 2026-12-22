/* Pushes the player to a point: the body receives the difference as a translation. */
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
    u8 pad[0x2C];
    Vec position;
};

extern "C" {
extern const u128 D_006B98F0;
Component *func_00221644();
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

extern "C" void func_00105FD4(u128 point)
{
    Component *player = func_00221644();
    /* the last operand only fills the unused lanes; all four are written */
    Vec delta;
    delta = __builtin_mips5900_vsub(15, (Vec)point, player->position, delta);
    const Matrix &m = Translate(delta);
    player->find(D_006B98F0)->move(m, 1);
}
