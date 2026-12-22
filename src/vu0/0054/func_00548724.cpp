/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
/* Builds the boss entity: direction, marker axes and radii, model, light and camera. Names are inferred. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: VU0 constant register */
register Vec unit asm("vf0");

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
    Name(const char *s);
    Name() {}
};

struct Vec4 {
    Vec v;
    Vec4(Vec a) { v = a; }
};

struct Matrix {
    s128 r[4];
    Matrix() throw();
};

struct Blender {
    u8 pad[0x1D];
    bool ready;
    u8 pad1E[2];
    Blender() throw();
};

struct Model;
struct Node;
struct Path3 { const char *s[3]; };
struct Path3b { const char *s[3]; };
struct Path2 { const char *s[2]; };

/* matching device: direction is a plain quadword; as a vector it would conflict with the store to D_00693B1C. */
struct Body {
    s128 position;      /* 00 */
    s128 direction;     /* 10 */
    s128 start, end;    /* 20 */
    u8 pad40[0x70];
    Vec center;         /* B0 */
    Vec facing;         /* C0 */
    s128 frontAxis[3], front2[3], frontPos[3]; /* D0 100 130 */
    s128 sideAxis[3], side2[3], sidePos[3];    /* 160 190 1C0 */
    s64 handle;         /* 1F0 */
    u8 pad1F8[8];
    void *owner;        /* 200 */
    Model *model;       /* 204 */
    f32 a208, a20C, a210, a214, a218, a21C, a220, a224, a228, a22C;
    f32 range;          /* 230 */
    f32 b234, b238, b23C, b240, b244;
    f32 frontTime[4];   /* 248 */
    f32 sideTime[5];    /* 258 */
    u8 pad26C[4];
    f32 scale;          /* 270 */
    s32 state;          /* 274 */
    s32 c278, c27C, c280, c284, c288, c28C;
    Body() throw();
};

struct Entity {
    const void *vtable;
    u8 pad4[0x5C];
    Body body;
    u8 pad2F0[0x48];
    Model *model;       /* 338 */
    u8 pad33C[4];
    Blender blender;    /* 340 */
};

extern "C" {
extern const char D_006FB3F0[], D_006FB400[], D_006FB410[], D_006FB420[], D_006FADD0[], D_006FADE0[];
extern const Name D_006FB380, D_006FB3D0;
extern const Path3 D_006FB3A0;
extern const Path3b D_006FB3B0;
extern const Path2 D_006FB3C0;
extern const void *const D_006B0678[];
extern Entity *D_00693B1C;
void func_0020AE70(Entity *, const char *, s32, s32, s32);
void func_00548CEC(Body *) throw();
void func_0023F930(Blender *) throw();
void func_00441F40(Matrix *) throw();
void func_0035AB88(Name *, const char *) throw();
/* matching device: takes and returns a vector here; the definition uses u128. */
Vec func_0044BE04(Vec);
s128 func_0044C3C8(s128, f32);
void *func_00281870();
/* matching device: returns a pointer here; the definition returns an s32. */
void *func_0028197C(void *, const Name &);
Model *func_0027F8CC(void *, const Name &, const Matrix &, s32);
void *func_0023F4A0();
/* matching device: the result is unused here; the definition returns an s32. */
void func_0023F6C4(void *, const Name &, Model *);
void *func_002410F8();
/* matching device: the name and model are passed here; the definition takes only the first argument. */
void func_00241200(void *, const Name &, Model *);
Node *func_00268AA4(Model *);
/* matching device: the result is unused here; the definition returns an s32. */
void func_002564AC(Node *, const Name &, Matrix *);
void _ZN11ClutBlender10initializeEPKcb(Blender *, const char *, bool);
void func_0023FD3C(Blender *, const char *, const char *, f32);
void func_0023FEB8(Blender *);
void func_002CA000(Body *);
/* matching device: the name is passed by value and the result is unused here; the definition takes words and returns an s32. */
void func_002BD2A0(Name, const Vec4 &from, const Vec4 &ahead, const Vec4 &up, u16);
}

inline Name::Name(const char *s) { func_0035AB88(this, s); }
inline Matrix::Matrix() throw() { func_00441F40(this); }
inline Body::Body() throw() { func_00548CEC(this); }
inline Blender::Blender() throw() { func_0023F930(this); }

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w) { return m2c_ee_vec4_bits(x, y, z, w); }
static inline Vec bits(s128 a) { return (Vec)a; }
static inline Vec add(Vec a, Vec b) { Vec r; return __builtin_mips5900_vadd(15, a, b, r); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }
static inline Vec zero() { Vec v; return __builtin_mips5900_vsub(15, unit, unit, v); }
static inline Vec unitZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}
static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}
static inline Vec normalize(Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmul(15, v, v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return r;
}
static inline Vec cross(Vec a, Vec b)
{
    Vec r = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, r);
}
static inline Matrix nodeMatrix(Body *body, const Name &name)
{
    Node *node = func_00268AA4(body->model);
    Matrix m;
    func_002564AC(node, name, &m);
    return m;
}

extern "C" void func_00548724(Entity *self, s32 parent)
{
    func_0020AE70(self, D_006FB3F0, sizeof(Entity), parent, 4);
    self->vtable = D_006B0678;
    Body *body = &self->body;
    func_00548CEC(body);
    func_0023F930(&self->blender);
    Matrix m;
    s128 start = vec4(0.0f, 0.0f, 200.0f, 1.0f);
    Vec front = sub(zero(), unitZ());
    self->body.direction = (s128)front;
    D_00693B1C = self;
    self->body.model = 0;
    self->body.b23C = 0.0f;
    self->body.owner = self;
    self->body.handle = 0;
    self->body.end = vec4(0.0f, 0.0f, -550.0f, 1.0f);
    self->body.c278 = 0;
    self->body.c280 = 0;
    self->body.position = start;
    self->body.a208 = 0.0f;
    self->body.a20C = 0.0f;
    self->body.a210 = 0.0f;
    self->body.a214 = 0.2f;
    self->body.a220 = 0.2f;
    self->body.a224 = 0.0f;
    self->body.c284 = 0;
    self->body.start = start;
    self->body.a218 = 1.0f;
    self->body.b234 = -1.0f;
    self->body.b238 = -1.0f;
    self->body.b240 = -1.0f;
    self->body.c27C = 0x528;
    self->body.c288 = 1;
    self->body.a22C = 0.2f;
    self->body.a228 = 0.0f;
    self->body.c28C = -1;
    self->body.a21C = 1.0f;
    self->body.state = 2;
    self->body.scale = 1.0f;
    self->body.b244 = -1.0f;
    Vec forward = normalize(front);
    *(Vec *)&m.r[2] = forward;
    Vec right = func_0044BE04(cross(unitY(), forward));
    *(Vec *)&m.r[0] = right;
    *(Vec *)&m.r[1] = cross(*(Vec *)&m.r[2], right);
    m.r[3] = func_0044C3C8(self->body.position, 1.0f);
    void *group = func_0028197C(func_00281870(), Name(D_006FB380));
    self->model = self->body.model = func_0027F8CC(group, Name(D_006FB400), m, 0);
    void *list = func_0023F4A0();
    func_0023F6C4(list, Name(D_006FB410), self->body.model);
    void *marks = func_002410F8();
    func_00241200(marks, Name(D_006FB400), self->body.model);

    for (s32 i = 0; i < 3; i++) {
        Path3 names = D_006FB3A0;
        Matrix node;
        Name name; func_0035AB88(&name, names.s[i]);
        node = nodeMatrix(body, name);
        body->frontAxis[i] = node.r[2];
        body->front2[i] = node.r[2];
        body->frontPos[i] = node.r[3];
    }
    body->frontTime[3] = body->frontTime[2] = body->frontTime[1] = body->frontTime[0] = -1.0f;
    for (s32 i = 0; i < 3; i++) {
        Path3b names = D_006FB3B0;
        Matrix node;
        Name name; func_0035AB88(&name, names.s[i]);
        node = nodeMatrix(body, name);
        body->sideAxis[i] = node.r[1];
        body->side2[i] = node.r[1];
        body->sidePos[i] = node.r[3];
    }
    body->sideTime[4] = body->sideTime[3] = body->sideTime[2] = body->sideTime[1] = body->sideTime[0] = -1.0f;
    *(s128 *)&body->center = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < 2; i++) {
        Path2 names = D_006FB3C0;
        Matrix node;
        Name name; func_0035AB88(&name, names.s[i]);
        node = nodeMatrix(body, name);
        body->center = add(body->center, bits(node.r[3]));
    }
    body->center = scale(body->center, 0.5f);
    *(s128 *)&body->facing = body->direction;
    body->range = 100.0f;
    _ZN11ClutBlender10initializeEPKcb(&self->blender, D_006FB420, false);
    if (self->blender.ready) {
        func_0023FD3C(&self->blender, D_006FADD0, D_006FADE0, 1.0f);
        func_0023FEB8(&self->blender);
    }
    func_002CA000(body);
    func_002BD2A0(D_006FB3D0, (Vec)vec4(0.0f, 0.0f, 0.0f, 1.0f), (Vec)vec4(0.0f, 10.0f, 0.0f, 1.0f),
                  (Vec)vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x7F);
}
