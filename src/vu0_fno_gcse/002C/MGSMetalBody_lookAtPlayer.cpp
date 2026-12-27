/* matching device: -fno-gcse repeats the displacement for the distance call. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "m2c_ee_packed.h"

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
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline float lane(v4sf v)
{
    float f;
    /* matching device: isolate the low word of a vector. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline float dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return lane(d);
}

/* The node lookup averages two translations, then uses the distance to
 * choose one of three ranges for the direction update. */
struct List { const char *names[2]; };
struct Name { u128 a, b; Name(const char *); };
struct Matrix { v4si x, y, z; v4sf pos; };
struct Registry {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual s32 getMatrix(u128, Matrix *);
};
struct Object {
    u8 pad[0x10];
    v4sf reference;
    u8 gap[0x90];
    v4sf origin, axis;
    u8 tail[0x134];
    void *model;
    u8 more[0x28];
    f32 length;
    u8 gap234[0x40];
    s32 range;
};

extern "C" {
extern const List D_006FAC58;
extern u128 D_006FAC60;
Registry *getPlayer();
void Matrix_construct(Matrix *);
void *Model_getMarks(void *);
s32 LocatorSet_getMatrixByName(void *, const Name &, Matrix *);
f32 Vector_dot(v4sf, v4sf);
}

static inline v4si blend(v4sf from, v4sf to)
{
    v4sf add = __builtin_mips5900_vmulf(15, to, 0.05f, to);
    v4sf sum = __builtin_mips5900_vmulf(15, from, 0.95f, from);
    sum = __builtin_mips5900_vadd(15, sum, add, sum);
    return SetW((v4si)sum, 0.0f);
}

/* Lets the eyes of the robot follow the player slowly and measures whether he is near, middle or far (160 and 240
 * units), once per frame. */
/* matching device: the origin store and the registry table do not alias. */
extern "C" void MGSMetalBody_lookAtPlayer(Object *__restrict o)
{
    Registry *registry = getPlayer();
    Matrix target;
    Matrix_construct(&target);
    o->origin = (v4sf)m2c_ee_vec4_bits(0, 0, 0, 0);
    for (int i = 0; i < 2; ++i) {
        List list = D_006FAC58;
        Matrix m;
        Matrix_construct(&m);
        Name key(list.names[i]);
        void *model = Model_getMarks(o->model);
        Matrix pose;
        Matrix_construct(&pose);
        LocatorSet_getMatrixByName(model, key, &pose);
        m.x = pose.x;
        m.y = pose.y;
        m.z = pose.z;
        m.pos = pose.pos;
        o->origin = __builtin_mips5900_vadd(15, o->origin, pose.pos, pose.pos);
    }
    o->origin = __builtin_mips5900_vmulf(15, o->origin, 0.5f, o->origin);
    registry->getMatrix(D_006FAC60, &target);
    v4sf dir = normalized(__builtin_mips5900_vsub(15, target.pos, o->origin, target.pos));
    v4si next;
    if (dot(dir, o->reference) > 0.17364f) {
        /* matching device: reuse the displacement register for the axis. */
        register v4sf axis asm("vf2") = o->axis;
        next = blend(axis, dir);
        v4sf delta = __builtin_mips5900_vsub(15, target.pos, o->origin, target.pos);
        o->length = __builtin_sqrtf(Vector_dot(delta, delta));
    } else {
        next = blend(o->axis, o->reference);
        o->length = 100.0f;
    }
    o->axis = normalized((v4sf)next);
    if (o->length < 160.0f)
        o->range = 0;
    else
        o->range = o->length < 240.0f ? 1 : 2;
}
