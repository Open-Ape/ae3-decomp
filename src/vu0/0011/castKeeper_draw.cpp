/* Draws a marker at each active model of the five slots. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register Vec unit asm("vf0");

struct Matrix;
extern "C" void Matrix_construct(Matrix *);

struct Matrix {
    u128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};

struct Model { u8 pad[0x40]; Vec position; };
struct Slot { u8 pad[0xC]; Model *model; };

extern "C" {
void Puppet_draw(Model *);
s32 Puppet_isShown(Model *);
void shadow_addAt(const Matrix &, f32, f32);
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

extern "C" void castKeeper_draw(Slot *slots)
{
    for (s32 i = 0; i < 5; i++) {
        if (slots[i].model) {
            Puppet_draw(slots[i].model);
            if (Puppet_isShown(slots[i].model)) {
                Matrix m;
                m = Translate(slots[i].model->position);
                shadow_addAt(m, 4.0f, 0.6f);
            }
        }
    }
}
