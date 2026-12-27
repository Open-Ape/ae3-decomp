#include "game/entity/tmpEntity.h"

// Spawns a "tmp" object at pos: a random uniform scale in [1, 3], a random yaw in [-80, 80] degrees, and a flag from
// the random generator.

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* v with its w lane set to 1.0f (the game's helper).
   matching device: ppacw has no builtin that takes a float operand. */
static inline v4si SetW1(v4si v)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(1.0f), "r"(v));
    u = __builtin_mips5900_prot3w(u);
    return (v4si)__builtin_mips5900_pcpyld((v2di)u, (v2di)v);
}

inline void *operator new(unsigned int, void *p) { return p; }

typedef simd::Octaword Name;

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
};

extern "C" {
extern u8 gameRandom[];
extern char tmpEntity_vtable[];
Name Octaword_fromText(char *s) throw();
void Entity_construct_base(tmpEntity *, char *, s32, Name, s32) throw();
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w) throw();
f32 fastSin(f32) throw();
f32 fastCos(f32) throw();
f32 Random_float(void *, f32, f32) throw();
s32 Random_int(void *, s32, s32) throw();
void tmpEntity_create(v4si pos);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = simd_Vector_make(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[3].q = r3;
    m.r[2].q = r2;
    return Matrix(m);
}

static inline void construct(tmpEntity *self, v4si pos, f32 one)
{
    Entity_construct_base(self, "tmp", sizeof(tmpEntity), Octaword_fromText("tmp"), 4);
    *(void **)self = tmpEntity_vtable;
    new (self->matrix) Matrix;
    u128 k = simd_Vector_make(one, one, one, 0.0f);
    f32 sc = Random_float(gameRandom, one, 3.0f);
    self->scale = __builtin_mips5900_vmulf(15, F(k), sc, self->scale);
    Matrix r = RotY(Random_float(gameRandom, -1.396263242f, 1.396263242f));
    self->matrix[0].quad = r.r[0].q;
    self->matrix[1].quad = r.r[1].q;
    self->matrix[2].quad = r.r[2].q;
    self->matrix[3].quad = Q(SetW1(pos));
    self->round = Random_int(gameRandom, 0, 3) == 0;
}

void tmpEntity_create(v4si pos)
{
    f32 one = 1.0f;
    construct((tmpEntity *)operator new(sizeof(tmpEntity)), pos, one);
}
