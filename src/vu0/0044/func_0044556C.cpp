/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
// func_0044556C: turns the three models of an actor to its facing, places them at its matrix, damps the push velocity
// and plays the named effect. In state 16 it also sends an area hit around the actor. Field names are inferred.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    /* matching device: rows w and z are stored in the type of the packed operation that built them, without the
       register copy that a conversion to u128 adds. */
    Matrix(u128 x_, u128 y_, v4si z_, v2di w_)
    {
        *(v2di *)&w = w_;
        y = y_;
        *(v4si *)&z = z_;
        x = x_;
    }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Name { s128 q[2]; };

struct Model {
    u8 pad[0x80];
    u128 scale;
    u8 gap90[0xF0];
    Matrix transform;
};

/* The base object at +0x10 of the actor. */
struct Body {
    struct Methods {
        u8 pad[0x2C];
        Matrix (*matrix)(Body *);
    } *vt;
    u8 pad4[0x54];
    s32 state;
    u8 gap5C[0x84];
    Model *model;
    u8 gapE4[12];
    u128 position, facing;
};

struct Actor {
#ifdef VERSION_SCPS_15096
    Body body;
#else
    u8 pad[0x10];
    Body body;
#endif
    u8 gap120[0x50];
    u128 push;
#ifdef VERSION_SCPS_15096
    u8 gap170[0x70];
#else
    u8 gap180[0x90];
#endif
    Model *second, *third;
    u8 gap218[0x1A08];
    u128 pull;
    u8 gap1C30[0x70];
    u8 shake[4];
};

extern "C" {
extern const char D_006B9220[];
/* matching device: the definition takes the name by reference. */
void func_00108710(u128, const Name *);
/* matching device: the definition takes a void *. */
void func_0010E794(Model *);
void func_00246604(void *);
s32 func_0026CC60();
/* matching device: the definition takes a void * and an s128 *. */
void func_00276234(Model *, u128 *);
/* matching device: the definition takes the model as s32 and the vector as s128. */
void func_00276538(Model *, u128);
void func_002782D0(Model *);
/* matching device: the matrix is passed by value (a hidden pointer); the definition takes that pointer and the body as
   s32, and the vectors as s128. */
void func_0028572C(s32, u128, Matrix, u128, Body *, s32);
Name Octaword_fromText(const char *);
/* matching device: the definition takes a void *. */
void func_00441F40(Matrix *);
}

/* matching device: pack the scalar lanes without a memory round trip. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di w;
    /* matching device: an empty tied copy raises the allocation priority of w. */
    asm("" : "=r"(w) : "0"(last));
    u128 y = (u128)__builtin_mips5900_pcpyud(w, zero);
    v4si first = __builtin_mips5900_prot3w((v4si)y);
    u128 x = (u128)first;
    v4si middle = __builtin_mips5900_prot3w(first);
    v4si z;
    /* matching device: an empty tied copy keeps the z stores after those of y. */
    asm("" : "=r"(z) : "0"(middle));
    m.y = y;
    *(v2di *)&m.w = w;
    m.x = x;
    *(v4si *)&m.z = z;
    return Matrix(x, y, z, w);
}

static inline void Place(Model *o, Matrix m, u128 *position)
{
    o->transform = m;
    func_00276234(o, position);
}

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, f, (v4sf)v); }

static inline void Effect(u128 at)
{
    Name name = Octaword_fromText(D_006B9220);
    func_00108710(at, &name);
}

extern "C" void func_0044556C(Actor *p)
{
    Body *body = &p->body;
    if (p->body.model) {
        func_00276538(p->body.model, p->body.facing);
        func_00276538(p->second, p->body.facing);
        func_00276538(p->third, p->body.facing);
        u128 scale = Pack(1.8f, 1.8f, 1.8f, 0.0f);
        p->body.model->scale = scale;
        p->second->scale = scale;
        p->third->scale = scale;
        Matrix m = p->body.vt->matrix(body);
        Place(p->body.model, m, &m.w);
        func_0010E794(p->body.model);
        Place(p->second, m, &m.w);
        func_0010E794(p->second);
        Place(p->third, m, &m.w);
        func_0010E794(p->third);
        p->push = Scale(Add(p->push, p->pull), 0.95f);
        if (p->body.state == 16 && !func_0026CC60()) {
            u128 size = Pack(20.0f, 30.0f, 20.0f, 0.0f);
            func_0028572C(8, p->body.position, Identity(), size, body, 0);
        }
        Effect(Add(p->body.position, Pack(0.0f, 15.0f, 0.0f, 0.0f)));
        func_002782D0(p->second);
        func_002782D0(p->third);
        func_00246604(p->shake);
    }
}
