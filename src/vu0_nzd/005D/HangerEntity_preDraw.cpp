/* matching device: -mvu0-use-vf1-vf31 enables the VU arithmetic, -mno-check-zero-division drops the trap on modulo three. */
#include "game/entity/HangerEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant basis vector. */
register Vec unit asm("vf0");

struct Vec4 {
    union {
        s128 q;
        f32 lane[4];
    };
    Vec4(s128 v) : q(v) {}
};

struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m)
    {
        x = m.x;
        y = m.y;
        z = m.z;
        w = m.w;
    }
};
/* matching device: a distinct result type keeps rotations in their own stack slots. */
struct Turn {
    s128 x, y, z, w;
    Turn() {}
    Turn(const Matrix &m)
    {
        x = m.x;
        y = m.y;
        z = m.z;
        w = m.w;
    }
    operator const Matrix &() const { return *(const Matrix *)this; }
};

struct Key {
    s128 position;
    f32 rotation[4];
    s128 scale;
};
struct Motion {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Key *, s32, f32) = 0;
};
extern "C" {
extern s128 D_007188E0; /* "iHanger" */
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(s128);
f32 simd_getY(s128);
f32 simd_getZ(s128);
s128 simd_withW(Vec, f32);
s128 simd_multiplyQuaternions(s128, s128);
f32 fastSin(f32);
f32 fastCos(f32);
Entity *getPlayer();
void PlayerGrip_addTarget(void *, HangerEntity *);
void *HangerEntity_getValueSource(HangerEntity *);
void ValueInterface_reqLimX(void *, f32, f32);
f32 Timer_get(f32 *);
void Model_setMatrix(void *, const Matrix *);
void collision_addBox(s32, Vec, const Turn *, s128, HangerEntity *, s32);
s32 Model_getShapes(void *);
void SensorSet_submit(s32, HangerEntity *, s32, s32);
f32 hanger_angleOfXZ(f32, f32);
s32 isDebugDisplayOn();
void drawDebugSphere(Vec, s128, f32);
void drawDebugLine(Vec, Vec, s128);
void EntityStateMachine_preDraw(void *);
}

static inline s128 Bits(Vec v) { return (s128)v; }

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
/* matching device: the same pack, returned as a float vector so that the value stays one across the calls. */
static inline Vec PackVec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (Vec)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline f32 Low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 GetX(s128 v) { return Low(v); }
static inline f32 GetZ(s128 v) { return Low(m2c_ee_pcpyud(v, 0)); }
static inline s128 WithY(s128 v, f32 y)
{
    s128 low;
    /* matching device: replace Y in the low pair. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.y, v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.z, v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.w, v, 8, v);
}

static inline s128 AxisAngle(s128 axis, f32 angle)
{
    f32 s = fastSin(angle);
    Vec v = __builtin_mips5900_vmulf(15, (Vec)axis, s, (Vec)axis);
    return simd_withW(v, fastCos(angle));
}
static inline s128 Euler(s128 a)
{
    s128 x = AxisAngle(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(a) * 0.5f);
    s128 y = AxisAngle(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(a) * 0.5f);
    s128 z = AxisAngle(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(a) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}
static inline Turn Rotation(s128 q)
{
    Matrix m;
    return Turn(*Matrix_fromQuaternion(&m, q));
}
static inline Matrix Translate(s128 t, s128 zero)
{
    Matrix m;
    /* The two moves define all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 last = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(last, zero);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.z = z;
    m.w = (s128)w;
    m.x = x;
    return Matrix(m);
}
static inline Matrix ScaleBy(Vec v)
{
    Matrix m;
    /* matching device: the integer views give each masked subtraction its own destination register. */
    v4si x = (v4si)v, y = (v4si)v, z = (v4si)v;
    Vec row0 = __builtin_mips5900_vsub(14, v, v, (Vec)x);
    Vec row1 = __builtin_mips5900_vsub(13, v, v, (Vec)y);
    Vec row2 = __builtin_mips5900_vsub(11, v, v, (Vec)z);
    m.x = (s128)row0;
    m.y = (s128)row1;
    m.z = (s128)row2;
    m.w = (s128)unit;
    return Matrix(m);
}
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}
static inline s32 Wrap(s32 i, s32 n) { return i % n; }

static inline void Face(HangerEntity *self, s128 side)
{
    self->heading = 3.14159274f - hanger_angleOfXZ(GetX(side), GetZ(side));
}

extern "C" void HangerEntity_preDraw(HangerEntity *self)
{
    /* matching device: one zero shared by both translations reaches them as an immediate. */
    s128 zero = 0;
    if (!self->started) {
        PlayerGrip_addTarget(getPlayer()->query((u128)D_007188E0), self);
        void *listener = HangerEntity_getValueSource(self);
        if (listener)
            ValueInterface_reqLimX(listener, 0.0f, (*(Motion **)self->motion)->duration());
        self->started = true;
    }
    self->trigger.on = self->trigger.next;
    self->touched = false;

    Key key;
    Motion **motion = (Motion **)self->motion;
    f32 time = Timer_get(&self->time);
    (*motion)->sample(&key, 0x111, time);
    s32 frames = 3;
    s128 at = key.position;
    /* matching device: the copied position keeps its own stack slot. */
    Vec4 position(at);
    Turn rotation = Rotation(MakeVec4(key.rotation[0], key.rotation[1], key.rotation[2], key.rotation[3]));
    Matrix world = Translate(at, zero) * rotation;
    /* matching device: integer address arithmetic adds the object after the scaled index. */
    u32 frame = Wrap(self->historyFrame, frames) * sizeof(Matrix) + (u32)self;
    *(Matrix *)((HangerEntity *)frame)->history[0] = world;
    Model_setMatrix(self->model, (Matrix *)self->history[Wrap(self->historyFrame - 2, frames)]);

    Vec old = self->position;
    self->position = Transform(world, (Vec)MakeVec4(0.0f, 0.0f, 0.0f, 1.0f));
    self->origin = Transform(world, unit);
    self->velocity = Sub(self->position, old);
    Vec size = PackVec(45.0f, 10.0f, 5.0f, 0.0f);
    if (self->settings.boxed) {
        Vec center = Add(self->origin, (Vec)MakeVec4(0.0f, -40.0f, 0.0f, 0.0f));
        collision_addBox(1, center, &rotation, (s128)size, self, 0);
        Matrix box = Translate((s128)center, zero) * rotation * ScaleBy(size);
        /* matching device: an unused rotation reserves the slot that the other branch reuses. */
        Turn spare;
        self->left = Transform(box, (Vec)MakeVec4(-0.5f, 0.0f, 0.0f, 1.0f));
        self->right = Transform(box, (Vec)MakeVec4(0.5f, 0.0f, 0.0f, 1.0f));
        Vec4 side(Bits(Sub(self->right, self->left)));
        Face(self, WithY(side.q, 0.0f));
    } else {
        SensorSet_submit(Model_getShapes(self->model), self, -1, 0);
        f32 height = self->settings.height, width = self->settings.width;
        Turn turn = Rotation(Euler(MakeVec4(0.0f, self->settings.angle * 0.0174532905f, 0.0f, 0.0f)));
        self->left = Transform(world * turn, (Vec)MakeVec4(-width, height, 0.0f, 1.0f));
        self->right = Transform(world * turn, (Vec)MakeVec4(width, height, 0.0f, 1.0f));
        Face(self, WithY(Bits(Sub(self->right, self->left)), 0.0f));
    }
    if (isDebugDisplayOn()) {
        s128 color = MakeVec4(0.0f, 0.0f, 1.0f, 1.0f);
        drawDebugSphere(self->left, color, 5.0f);
        drawDebugSphere(self->right, MakeVec4(1.0f, 0.0f, 0.0f, 1.0f), 5.0f);
        drawDebugLine(self->left, self->right, color);
    }
    EntityStateMachine_preDraw(self->states);
}
