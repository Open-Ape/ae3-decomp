#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the name constructor and the paired state stores. */
struct Params { f32 start, end, rate; };
struct Name { s128 key[2]; Params params; };
struct Self;
typedef s32 (Self::*State)();
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

/* matching device: enable VU0 arithmetic for the vector builtins. */
typedef f32 Vec __attribute__((vector_size(16)));

static inline Vec SetY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: insert Y before restoring the high pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

struct Matrix { Vec row[4]; };
static inline Vec Apply(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[2], v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.row[3], v, 8, v);
}

typedef s32 Words __attribute__((vector_size(16)));
struct Key { Words text[2]; };
struct Point { u8 pad[0x20]; Vec position, rotation; };
struct Hit { Vec position; u8 pad[0x1C]; bool hit; };
struct Camera;
struct Methods {
    void *slot0;
    void (*angle)(Camera *, f32);
    void (*tilt)(Camera *, f32);
    void *pad[2];
    void (*enable)(Camera *, s32);
};
struct Camera { Methods *vt; };

/* Track layouts inferred from the interpolation and reset stores. */
struct VectorTrack { f32 time, duration; s32 curve, pad; Vec value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Position { VectorTrack path; ScalarTrack height; };
struct Body {
    u8 pad0[4];
    void *model;
    u8 pad8[8];
    Position position;
    u8 pad70[0x70];
    Vec facing;
    u8 padF0[0x2E8 - 0xF0];
    u8 effect[0xE8];
    u8 sound[4];
};
struct Self {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[8];
    State next;
    u8 pad34[0x38];
#ifdef VERSION_SCPS_15096
    /* The Japanese version counts the frames. */
    s32 effectFrame, elapsed;
    bool announced;
#else
    bool announced;
    f32 elapsed; /* in seconds */
    s32 effectDelay, sparkDelay, step;
#endif
};

extern "C" {
void func_0031AE0C(Params *, f32, f32, f32);
s32 func_00350F54(s32, s32, void *);
void *func_00344DA0(void *);
Node *func_0031AF8C(void *, Name *, s32, f32);
s32 func_00351218(void *);
/* matching device: the call passes the registry and the name, and reads a place. */
Point *func_0027240C(void *, const Key &);
/* matching device: vector types keep the position in one register. */
Vec func_0047DACC(Vec, f32);
f32 func_0044C3A8(Vec);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, Vec);
void func_00355934(void *, Vec);
void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);
void func_003555C4(void *);
s32 func_00350988();
void func_00323A38(void *, s32);
const char *func_0034367C(void *, const char *, s32);
f32 func_0036F4D4(void *);
void func_00332428(void *, s32);
s32 func_0034ABE0();
void func_003497A8(void *, s32);
void *func_003216BC();
/* matching device: the call also passes an index of zero. */
void func_0020BC3C(void *, s32, f32);
Camera *func_0032161C();
extern const Key D_0070FDE0, D_0070FE00;
extern const char D_0070FE28[], D_0070FE30[], D_0070FE38[];
extern const State D_0070FE20;
extern void *D_00649D60;
extern u8 D_00698E48[];
}

static inline void SetPosition(Body *body, Vec v)
{
    Vec flat = func_0047DACC(v, 0.0f);
    body->position.path.value = flat;
    body->position.path.end = flat;
    body->position.path.start = flat;
    body->position.path.time = body->position.path.duration = 0.0f;
    f32 y = func_0044C3A8(v);
    body->position.height.value = y;
    body->position.height.end = y;
    body->position.height.start = y;
    body->position.height.time = body->position.height.duration = 0.0f;
}

/* matching device: vf0 supplies the origin and axis constants. */
register Vec unit asm("vf0");

static inline Vec Forward()
{
    Vec v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

static inline Vec Up()
{
    Vec v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec Negate(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, v);
    return __builtin_mips5900_vsub(15, zero, v, v);
}

static inline void MakeName(Name *out, const char *text, f32 a, f32 b, f32 c)
{
    Params p;
    func_0031AE0C(&p, a, b, c);
    func_00350F54((s32)out, (s32)text, &p);
}

extern "C" s32 func_005A4944(Self *self)
{
    Key key;
    Matrix rotation, temp;
    Hit hit;
    Name first;

    key = D_0070FDE0;
    self->elapsed = 0;
    self->announced = false;
    Body *body = self->body;
    bool reverse = false;
    Point *point = func_0027240C(D_00649D60, key);
    if (!point) {
        key = D_0070FE00;
        reverse = true;
        point = func_0027240C(D_00649D60, key);
    }
    if (point) {
        SetPosition(body, point->position);
        Vec axis = reverse ? Negate(Forward()) : Forward();
        Vec angles = point->rotation;
        func_00441F40(&temp);
        const Matrix *rows = func_00359E74(&temp, angles);
        rotation.row[0] = rows->row[0];
        rotation.row[1] = rows->row[1];
        rotation.row[2] = rows->row[2];
        rotation.row[3] = rows->row[3];
        func_00355934(&body->facing, Apply(rotation, axis));
    }

    Vec pos = SetY(body->position.path.value, body->position.height.value);
    Vec offset = __builtin_mips5900_vmulf(15, Up(), 15.0f, pos);
    Vec bottom = __builtin_mips5900_vsub(15, pos, offset, pos);
    Vec top = __builtin_mips5900_vadd(15, pos, offset, pos);
    Position *position = &body->position;
    func_0029023C(&hit, top, bottom, 0, 0, 0);
    if (hit.hit)
        SetPosition(body, hit.position);
    func_003555C4(position);
    if (!func_00350988())
        func_00323A38(body->model, 2);

#ifdef VERSION_SCPS_15096
    {
        Params params;
        func_0031AE0C(&params, 1.0f, 1.0f, 250.0f);
        func_00350F54((s32)&first, (s32)"clr_s_b", &params);
    }
#else
    const char *source = func_00350988() == 4 ? D_0070FE38 : func_0034367C(body, D_0070FE28, -1);
    MakeName(&first, source, 1.0f, 1.0f, 250.0f);
#endif
    const char *secondSource = func_0034367C(body, D_0070FE30, -1);
    Name second;
    MakeName(&second, secondSource, 0.25f, 1.0f, 4.0f);
    Node *node = func_0031AF8C(func_00344DA0(body), &first, 0, 1.0f);
    node->part->enabled = 1;
    node = func_0031AF8C(node, &second, 3, 1.0f);
    node->part->enabled = 1;
#ifdef VERSION_SCPS_15096
    s32 effect = func_0036F4D4(D_00698E48) < 0.4f ? 7 : 1;
#else
    s32 effect;
    if (!func_00350988() || func_00350988() == 4)
        effect = func_0036F4D4(D_00698E48) < 0.4f ? 7 : 1;
    else
        effect = 1;
#endif
    func_00332428(body->effect, effect);
    if (!func_0034ABE0())
        func_003497A8(body->sound, func_0036F4D4(D_00698E48) < 0.5f ? 22 : 14);
    if (func_003216BC()) {
        func_0020BC3C(func_003216BC(), 0, 0.0f);
        Camera *camera = func_0032161C();
        camera->vt->enable(camera, 1);
        camera->vt->angle(camera, 2.7052598f);
        camera->vt->tilt(camera, 0.261799335f);
    }
#ifndef VERSION_SCPS_15096
    self->step = 0;
#endif
    self->next = D_0070FE20;
    return func_00351218(self);
}
