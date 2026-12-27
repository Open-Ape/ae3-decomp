/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    /* matching device: interleave the requested W lane with Z. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

/* matching device: vf0 supplies the numerator for the inverse length. */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 lane(v4sf v)
{
    f32 f;
    /* matching device: isolate the low word of a vector. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline v4sf set_y(v4sf v, f32 y)
{
    v4si xy;
    /* matching device: replace Y and keep the X lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    v2di zw = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(zw, (v2di)xy);
}

static inline f32 dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return lane(d);
}

/* Inferred from the three node lookups and the direction updates. */
struct List { const char *names[3]; };
struct Name { u128 a, b; Name(const char *); };
struct Matrix { v4si x, y, z, pos; };
struct Object {
    u8 pad[0xB0];
    v4sf origin, axis;
    v4sf reference[3], forward[3], points[3];
    u8 tail[0xA4];
    void *model;
    u8 more[0x28];
    f32 length;
};

extern "C" {
extern const List D_006FACB0;
void Matrix_construct(Matrix *);
void *Model_getMarks(void *);
s32 LocatorSet_getMatrixByName(void *, const Name &, Matrix *);
}

/* Turns the three machine guns gradually to the player, no more than 60 degrees away from their rest direction. */
extern "C" void MGSMetalBody_aimGuns(Object *o)
{
    /* matching device: keep the scaled axis in vf2 before the node calls. */
    register v4sf offset asm("vf2");
    v4sf target;
    /* matching device: preserve the origin separately from the axis scale. */
    register v4sf origin asm("vf3") = o->origin;
    offset = __builtin_mips5900_vmulf(15, o->axis, o->length, o->axis);
    target = __builtin_mips5900_vadd(15, origin, offset, offset);
    for (int i = 0; i < 3; ++i) {
        List list = D_006FACB0;
        Matrix m;
        Matrix_construct(&m);
        Name key(list.names[i]);
        void *model = Model_getMarks(o->model);
        Matrix pose;
        Matrix_construct(&pose);
        LocatorSet_getMatrixByName(model, key, &pose);
        /* Load all rows before publishing the position and copying the matrix. */
        v4si pos = pose.pos;
        v4si x = pose.x, y = pose.y, z = pose.z;
        m.x = x;
        m.y = y;
        m.z = z;
        m.pos = pos;
        o->points[i] = (v4sf)pos;
    }

    v4sf point = set_y(target, lane((v4sf)__builtin_mips5900_prot3w((v4si)o->points[0])));
    for (int j = 0; j < 3; ++j) {
        v4sf dir = __builtin_mips5900_vsub(15, point, o->points[j], point);
        dir = normalized(dir);
        /* matching device: keep the scaled direction separate from the dot product. */
        register v4sf add asm("vf4") = __builtin_mips5900_vmulf(15, dir, 0.2f, dir);
        if (dot(o->reference[j], dir) > 0.5f) {
            v4sf sum = __builtin_mips5900_vmulf(15, o->forward[j], 0.79999995f, add);
            sum = __builtin_mips5900_vadd(15, sum, add, sum);
            o->forward[j] = normalized((v4sf)SetW((v4si)sum, 0.0f));
        }
    }
}
