/* matching device: -mvu0-use-vf1-vf31 for the vector math and -fforce-addr for the shared matrix addresses. */
#include "game/entity/RollerHandleEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Row { s128 q; };
struct Matrix { Row row[4]; };

extern "C" {
extern const char D_0071BF50[]; /* radius_ */
extern const char D_0071BF98[]; /* roller.radius_sphere */
extern void *D_00699A00;
extern Vec D_00745200[];
void func_00441F40(void *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: quadwords where the matched definition of these callees takes float vectors; same registers. */
Matrix *func_00359E74(Matrix *, s128);
f32 func_0044C39C(s128);
f32 func_0044C3A8(s128);
f32 func_0044C3B8(s128);
s128 func_0044C3DC(s128, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044C3C8(s128, f32);
f32 fastSin(f32);
f32 fastCos(f32);
const Matrix *func_0037A1CC(void *);
s32 func_00267F8C(void *, const Matrix *);
Entity *entities_find_0020B150(const Name *);
s128 func_0035A17C(const Name *);
void func_0037C384(RollerHandleEntity *);
f32 func_0037B960(const char *, f32);
f32 func_003843F8(void *, const char *);
void func_00285774(s32, s128, f32, RollerHandleEntity *, s32);
s32 func_002689F8(void *);
s32 func_00285C44(s32, RollerHandleEntity *, s32, s32);
s32 func_00268A50(void *);
s32 func_002460A0(s32, RollerHandleEntity *);
void EntityStateMachine_preDraw(void *);
}

static inline Vec scale(Vec v, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, v, s, o);
    return o;
}

static inline Vec withW(Vec v, f32 w)
{
    m2c_ee_v4si t;
    /* matching device: replace the last lane with a packed word interleave. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (Vec)__builtin_mips5900_pcpyld((m2c_ee_v2di)t, (m2c_ee_v2di)v);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec x = (Vec)m.row[0].q, y = (Vec)m.row[1].q, z = (Vec)m.row[2].q, w = (Vec)m.row[3].q;
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, w, v, 8, o);
    return o;
}

static inline s128 turn(s128 axis, f32 half)
{
    f32 s = fastSin(half);
    Vec v;
    v = __builtin_mips5900_vmulf(15, (Vec)axis, s, v);
    return func_0044C3C8((s128)v, fastCos(half));
}

static inline s128 fromEuler(s128 angles)
{
    s128 x = turn(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(angles) * 0.5f);
    s128 y = turn(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(angles) * 0.5f);
    s128 z = turn(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(angles) * 0.5f);
    return func_0044C3DC(func_0044C3DC(z, y), x);
}

static inline Matrix rotate(s128 q)
{
    Matrix m;
    func_00441F40(&m);
    return *func_00359E74(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

/* matching device: a quadword last row keeps its store after the three vector rows. */
struct Diagonal {
    Vec x, y, z;
    s128 w;
};

/* A scale matrix: the diagonal of the size and w = 1. */
static inline void scaling(Diagonal &r, Diagonal &m, f32 s)
{
    func_00441F40(&m);
    Vec size = (Vec)func_0044BD3C(s, s, s, s);
    m.x = __builtin_mips5900_vsub(14, size, size, size);
    m.y = __builtin_mips5900_vsub(13, size, size, size);
    m.z = __builtin_mips5900_vsub(11, size, size, size);
    m.w = (s128)unit;
    r.x = m.x;
    r.y = m.y;
    r.z = m.z;
    r.w = m.w;
}

static inline bool isZero(s128 v)
{
    s32 r;
    /* matching device: three single instructions, so the copies around the test can move between them. */
    __asm__("ppach %0,$0,%1" : "=r"(r) : "r"(m2c_ee_pceqw(v, 0)));
    __asm__("nor %0,$0,%0" : "+r"(r));
    __asm__("sltiu %0,%0,1" : "+r"(r));
    return r;
}

static inline bool isEmpty(const Name *name) { return isZero(name->lo) && isZero(name->hi); }

extern "C" void RollerHandleEntity_preDraw(RollerHandleEntity *self)
{
    self->position = transform(*(Matrix *)self->world, unit);
    f32 angle = self->angle;
    Matrix rotation = rotate(fromEuler(m2c_ee_vec4_bits(0.0f, angle + angle, 0.0f, 1.0f)));
    if (isEmpty(&self->parent)) {
        {
            Matrix r = *func_0037A1CC(&self->transform) * rotation;
            func_00267F8C(self->model, &r);
        }
        if (self->secondModel) {
            *(Matrix *)self->secondMatrix = *func_0037A1CC(&self->transform);
            func_00267F8C(self->secondModel, (Matrix *)self->secondMatrix);
        }
        *(Matrix *)self->world = *func_0037A1CC(&self->transform);
    } else {
        Entity *source = entities_find_0020B150(&self->parent);
        if (source) {
            Matrix m;
            func_00441F40(&m);
            s32 found = source->getMatrix(func_0035A17C(&self->parentPoint), &m);
            /* matching device: the result goes through a word and only its low byte is tested. */
            if ((u8)found) {
                Matrix r = m * rotation;
                func_00267F8C(self->model, &r);
                if (self->secondModel) {
                    func_00267F8C(self->secondModel, &m);
                    *(Matrix *)self->secondMatrix = m;
                }
                *(Matrix *)self->world = m;
            } else {
                Diagonal zero, work;
                scaling(zero, work, 0.0f);
                (*(Matrix *)self->world).row[0].q = (s128)zero.x;
                (*(Matrix *)self->world).row[1].q = (s128)zero.y;
                (*(Matrix *)self->world).row[2].q = (s128)zero.z;
                (*(Matrix *)self->world).row[3].q = zero.w;
            }
        }
    }
    self->hit = false;
    self->trigger.on = self->trigger.next;
    self->touched = false;
    func_0037C384(self);
    f32 radius = func_0037B960(D_0071BF50, 1.0f);
    for (s32 i = 0; i < 3; ++i) {
        Vec p = transform(*(Matrix *)self->secondMatrix, withW(scale(D_00745200[i], radius), 1.0f));
        func_00285774(4, (s128)p, func_003843F8(D_00699A00, D_0071BF98) * radius, self, 0);
    }
    if (self->secondModel)
        func_00285C44(func_002689F8(self->secondModel), self, -1, 0);
    if (self->model)
        func_00285C44(func_002689F8(self->model), self, -1, 0);
    func_002460A0(func_00268A50(self->model), self);
    if (self->secondModel)
        func_002460A0(func_00268A50(self->secondModel), self);
    EntityStateMachine_preDraw(self->states);
}
