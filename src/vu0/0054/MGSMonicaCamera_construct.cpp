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
void Matrix_construct(Matrix *);
void *getSceneManager();
void *SceneManager_find(void *, const Name *);
void Octaword_fromText(Name *, const char *);
Model *Scene_createModel(void *, const Name *, const Matrix *, s32);
void *getShapeFiles();
void ShapeFiles_applyTo(void *, const Name *, Model *);
void Model_setLevelRange(Model *, s32, f32, f32);
void MGSMonicaCamera_setLampColor(Camera *, Model *, s32);
void MGSMonicaCamera_aimJoint(Camera *);
void *Model_getMarks(Model *);
s32 LocatorSet_getMatrixByName(void *, const Name *, Matrix *);
void LineHit_constructAnyRadius(Hit *, s128, s128, s32, s32, s32, f32);
f32 Vector_dot(s128, s128);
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

extern "C" void MGSMonicaCamera_construct(Camera *self, const Name *name, s128 position, s128 facing, s128 direction,
                              f32 angle, f32 range, f32 speed)
{
    Matrix m;
    Name key;
    Matrix lens, bone;
    Hit hit;
    Matrix_construct(&self->lens);
    self->effect = -1;
    self->serial = -1;
    self->effectState = -1;
    Matrix_construct(&m);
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
    void *group = SceneManager_find(getSceneManager(), &key);
    Octaword_fromText(&key, D_006FB7B0);
    self->model = Scene_createModel(group, &key, &m, 0);
    void *manager = getShapeFiles();
    Octaword_fromText(&key, D_006FB7B0);
    ShapeFiles_applyTo(manager, &key, self->model);
    Model_setLevelRange(self->model, 0, 0.0f, 600.0f);
    MGSMonicaCamera_setLampColor(self, self->model, 0);
    MGSMonicaCamera_aimJoint(self);

    Matrix_construct(&lens);
    key = D_006FB790;
    void *skeleton = Model_getMarks(self->model);
    Matrix_construct(&bone);
    LocatorSet_getMatrixByName(skeleton, &key, &bone);
    lens.axes = bone.axes;
    Vec start = bone.pos;
    lens.pos = start;
    self->lensPosition = start;
    Vec end = add(start, scale((Vec)direction, 100.0f));
    LineHit_constructAnyRadius(&hit, (s128)start, (s128)end, 0, 0, 0, 0.1f);
    if (hit.found) {
        Vec delta = sub(self->lensPosition, (Vec)setW(hit.point, 1.0f));
        self->distance = root(Vector_dot((s128)delta, (s128)delta));
    }
}
