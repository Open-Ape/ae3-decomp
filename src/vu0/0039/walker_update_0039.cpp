#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the translation and scaling matrices. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* matching device: values kept over a call go through the word vector type into a general register. */
typedef int Words __attribute__((vector_size(16)));

struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};
struct Name { s128 lo, hi; };
/* The handle is copied as one unaligned word. */
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definitions of
   effects_playWithMatrix and effects_playAt. */
struct Handle {
    char id[4];
    Handle(const Handle &h) { *this = h; }
};
struct Motion { s128 direction, position; };
/* The joint of a foot and the point its trail follows. */
struct Foot { s32 joint, target; };

/* Layout inferred from the model calls, the two joints and the effect handles. */
struct VehicleEntity_boat {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0x780];
    Motion motion;
    u8 pad7E0[0xF0];
    void *model;
    Matrix world;
    u8 pad920[0xA0];
    bool active;
    u8 pad9C1[0xDB];
    Foot feet[2];
    u8 down[2];
    u8 padAAE[0x12];
    Name lift, land, dust;
    Handle trails[2];
    u8 padB28[8];
    f32 speed;
    u8 padB34[0x4C];
    Vec effectOffset;
    Name effectName;
    Handle effect;
};

extern "C" {
void RigidBody_getMatrix(Motion *, Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s32 Model_setMatrix(void *, const Matrix *);
void *Model_getCollision(void *);
s32 ModelCollision_submit(void *, VehicleEntity_boat *);
void *Model_getShapes(void *);
/* matching device: the object is passed as a pointer here; the definition takes an integer. */
s32 SensorSet_submit(void *, VehicleEntity_boat *, s32, s32);
void *Model_getMarks(void *);
s32 LocatorSet_getMatrix(void *, s32, Matrix *);
/* matching device: the result is an integer here; the definition returns a pointer. */
s32 attrVolumes_find(s128);
/* matching device: the object is a pointer and the ground an integer here; the definition has the types reversed. */
s32 VehicleEntity_boat_canFloatIn(VehicleEntity_boat *, s32);
/* matching device: the state is a full word here; the definition takes a byte. */
void VehicleEntity_boat_playOarSound(VehicleEntity_boat *, s32, s128);
/* matching device: the object is passed here; the definition takes no arguments. */
s32 vehicleMarker_isAllowed(VehicleEntity_boat *);
s128 simd_Vector_make(f32, f32, f32, f32);
s32 EffectHandle_isAlive(Handle *);
void *EffectHandle_placement(Handle *);
void EffectPlacement_setMatrix(void *, const Matrix *);
void EffectHandle_stop(Handle *, s32);
Handle effects_playWithMatrix(const Name &, const Matrix *);
Handle effects_playAt(const Name &, s128);
}

/* matching device: always_inline and const parameters load each constant where it is packed. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w) __attribute__((always_inline));
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 absolute(f32 v)
{
    f32 r;
    /* matching device: the magnitude is taken with one instruction. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

/* Replaces the fourth component. */
static inline s128 withW(s128 v, const f32 w)
{
    s128 t = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(t, v);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline Matrix translation(s128 offset)
{
    Matrix m;
    Vec w;
    /* matching device: the two masked moves define all four lanes. */
    w = __builtin_mips5900_vmove(7, (Vec)offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

static inline Matrix scaling(s128 factor)
{
    Matrix m;
    Vec s = (Vec)factor;
    m.x = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.y = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.z = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.w = (s128)unit;
    return Matrix(m);
}

static inline Matrix scaling(f32 x, f32 y, f32 z)
{
    Matrix m;
    Vec s = (Vec)simd_Vector_make(x, y, z, 0.0f);
    m.x = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.y = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.z = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.w = (s128)unit;
    return Matrix(m);
}

static inline s128 transform(const Vec &x, const Vec &y, const Vec &z, const Vec &w, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, z);
    return (s128)(Words)__builtin_mips5900_vmaddbc(15, a, w, v, 8, v);
}

extern "C" void VehicleEntity_boat_preDraw(VehicleEntity_boat *self)
{
    Matrix joint, target;
    RigidBody_getMatrix(&self->motion, &joint);
    joint = joint * translation(vec4(0.0f, 0.0f, 0.0f, 0.0f)) * scaling(vec4(1.25f, 1.25f, 1.25f, 0.0f));
    Model_setMatrix(self->model, &joint);
    ModelCollision_submit(Model_getCollision(self->model), self);
    SensorSet_submit(Model_getShapes(self->model), self, -1, 0);
    self->position = self->motion.position;
    void *skeleton = Model_getMarks(self->model);
    if (self->active) {
        if (self->feet[0].target > 0)
            LocatorSet_getMatrix(skeleton, self->feet[0].target, &target);
        if (self->feet[0].joint >= 0) {
            LocatorSet_getMatrix(skeleton, self->feet[0].joint, &joint);
            s32 state = VehicleEntity_boat_canFloatIn(self, attrVolumes_find(joint.w));
            if (self->down[0] != state) {
                if (absolute(self->speed) > 0.2f) {
                    effects_playAt(state ? self->land : self->lift, joint.w);
                    VehicleEntity_boat_playOarSound(self, state, joint.w);
                }
                self->down[0] = state;
                if (self->feet[0].target > 0) {
                    if (!state) {
                        if (!EffectHandle_isAlive(&self->trails[1]))
                            self->trails[1] = effects_playAt(self->dust, target.w);
                    } else {
                        Handle *trail = &self->trails[1];
                        if (EffectHandle_isAlive(trail))
                            EffectHandle_stop(trail, 1);
                    }
                }
            }
            if (self->feet[0].target > 0 && !state) {
                Handle *trail = &self->trails[1];
                if (EffectHandle_isAlive(trail)) {
                    Matrix m = scaling(1.0f, 1.0f, 1.0f);
                    m.w = withW(target.w, 1.0f);
                    EffectPlacement_setMatrix(EffectHandle_placement(trail), &m);
                }
            }
        }
        if (self->feet[1].target > 0)
            LocatorSet_getMatrix(skeleton, self->feet[1].target, &target);
        if (self->feet[1].joint >= 0) {
            LocatorSet_getMatrix(skeleton, self->feet[1].joint, &joint);
            s32 state = VehicleEntity_boat_canFloatIn(self, attrVolumes_find(joint.w));
            if (self->down[1] != state) {
                if (absolute(self->speed) > 0.2f) {
                    effects_playAt(state ? self->land : self->lift, joint.w);
                    VehicleEntity_boat_playOarSound(self, state, joint.w);
                }
                self->down[1] = state;
                if (self->feet[1].target > 0) {
                    if (!state) {
                        if (!EffectHandle_isAlive(&self->trails[0]))
                            self->trails[0] = effects_playAt(self->dust, target.w);
                    } else {
                        Handle *trail = &self->trails[0];
                        if (EffectHandle_isAlive(trail))
                            EffectHandle_stop(trail, 1);
                    }
                }
            }
            if (self->feet[1].target > 0 && !state) {
                Handle *trail = &self->trails[0];
                if (EffectHandle_isAlive(trail)) {
                    Matrix m = scaling(1.0f, 1.0f, 1.0f);
                    m.w = withW(target.w, 1.0f);
                    EffectPlacement_setMatrix(EffectHandle_placement(trail), &m);
                }
            }
        }
    }
    if (!self->active && vehicleMarker_isAllowed(self)) {
        Matrix m = translation(transform((Vec &)self->world.x, (Vec &)self->world.y, (Vec &)self->world.z,
                                         (Vec &)self->world.w, self->effectOffset));
        Handle *effect = &self->effect;
        if (EffectHandle_isAlive(effect))
            EffectPlacement_setMatrix(EffectHandle_placement(effect), &m);
        else
            *effect = effects_playWithMatrix(self->effectName, &m);
    } else {
        Handle *effect = &self->effect;
        if (EffectHandle_isAlive(effect))
            EffectHandle_stop(effect, 3);
    }
    self->position = self->motion.position;
}
