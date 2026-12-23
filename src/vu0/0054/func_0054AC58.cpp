/* Sets up a wall security camera: places its model and lens, then measures how far it can see. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Point { s128 v; };
struct Name { s128 lo, hi; };
struct Axes { Vec x, y, z; };
struct Matrix { Axes axes; Vec pos; };
struct Model;
struct Hit {
    s128 point;
    u8 pad10[0x1C];
    bool found;
    u8 pad2D[3];
};

/* Inferred from this setup and the camera's update functions. */
struct Camera {
    Matrix lens;
    s16 effect, serial;
    s32 effectState;
    u8 pad48[8];
    Name name;
    Point position;
    Vec forward, aim, lensPosition;
    u8 padB0[0x18];
    Model *model;
    f32 limit, angle, range, speed, distance;
    u8 padE0[4];
    s32 health;
    s32 flags;
};

extern "C" {
extern const Name D_006FB770, D_006FB790;
extern const char D_006FB7B0[];
void func_00441F40(Matrix *);
void *func_00281870();
void *func_0028197C(void *, const Name *);
void Octaword_fromText(Name *, const char *);
Model *func_0027F8CC(void *, const Name *, const Matrix *, s32);
void *func_0023F4A0();
void func_0023F6C4(void *, const Name *, Model *);
void func_00267DC0(Model *, s32, f32, f32);
void func_0054B678(Camera *, Model *, s32);
void func_0054AFBC(Camera *);
void *func_00268AA4(Model *);
s32 func_002564AC(void *, const Name *, Matrix *);
void func_0028FFB0(Hit *, s128, s128, s32, s32, s32, f32);
f32 func_004748AC(s128, s128);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
}

static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline void setNormalized(Vec *out, Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    *out = __builtin_mips5900_vmulf(15, v, inv, v);
}

/* matching device: EE square root latency. */
static inline f32 root(f32 x)
{
    f32 r;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

extern "C" void func_0054AC58(Camera *self, const Name *name, s128 position, s128 facing, s128 direction,
                              f32 angle, f32 range, f32 speed)
{
    Matrix m;
    Name key;
    Matrix lens, bone;
    Hit hit;
    func_00441F40(&self->lens);
    self->effect = -1;
    self->serial = -1;
    self->effectState = -1;
    func_00441F40(&m);
    self->name = *name;
    Point origin = { position };
    self->position = origin;
    setNormalized(&self->forward, (Vec)setW(direction, 0.0f));
    self->aim = self->forward;
    self->lensPosition = add((Vec)position, scale((Vec)direction, 1.5f));
    self->health = 5;
    self->flags = 0;
    self->angle = angle;
    self->range = range;
    self->speed = speed;
    self->distance = 0.0f;
    self->limit = angle + angle;
    Vec z = normalized((Vec)setW(facing, 0.0f));
    m.axes.z = z;
    Vec x = normalized(cross(UnitY(), z));
    m.axes.x = x;
    m.axes.y = cross(z, x);
    m.pos = (Vec)setW(position, 1.0f);
    key = D_006FB770;
    void *group = func_0028197C(func_00281870(), &key);
    Octaword_fromText(&key, D_006FB7B0);
    self->model = func_0027F8CC(group, &key, &m, 0);
    void *manager = func_0023F4A0();
    Octaword_fromText(&key, D_006FB7B0);
    func_0023F6C4(manager, &key, self->model);
    func_00267DC0(self->model, 0, 0.0f, 600.0f);
    func_0054B678(self, self->model, 0);
    func_0054AFBC(self);

    func_00441F40(&lens);
    key = D_006FB790;
    void *skeleton = func_00268AA4(self->model);
    func_00441F40(&bone);
    func_002564AC(skeleton, &key, &bone);
    lens.axes = bone.axes;
    Vec start = bone.pos;
    lens.pos = start;
    self->lensPosition = start;
    Vec end = add(start, scale((Vec)direction, 100.0f));
    func_0028FFB0(&hit, (s128)start, (s128)end, 0, 0, 0, 0.1f);
    if (hit.found) {
        Vec delta = sub(self->lensPosition, (Vec)setW(hit.point, 1.0f));
        self->distance = root(func_004748AC((s128)delta, (s128)delta));
    }
}
