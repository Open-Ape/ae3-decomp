#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for reciprocal square roots. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the two queries, matrix lookups and aim point stores. */
struct Name { s128 lo, hi; };
struct Matrix { Vec x, y, z, pos; };
struct Ray { u8 pad[0x2C]; u8 hit; };
struct Target;
struct VTable {
    u8 pad[12];
    s32 (*lookup)(Target *, s128, Matrix *);
};
struct Target {
    VTable *vt;
    u8 pad[0x2C];
    Vec position;
    u8 gap40[8];
    s32 kind;
};
struct Entry { Target *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };
struct Node {
    u8 pad[0x210];
    Vec position, direction;
    u8 pad230[0x30];
    Vec aim;
#ifdef VERSION_SCPS_15096
    u8 pad270[0x4EC];
#else
    u8 pad270[0x4F4];
#endif
    Target *owner;
};

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern const Name D_006FFCF0;
extern const s128 D_006FFD10, D_006FFD20;
Matrix Puppet_markMatrixByName(Node *, const Name &);
void FoundObjects_constructInSphere(List *, Vec, f32, Target *, s32);
void FoundObjects_constructInCapsule(List *, Vec, Vec, f32, Target *, s32);
void EntityHitList_destruct(List *);
void Matrix_construct(Matrix *);
void LineHit_constructAnyRadius(Ray *, Vec, Vec, f32, Target *, s32, s32);
f32 Vector_dot(Vec, Vec);
f32 fastCos(f32);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    Vec d = products(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return scale(v, inv);
}

static inline Vec unitTo(Vec v)
{
    /* matching device: use vf4 for the second search, keeping the candidate position live. */
    register Vec d asm("vf4") = products(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return scale(v, inv);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the packed low lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 height(Vec v)
{
    return low((Vec)m2c_ee_prot3w((s128)v));
}

static inline Vec point(Vec v)
{
    /* matching device: interleave the new W with the original Z. */
    s128 t = m2c_ee_ppacw_bits(1.0f, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

template<bool stage>
static inline Vec vertical(f32 y)
{
    /* matching device: pack XY and ZW before merging the offset. */
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    /* matching device: defer the matrix key loads during the initial query. */
    if (stage)
        asm("" : "+r"(zw) : : "memory");
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline Vec raised(Vec pos, Vec displacement)
{
    /* matching device: add into the displacement register before setting W. */
    register Vec delta asm("vf2") = displacement;
    asm("vadd.xyzw %0,%1,%0" : "+j"(delta) : "j"(pos));
    return delta;
}

static inline bool less(f32 a, f32 b) { return a < b; }

/* Finds the target the player aims at without the help of the user, or a point straight ahead; called every frame. */
extern "C" void MGSPlayerBody_findAimPoint(void *, Node *node)
{
    Matrix m;
    Name key;
    List line;
    Ray ray;
    bool found = false;
    Vec base = add(node->position, vertical<true>(5.0f));
    Vec start = base;
    /* matching device: keep a packed copy of the start across the matrix lookup. */
    asm("" : "+r"(start) : "r"(node) : "t5");
    Vec end = add(base, scale(node->direction, 100.0f));
    key = D_006FFCF0;
    new (&m) Matrix(Puppet_markMatrixByName(node, key));
    Vec aim = add(m.pos, scale(node->direction, 110.0f));
    Vec delta = sub(aim, base);
    f32 best = __builtin_sqrtf(Vector_dot(delta, delta));
    FoundObjects_constructInCapsule(&line, start, end, 5.0f, node->owner, 4);

    s32 count = line.count;
    for (s32 i = 0; i < count; ++i) {
        Target *t = line.items[i].target;
        Matrix_construct(&m);
        if (t == node->owner || !(u8)t->vt->lookup(t, D_006FFD10, &m))
            continue;
        /* matching device: reserve vf1 for the facing vector during normalization. */
        register Vec facing asm("vf1") = node->direction;
        Vec d = sub(m.pos, start);
        f32 alignment = low(products(facing, normalized(d)));
        if (less(alignment, fastCos(1.04719746f)))
            continue;
        f32 distance = __builtin_sqrtf(low(products(d, d)));
        if (best < distance)
            continue;
        LineHit_constructAnyRadius(&ray, start, m.pos, 0.0f, node->owner, 0, 0);
        if (ray.hit)
            continue;
        best = distance;
        aim = m.pos;
        if (t->kind == 3) {
            /* matching device: extract the two heights in separate registers. */
            register f32 a asm("$f0") = height(aim);
            register f32 b asm("t4") = height(t->position);
            /* matching device: transfer both heights before loading the threshold. */
            asm("" : "+f"(a), "+f"(b));
            f32 y = a - b;
            if (y <= 6.5f)
                y = 2.0f;
            else
                y = 8.0f;
            aim = raised(t->position, vertical<false>(y));
            aim = point(aim);
        }
        found = true;
    }
    node->aim = aim;

    if (!found) {
        List nearby;
        best = 0.0f;
        FoundObjects_constructInSphere(&nearby, start, 115.0f, node->owner, 4);
        count = nearby.count;
        for (s32 i = 0; i < count; ++i) {
            Target *t = nearby.items[i].target;
            Matrix_construct(&m);
            if (t == node->owner || !(u8)t->vt->lookup(t, D_006FFD20, &m))
                continue;
            Vec facing = node->direction;
            Vec d = sub(m.pos, start);
            Vec u = unitTo(d);
            Vec dot = products(facing, u);
            /* matching device: keep both vectors live through the dot product. */
            asm("" : "+j"(dot) : "j"(d), "j"(m.pos));
            f32 alignment = low(dot);
            if (alignment < best)
                continue;
            LineHit_constructAnyRadius(&ray, start, m.pos, 0.0f, node->owner, 0, 0);
            if (ray.hit)
                continue;
            best = alignment;
            aim = m.pos;
            if (t->kind == 3) {
                const Vec pos = t->position;
                /* matching device: rotate the aim height after the target position load. */
                s128 r;
                asm("prot3w %0,%1" : "=r"(r) : "r"(aim) : "t4");
                f32 a = low((Vec)r);
                f32 y = height(pos);
                y = a - y;
                if (y < 6.5f)
                    y = 2.0f;
                else
                    y = 8.0f;
                /* matching device: pack the high pair first for this branch. */
                aim = raised(pos, (Vec)m2c_ee_vec4_bits(0, y, 0, 0));
                aim = point(aim);
            }
        }
        node->aim = aim;
        EntityHitList_destruct(&nearby);
    }
    EntityHitList_destruct(&line);
}
