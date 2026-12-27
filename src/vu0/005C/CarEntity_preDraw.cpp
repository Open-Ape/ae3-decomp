/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
// CarEntity_preDraw: per-frame update of a car. Places its model from the world matrix, the bobbing offset and
// the height, stores the point it stands on, updates visibility and sound, advances the looping animation and draws up
// to four debug points.
#include "game/entity/CarEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix {
    s128 row[4];
    const Matrix *address() const { return this; }
};
struct Name {
    s128 half[2];
    Name() { half[0] = 0; half[1] = 0; }
};
extern "C" void Timer_set(f32 *, f32);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
extern "C" void shortShake_getOffset(s128 *, f32, f32);
struct Angle {
    f32 value;
    Angle(f32 v) { Timer_set(&value, v); }
};
struct Point {
    s128 v;
    Point(f32 phase, f32 size) { shortShake_getOffset(&v, phase, size); }
};
struct Anim;
struct Model {
    u8 pad0[0x30];
    u8 active;
    u8 pad31[0xFC - 0x31];
    Anim *anim;
};

extern "C" {
void CarInterface_clearTouched(void *);
void Matrix_construct(Matrix *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s32 Model_setMatrix(Model *, const Matrix *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
s128 multiplyMatrixVector(const Matrix *, s128);
void shadow_addBelow(s128, void *, f32, f32);
void InfTransmitter_setMatrix(void *, const Matrix *);
void InfTransmitter_transmit(void *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
Vec getPlayerPosition();
f32 Vector_dot(s128, s128);
void *Model_getShapes(Model *);
s32 SensorSet_submit(void *, void *, s32, s32);
void *Model_getCollision(Model *);
s32 ModelCollision_submit(void *, void *);
s32 isDebugDisplayOn();
void SensorSet_draw(void *, s32);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void collision_addSphere(s32, s128, f32, void *, s32);
void Timer_advance(Angle *, f32);
f32 Timer_get(const Angle *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
f32 Animator_getLength(Anim *, s32);
void Animator_setFirstTime(Anim *, f32);
s128 simd_Vector_make(f32, f32, f32, f32);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
void drawDebugSphere(s128, s128, f32);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
void drawDebugLine(s128, s128, s128);
}

static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec Transform(Vec x, Vec y, Vec z, Vec w, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, x, v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, y, v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, z, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, w, v, 8, v);
}
static inline f32 distance(Vec a, Vec b)
{
    s128 away = raw(Sub(a, b));
    return __builtin_sqrtf(Vector_dot(away, away));
}
static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}
static inline Matrix Translation(s128 t)
{
    Matrix m;
    Matrix_construct(&m);
    /* The two masked moves write all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 zero = 0;
    s128 last = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(last, zero);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = (s128)w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return Matrix(m);
}

static inline bool isVisible(CarEntity *self)
{
    if (self->settings.monkeyCar)
        return true;
    return distance(getPlayerPosition(), self->position) < 500.0f;
}

/* matching device: the inverted flag stays a value of its own before the branch. */
static inline bool isFalse(bool value) { return !value; }

extern "C" void CarEntity_preDraw(CarEntity *self)
{
    self->hit = 0;
    CarInterface_clearTouched(&self->car);
    if (self->hidden)
        ((Model *)self->model)->active = 0;
    else
        ((Model *)self->model)->active = 1;
    Point offset(self->bobTime, 3.0f);
    if (self->settings.monkeyCar) {
        if (!self->onGround) {
            Model_setMatrix((Model *)self->model, (*(Matrix *)self->world * Translation(offset.v)
                                   * Translation(packLowFirst(0.0f, self->height, 0.0f, 1.0f))).address());
        } else {
            self->world[3] = m2c_ee_vec4_bits(getX(self->world[3]), getY(self->ground),
                                                  getZ(self->world[3]), 1.0f);
            Model_setMatrix((Model *)self->model, (*(Matrix *)self->world * Translation(offset.v)
                                   * Translation(packLowFirst(0.0f, self->height, 0.0f, 1.0f))).address());
        }
        *(Matrix *)self->lastWorld = *(Matrix *)self->world;
        if (self->phase != 3)
            shadow_addBelow(multiplyMatrixVector((Matrix *)self->lastWorld, raw(unit)), 0, 30.0f, 20.0f);
    } else {
        Model_setMatrix((Model *)self->model, (*(Matrix *)self->world * Translation(offset.v)
                               * Translation(packLowFirst(0.0f, self->height, 0.0f, 1.0f))).address());
    }
    self->position = Transform(self->world[0], self->world[1], self->world[2], self->world[3], unit);
    InfTransmitter_setMatrix(self->transmitter, (Matrix *)self->lastWorld);
    InfTransmitter_transmit(self->transmitter);
    if (!self->hidden) {
        bool visible = isVisible(self);
        if (visible) {
            SensorSet_submit(Model_getShapes((Model *)self->model), self, -1, 0);
            ModelCollision_submit(Model_getCollision((Model *)self->model), self);
        }
        if (isDebugDisplayOn())
            SensorSet_draw(Model_getShapes((Model *)self->model), 2);
        if (self->settings.monkeyCar) {
            collision_addSphere(4, raw(self->position), 35.0f, self, 0);
            collision_addSphere(1, raw(self->position), 20.0f, self, 0);
        }
    }
    /* matching device: the name is held as an array so both of its stores conflict with the loads alike. */
    Name none;
    bool same = sameNameAsm2(self->settings.animation.lo, none.half[0]) && sameNameAsm2(self->settings.animation.hi, none.half[1]);
    if (isFalse(same)) {
        Anim *anim = ((Model *)self->model)->anim;
        Timer_advance((Angle *)&self->animationTime, 1.0f);
        if (Timer_get((Angle *)&self->animationTime) > Animator_getLength(anim, 0))
            *(Angle *)&self->animationTime = Angle(Timer_get((Angle *)&self->animationTime) - Animator_getLength(anim, 0));
        Animator_setFirstTime(anim, Timer_get((Angle *)&self->animationTime));
    }
    self->trigger.on = self->trigger.next;
    for (s32 i = 0; i < 4; ++i) {
        CarEntityPoint *point = self->points[i];
        if (point && isDebugDisplayOn()) {
            drawDebugSphere(point->position, simd_Vector_make(1.0f, 0.0f, 0.0f, 1.0f), 5.0f);
            s128 blue = simd_Vector_make(0.0f, 0.0f, 1.0f, 1.0f);
            {
                s128 position = point->position, direction = point->direction;
                s128 scale = simd_Vector_make(10.0f, 10.0f, 10.0f, 1.0f);
                Vec step = __builtin_mips5900_vmul(15, (Vec)direction, (Vec)scale, (Vec)scale);
                drawDebugLine((s128)point->position, raw(__builtin_mips5900_vadd(15, (Vec)position, step, step)), blue);
            }
            s128 red = simd_Vector_make(1.0f, 0.0f, 0.0f, 1.0f);
            {
                s128 position = point->position, direction = point->direction;
                s128 scale = simd_Vector_make(10.0f, 10.0f, 10.0f, 1.0f);
                Vec step = __builtin_mips5900_vmul(15, (Vec)direction, (Vec)scale, (Vec)scale);
                drawDebugSphere(raw(__builtin_mips5900_vadd(15, (Vec)position, step, step)), red, 1.0f);
            }
        }
    }
}
