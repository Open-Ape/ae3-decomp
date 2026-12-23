/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
// CarEntity_preDraw: per-frame update of a car. Places its model from the world matrix, the bobbing offset and
// the height, stores the point it stands on, updates visibility and sound, advances the looping animation and draws up
// to four debug points.
#include "game/entity/CarEntity.h"
#include "m2c_ee_packed.h"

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
extern "C" void func_0037A450(s128 *, f32, f32);
struct Angle {
    f32 value;
    Angle(f32 v) { Timer_set(&value, v); }
};
struct Point {
    s128 v;
    Point(f32 phase, f32 size) { func_0037A450(&v, phase, size); }
};
struct Anim;
struct Model {
    u8 pad0[0x30];
    u8 active;
    u8 pad31[0xFC - 0x31];
    Anim *anim;
};

extern "C" {
void func_00372300(void *);
void func_00441F40(Matrix *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_00267F8C(Model *, const Matrix *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
s128 func_00468E24(const Matrix *, s128);
void func_00285EEC(s128, void *, f32, f32);
void func_00377EF8(void *, const Matrix *);
void func_00377E78(void *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
Vec func_0037A948();
f32 func_004748AC(s128, s128);
void *func_002689F8(Model *);
s32 func_00285C44(void *, void *, s32, s32);
void *func_00268A50(Model *);
s32 func_002460A0(void *, void *);
s32 isDebugDisplayOn();
void func_00285C7C(void *, s32);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void func_00285774(s32, s128, f32, void *, s32);
void Timer_advance(Angle *, f32);
f32 Timer_get(const Angle *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
f32 func_0023CAE8(Anim *, s32);
void func_0023C898(Anim *, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
void func_003794F8(s128, s128, f32);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
void func_00379150(s128, s128, s128);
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
    return __builtin_sqrtf(func_004748AC(away, away));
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
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}
static inline Matrix Translation(s128 t)
{
    Matrix m;
    func_00441F40(&m);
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

static inline s32 equalHalf(s128 a, s128 b)
{
    s128 words = m2c_ee_pceqw(a, b);
    s32 same;
    /* matching device: test all four comparison results at once. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(words));
    return same;
}

static inline bool isVisible(CarEntity *self)
{
    if (self->settings.monkeyCar)
        return true;
    return distance(func_0037A948(), self->position) < 500.0f;
}

/* matching device: the inverted flag stays a value of its own before the branch. */
static inline bool isFalse(bool value) { return !value; }

extern "C" void CarEntity_preDraw(CarEntity *self)
{
    self->hit = 0;
    func_00372300(&self->car);
    if (self->hidden)
        ((Model *)self->model)->active = 0;
    else
        ((Model *)self->model)->active = 1;
    Point offset(self->bobTime, 3.0f);
    if (self->settings.monkeyCar) {
        if (!self->onGround) {
            func_00267F8C((Model *)self->model, (*(Matrix *)self->world * Translation(offset.v)
                                   * Translation(packLowFirst(0.0f, self->height, 0.0f, 1.0f))).address());
        } else {
            (s128 &)self->world[3] = m2c_ee_vec4_bits(getX((s128)self->world[3]), getY((s128)self->ground),
                                                  getZ((s128)self->world[3]), 1.0f);
            func_00267F8C((Model *)self->model, (*(Matrix *)self->world * Translation(offset.v)
                                   * Translation(packLowFirst(0.0f, self->height, 0.0f, 1.0f))).address());
        }
        *(Matrix *)self->lastWorld = *(Matrix *)self->world;
        if (self->phase != 3)
            func_00285EEC(func_00468E24((Matrix *)self->lastWorld, raw(unit)), 0, 30.0f, 20.0f);
    } else {
        func_00267F8C((Model *)self->model, (*(Matrix *)self->world * Translation(offset.v)
                               * Translation(packLowFirst(0.0f, self->height, 0.0f, 1.0f))).address());
    }
    self->position = Transform(self->world[0], self->world[1], self->world[2], self->world[3], unit);
    func_00377EF8(self->transmitter, (Matrix *)self->lastWorld);
    func_00377E78(self->transmitter);
    if (!self->hidden) {
        bool visible = isVisible(self);
        if (visible) {
            func_00285C44(func_002689F8((Model *)self->model), self, -1, 0);
            func_002460A0(func_00268A50((Model *)self->model), self);
        }
        if (isDebugDisplayOn())
            func_00285C7C(func_002689F8((Model *)self->model), 2);
        if (self->settings.monkeyCar) {
            func_00285774(4, raw(self->position), 35.0f, self, 0);
            func_00285774(1, raw(self->position), 20.0f, self, 0);
        }
    }
    /* matching device: the name is held as an array so both of its stores conflict with the loads alike. */
    Name none;
    bool same = equalHalf((s128)self->settings.animation.lo, none.half[0]) && equalHalf((s128)self->settings.animation.hi, none.half[1]);
    if (isFalse(same)) {
        Anim *anim = ((Model *)self->model)->anim;
        Timer_advance((Angle *)&self->animationTime, 1.0f);
        if (Timer_get((Angle *)&self->animationTime) > func_0023CAE8(anim, 0))
            *(Angle *)&self->animationTime = Angle(Timer_get((Angle *)&self->animationTime) - func_0023CAE8(anim, 0));
        func_0023C898(anim, Timer_get((Angle *)&self->animationTime));
    }
    self->trigger.on = self->trigger.next;
    for (s32 i = 0; i < 4; ++i) {
        CarEntityPoint *point = self->points[i];
        if (point && isDebugDisplayOn()) {
            func_003794F8((s128)point->position, func_0044BD3C(1.0f, 0.0f, 0.0f, 1.0f), 5.0f);
            s128 blue = func_0044BD3C(0.0f, 0.0f, 1.0f, 1.0f);
            {
                s128 position = (s128)point->position, direction = (s128)point->direction;
                s128 scale = func_0044BD3C(10.0f, 10.0f, 10.0f, 1.0f);
                Vec step = __builtin_mips5900_vmul(15, (Vec)direction, (Vec)scale, (Vec)scale);
                func_00379150((s128)point->position, raw(__builtin_mips5900_vadd(15, (Vec)position, step, step)), blue);
            }
            s128 red = func_0044BD3C(1.0f, 0.0f, 0.0f, 1.0f);
            {
                s128 position = (s128)point->position, direction = (s128)point->direction;
                s128 scale = func_0044BD3C(10.0f, 10.0f, 10.0f, 1.0f);
                Vec step = __builtin_mips5900_vmul(15, (Vec)direction, (Vec)scale, (Vec)scale);
                func_003794F8(raw(__builtin_mips5900_vadd(15, (Vec)position, step, step)), red, 1.0f);
            }
        }
    }
}
