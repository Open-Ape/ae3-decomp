/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

/* Layouts inferred from this update. */
struct Matrix {
    Pair x, y, z;
    Vec pos;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; pos = m.pos; }
};
struct Model {
    u8 pad[0x30];
    u8 visible;
    u8 pad31[0xFC - 0x31];
    void *skeleton;
};
struct Grid {
    Model **items;
    u8 pad4[4];
    s32 rows, columns;
    u8 pad10[0x10];
    Vec origin, rowStep, columnStep;
};

extern "C" {
void Animator_setFirstTime(void *, f32);
void Matrix_construct(Matrix *);
s32 Model_setMatrix(Model *, const Matrix *);
}

static inline Matrix Identity()
{
    Matrix m;
    Matrix_construct(&m);
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.pos = (Vec)r3;
    m.x = (Pair)r0;
    m.y = r1;
    m.z = (Pair)r2;
    return Matrix(m);
}

static inline Vec WithW(Vec v, f32 w)
{
    Words zw;
    /* matching device: insert W next to the unchanged Z lane. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

/* Lays the models out on a rows x columns grid and makes them visible. */
extern "C" void enemy_MonkeyRobotFloorGrid_placeModels(Grid *self, const Vec *offset)
{
    if (self->items) {
        s32 k = 0;
        Vec row = self->origin;
        for (s32 i = 0; i < self->rows; ++i) {
            for (s32 j = 0; j < self->columns; ++j) {
                Model *item = self->items[k++];
                Animator_setFirstTime(item->skeleton, 0.0f);
                Matrix m = Identity();
                m.pos = WithW(add(add(row, scale(self->columnStep, j)), *offset), 1.0f);
                Model_setMatrix(item, &m);
                item->visible = true;
            }
            row = add(row, self->rowStep);
        }
    }
}
