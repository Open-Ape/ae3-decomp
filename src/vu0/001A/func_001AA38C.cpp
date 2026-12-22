/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Vector { Vec v; };
struct Point { u128 q; };
struct Name { u128 lo, hi; };

/* matching device: compare with the packed builtin and keep the three mask steps together. */
static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool operator==(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}
static inline bool operator!=(const Name &a, const Name &b) { return !(a == b); }

/* Reads the packed row into a vector register. */
struct Row {
    u128 q;
    Vec get() const { u128 t = q; return (Vec)t; }
};
struct Matrix {
    Row x, y, z, pos;
    Matrix();
};
struct Handler { const void *table; };
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 count;
    void *get(s32 i) const { return i >= 0 && i < count ? entries[i] : 0; }
};

/* Layouts inferred from the target checks, the clip starts and the side step. */
struct Settings { u8 pad[0x1F8]; f32 accel, friction, limit; };
struct Model { u8 pad[0x40]; Vector position, direction; };
struct Entry { u8 pad[0x30]; Point position; };
struct Hit { u8 pad[0x2C]; bool active; u8 gap[3]; };
struct Brain;
struct BrainOps { s32 (*mode)(Brain *); };
struct Brain { BrainOps *ops; };
struct Tracker { u8 pad[0x10]; bool active; };
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};
struct Actor {
    void *unused;
    s32 id;
    u8 pad8[0x34 - 8];
    Settings *settings;
    Model *model;
    u8 pad3C[0xB0 - 0x3C];
    Table *clips;
    u8 padB4[0x3A0 - 0xB4];
    void *area;
    u8 pad3A4[0x640 - 0x3A4];
    State state;
    u8 pad66C[8];
    Handler *handler;
    u8 pad678[8];
    u8 steps[0x7A0 - 0x680];
    Brain *brain;
    u8 pad7A4[0x10];
    f32 delay;
    s32 lost;
    u8 pad7BC[9];
    bool behind;
    u8 pad7C6[2];
    f32 speed;
    u8 pad7CC[8];
    f32 roll, heading;
    u8 pad7DC[0x810 - 0x7DC];
    Matrix matrix;
    u8 pad850[0x1A88 - 0x850];
    Tracker tracker;
    u8 pad1A99[0x3EFC - 0x1A99];
    u8 effect[4];
};

extern "C" {
extern f32 D_00635488;
extern Name D_00734760, D_00734780;
extern const Name D_006D4170;
extern const void *D_006AC558, *D_006AC548;
extern s8 D_00734940, D_00734948;
extern Handler D_00734950, D_00734958;
s32 func_0018B2C4(void *, const Point *);
s32 func_0018B5E8(void *, s32);
void func_0018BFA4(void *, const Matrix *);
Vec func_001A8C78(Actor *);
void func_001AA1E8(Actor *);
void func_001ACCD8(Tracker *);
Entry *func_00221644();
const Name *func_00275D5C(Model *, s32);
const Matrix *func_00275FF8(Model *);
void func_00276234(Model *, const Vector *);
void func_00276538(Model *, Vec);
Matrix func_00277E6C(Model *, const Name *);
void func_0029023C(Hit *, Vec, u128, s32, s32, s32);
f32 func_00359E48(u128);
Matrix *func_00359F44(Matrix *, const Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}

static inline f32 lowWord(Vec v)
{
    f32 result;
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return lowWord(d);
}

static inline f32 absolute(f32 value)
{
    f32 result;
    /* matching device: the helper keeps abs.s next to its compare and out of the branch delay slot. */
    asm("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

static inline Vec unitVector(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline Vec transform(const Matrix &m, Vec p, Vec w)
{
    Vec t = p;
    t = __builtin_mips5900_vmulbc(15, m.x.get(), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y.get(), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.z.get(), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.pos.get(), w, 8, t);
}

static inline Vec forward()
{
    Vec v;
    /* matching device: the two masked writes define all four lanes before use. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

/* Replaces the W lane while keeping X, Y and Z. */
static inline Vec withW(Vec v, f32 w)
{
    Words zw;
    /* matching device: pack Z with W in a general register before copying X and Y. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Matrix inverse(const Matrix &m)
{
    Matrix result;
    return *func_00359F44(&result, &m);
}

static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = pack(c, 0.0f, -s, 0.0f);
    u128 y = (u128)func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = (u128)func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 pos = (u128)func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x.q = x;
    m.y.q = y;
    m.z.q = z;
    m.pos.q = pos;
    return Matrix(m);
}

static inline Matrix markCenter(Model *model)
{
    Name key = D_006D4170;
    return func_00277E6C(model, &key);
}

static inline void accelerate(f32 &speed, f32 x, f32 amount)
{
    f32 value = speed;
    speed = x < 0.0f ? value - amount : value + amount;
}

static inline void slowDown(f32 &speed, f32 amount)
{
    if (absolute(speed) < amount)
        speed = 0.0f;
    else
        speed = speed >= 0.0f ? speed - amount : speed + amount;
}

/* The handler address is formed next to the stores, so it is a template argument. */
template <Handler *handler> static inline void start(Actor *self, s32 clip)
{
    State *state = &self->state;
    state->item = self->clips->get(clip);
    state->timer = 0;
    state->flag = false;
    state->active = true;
    self->handler = handler;
    func_0018B5E8(self->steps, 3);
}

extern "C" s32 func_001AA38C(Actor *self)
{
    bool inside = false;
    if (self->area) {
        Point point = func_00221644()->position;
        inside = func_0018B2C4(self->area, &point) != 0;
    }
    bool stunned = self->brain->ops->mode(self->brain) == 0x29;
    /* matching device: one variable for the difference and its squared length keeps it in vf1 across the call. */
    Vec d = self->model->position.v;
    d = __builtin_mips5900_vsub(15, d, func_001A8C78(self), d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 distance = __builtin_sqrtf(lowWord(d));

    if (inside && !stunned && distance < 100.0f) {
        if (self->behind)
            self->tracker.active = false;
        else
            func_001ACCD8(&self->tracker);
        if (self->behind && *func_00275D5C(self->model, 0) != D_00734780) {
            if (!D_00734940) {
                D_00734950.table = &D_006AC558;
                D_00734940 = 1;
            }
            start<&D_00734950>(self, 23);
        }
        self->lost = 0;
    } else {
        self->tracker.active = false;
    }

    if (self->delay >= 0.0f) {
        self->delay -= D_00635488;
        if (self->delay < 0.0f) {
            Hit hit;
            Matrix center = markCenter(self->model);
            u128 from = center.pos.q;
            func_0029023C(&hit, func_001A8C78(self), from, self->id, 3, 0);
            if (distance < 100.0f || hit.active) {
                self->delay = 0.5f;
            } else {
                if (!D_00734948) {
                    D_00734958.table = &D_006AC548;
                    D_00734948 = 1;
                }
                start<&D_00734958>(self, self->behind ? 23 : 7);
            }
        }
    }

    Matrix m = self->matrix;
    Vec origin = withW(self->model->position.v, 1.0f);
    m.pos.q = (u128)origin;
    m = inverse(m);
    Vec local = transform(m, func_001A8C78(self), unit);
    Vec axisX = unitVector((Vec)self->matrix.x.q);
    u128 side = (u128)axisX;
    f32 x = lowWord(local);
    if (absolute(x) > 5.0f && *func_00275D5C(self->model, 0) != D_00734760
        && *func_00275D5C(self->model, 0) != D_00734780) {
        accelerate(self->speed, x, self->settings->accel);
    } else {
        slowDown(self->speed, self->settings->friction);
    }
    f32 limit = self->settings->limit;
    if (self->speed != 0.0f && absolute(self->speed) > limit)
        self->speed = self->speed < 0.0f ? -limit : limit;

    Vector position;
    position.v = add(self->model->position.v, scale(scale((Vec)side, self->speed), D_00635488));
    func_00276234(self->model, &position);
    func_001AA1E8(self);
    Vec offset = sub(func_001A8C78(self), self->model->position.v);
    u128 delta = (u128)offset;
    self->behind = dot((Vec)delta, self->model->direction.v) < 0.0f;
    if (*func_00275D5C(self->model, 0) != D_00734760)
        self->heading = func_00359E48(delta);
    func_0018BFA4(self->effect, func_00275FF8(self->model));
    Matrix turn = rotationY(self->roll);
    Vec axis = forward();
    func_00276538(self->model, transform(turn, axis, axis));
    return 0;
}
