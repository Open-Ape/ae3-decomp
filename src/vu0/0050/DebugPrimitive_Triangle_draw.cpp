/* Draws a closed strip of three point and colour pairs, with or without a matrix. */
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

/* matching device: a separate type for the drawn copy, so it does not share a stack slot with the temporary matrix. */
struct View {
    u128 x, y, z, w;
    View(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Triangle {
    u8 pad[0x10];
    struct { u128 point, color; } corner[3];
    s32 kind;
};

extern "C" {
extern void *D_00649300;
u64 *dmaPacket_addColoredLineStrip(u64 *, void *, const Matrix *, s32, void *, u128 *, u128 *, u8 *);
u64 *debugDraw_drawTriangleStrip(u64 *, void *, const View *, s32, s32, u128 *, u128 *, s32);
}

static inline Matrix Identity()
{
    Matrix m;
    Pair zero = (Pair)(__int128_t)0;
    /* matching device: the rows are held as quadwords, which orders the row stores as in the game. */
    u128 r3 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((Pair)r3, zero);
    u128 r0 = (u128)__builtin_mips5900_prot3w((Words)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((Words)r0);
    m.w = r3;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

extern "C" u64 *DebugPrimitive_Triangle_draw(Triangle *self, u64 *packet)
{
    u128 points[4] = { self->corner[0].point, self->corner[1].point, self->corner[2].point, self->corner[0].point };
    u128 colors[4] = { self->corner[0].color, self->corner[1].color, self->corner[2].color, self->corner[0].color };
    /* matching device: the address is taken here, which keeps it in a saved register. */
    u128 *color = colors;
    Matrix identity = Identity();
    switch (self->kind) {
    case 1: {
        View m(identity);
        packet = debugDraw_drawTriangleStrip(packet, D_00649300, &m, 3, 0, color, points, 0);
        break;
    }
    case 0:
        packet = dmaPacket_addColoredLineStrip(packet, D_00649300, 0, 4, 0, color, points, 0);
        break;
    }
    return packet;
}
