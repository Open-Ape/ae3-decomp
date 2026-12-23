/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "game/entity/BreakableEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the origin and unit W. */
register Vec unit asm("vf0");

static inline s32 equalWords(s128 a, s128 b)
{
    u64 inverse = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverse));
    return result;
}

struct Name {
    s128 lo, hi;
    Name() {}
    Name(s128 a, s128 b) : lo(a), hi(b) {}
};

typedef s128 Row;
struct Matrix;
extern "C" void func_00441F40(Matrix *) throw();
struct Rows {
    Vec x, y, z, w;
    Rows() {}
    Rows(const Rows &m) : x(m.x), y(m.y), z(m.z), w(m.w) {}
    Rows &operator=(const Rows &m) { x = m.x;
    y = m.y;
    z = m.z;
    w = m.w;
    return *this;
    }
};
struct Matrix {
    Row x, y, z, w;
    Matrix() throw() { func_00441F40(this); }
    Matrix(const Rows &m) : x((s128)m.x), y((s128)m.y), z((s128)m.z), w((s128)m.w) {}
    Matrix(s128 a, s128 b, s128 c, s128 d) { z = c;
    w = d;
    x = a;
    y = b;
    }
};
struct Quad { s128 x, y, z, w; };
struct Model { u8 pad[0x30]; bool visible; };

extern "C" {
void func_00381ACC(void *);
void func_005C2D2C(BreakableEntity *);
void func_005C2C78(BreakableEntity *);
void func_00379EF8(BreakableEntityTransform *, s128, u8);
Matrix func_005C2DB8(BreakableEntity *);
const Matrix &func_0037A1CC(BreakableEntityTransform *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00267F8C(Model *, const Matrix &);
u8 func_00381AB0(void *);
void Timer_advance(f32 *, f32);
s32 func_002799C4(void *, s128);
void EntityStateMachine_preDraw(void *);
void func_00377EF8(void *, Matrix *);
void func_00377E78(void *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix translation(s128 position)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (Row)w;
    m.x = (Row)x;
    m.y = (Row)y;
    m.z = (Row)z;
    return Matrix(m);
}

static inline Matrix scaling(s128 v)
{
    Matrix m;
    /* matching device: the two copies sit in vf3 and vf1; the integer vector
       view keeps the second one a separate copy of the scale. */
    register Vec f asm("vf3") = (Vec)v;
    register Vec d asm("vf1") = (Vec)(m2c_ee_v4si)v;
    Vec e = d;
    m.x = (Row)__builtin_mips5900_vsub(14, d, d, e);
    m.y = (Row)__builtin_mips5900_vsub(13, d, d, d);
    m.z = (Row)__builtin_mips5900_vsub(11, d, d, f);
    m.w = (Row)unit;
    return Matrix(m);
}

#define M(x) (*(Matrix *)(x))
/* matching device: the row types and store order decide which stores of the
   copy may pass the model load. */
struct Drawn {
    s128 x;
    Vec y;
    u128 z;
    Vec w;
    Drawn(Vec rowX, Vec rowY, Vec rowZ, Vec rowW)
    {
        z = (u128)rowZ;
        w = rowW;
        x = (s128)rowX;
        y = rowY;
    }
};
static inline void draw(BreakableEntity *self)
{
    Vec x = (Vec)M(self->world).x;
    Vec z = (Vec)M(self->world).z;
    Vec y = (Vec)M(self->world).y;
    Vec w = (Vec)M(self->world).w;
    Drawn copy(x, y, z, w);
    Model *p = (Model *)self->model;
    func_00267F8C(p, (const Matrix &)copy);
}
static inline bool place(BreakableEntity *self)
{
    /* matching device: keep the four rows in vf2 through vf5 while vf1 receives the result. */
    register Vec x asm("vf2") = self->world[0];
    register Vec y asm("vf3") = self->world[1];
    register Vec z asm("vf4") = self->world[2];
    register Vec w asm("vf5") = self->world[3];
    Vec p;
    bool picked = self->alwaysActive;
    p = __builtin_mips5900_vmulbc(15, x, unit, 1, x);
    p = __builtin_mips5900_vmaddbc(15, p, y, unit, 2, p);
    p = __builtin_mips5900_vmaddbc(15, p, z, unit, 4, p);
    p = __builtin_mips5900_vmaddbc(15, p, w, unit, 8, p);
    s128 q = (s128)p;
    Rows r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = w;
    (s128 &)self->position = q;
    return picked;
}

static inline bool free(BreakableEntity *self)
{
    bool empty = false;
    if (equalWords(self->settings.parent.lo, 0))
        empty = equalWords(self->settings.parent.hi, 0);
    return empty;
}

struct Pair { s128 v[2]; };
static inline bool finished(BreakableEntity *self)
{
    Pair p;
    bool empty = false;
    p.v[0] = 0;
    p.v[1] = 0;
    if (equalWords(self->settings.brokenAnimation.lo, p.v[0])) empty = equalWords(self->settings.brokenAnimation.hi, p.v[1]);
    return empty;
}

static inline bool shown(BreakableEntity *self, bool picked)
{
    bool visible = true;
    if (!picked)
        visible = self->inView;
    return visible;
}

static inline void resetScale(BreakableEntity *self, f32 zero)
{
    if (finished(self))
        {
        s128 pair = m2c_ee_ppacw_bits(zero, zero);
        (s128 &)self->transform.scale = m2c_ee_ppacw(pair, pair);
    }
}
inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }
struct Clear { f32 x, y, z, w; } __attribute__((aligned(16)));

static inline bool finishedFirst(BreakableEntity *self)
{
    Pair p;
    /* matching device: clear both quads as float records, so the stores do not
       wait for the name load that follows them. */
    new (&p.v[0]) Clear();
    new (&p.v[1]) Clear();
    s128 equal = m2c_ee_pceqw(self->settings.brokenAnimation.lo, p.v[0]);
    u64 inverse = ~(u64)m2c_ee_ppach(0, equal);
    /* matching device: a fixed register keeps the comparison out of the branch. */
    register s64 same asm("t7") = !inverse;
    bool empty = false;
    if (same)
        empty = equalWords(self->settings.brokenAnimation.hi, p.v[1]);
    return empty;
}
static inline void resetScaleFirst(BreakableEntity *self, f32 zero)
{
    if (finishedFirst(self))
        {
        s128 pair = m2c_ee_ppacw_bits(zero, zero);
        (s128 &)self->transform.scale = m2c_ee_ppacw(pair, pair);
    }
}

extern "C" void BreakableEntity_preDraw(BreakableEntity *self)
{
    func_00381ACC(&self->visibility);
    func_005C2D2C(self);
    if (!self->started)
        self->started = true;
    func_005C2C78(self);
    f32 zero = 0;
    s128 xy = m2c_ee_ppacw_bits(1.0f, 1.0f);
    s128 zw = m2c_ee_ppacw_bits(1.0f, zero);
    func_00379EF8(&self->transform, m2c_ee_ppacw(zw, xy), 0);

    if (!self->trigger.on) {
        if (!free(self))
            M(self->world) = func_005C2DB8(self) * translation((s128 &)self->swing) * func_0037A1CC(&self->local) * *(Matrix *)self->base;
        else
            M(self->world) = func_0037A1CC(&self->transform) * translation((s128 &)self->swing) * func_0037A1CC(&self->local) * *(Matrix *)self->base;
    } else if (!free(self)) {
        resetScaleFirst(self, zero);
        Matrix scale = scaling((s128 &)self->transform.scale);
        M(self->world) = func_005C2DB8(self) * scale * *(Matrix *)self->base;
    } else {
        resetScale(self, zero);
        M(self->world) = func_0037A1CC(&self->transform) * *(Matrix *)self->base;
    }

    draw(self);
    bool picked = place(self);
    if (!shown(self, picked) || self->hidden || !func_00381AB0(&self->visibility)) {
        ((Model *)self->model)->visible = false;
    } else if (!self->blinks) {
        ((Model *)self->model)->visible = true;
    } else {
        Timer_advance(&self->blinkTime, 1.0f);
        ((Model *)self->model)->visible = self->blinkTime <= 0.1f;
    }
    if (self->region)
        self->regionState = func_002799C4(self->region, (s128 &)self->position);
    self->trigger.on = self->trigger.next;
    self->touched = false;
    EntityStateMachine_preDraw(self->states);
    func_00377EF8(self->transmitter, (Matrix *)self->targetMatrix);
    func_00377E78(self->transmitter);
}
