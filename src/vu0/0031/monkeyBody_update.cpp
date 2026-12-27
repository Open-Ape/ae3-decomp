/* Per-frame update of a character's body: aims the upper joints and the head, applies the queued joint turns, works
   out the velocity and the line of sight, and fades the values that follow the aim. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layouts and names are inferred from this function, its callees and its callers. */
/* matching device: vector members make the compiler read the model after the name is stored. */
struct Name { Vec lo, hi; };
struct Matrix { s128 x, y, z, w; };
struct Model {
    u8 pad0[0x40];
    Vec position;
    Vec direction;
};
struct Turn {
    Matrix upper, lower;
    bool active, settled;
    f32 angle;
    bool turned() const { return angle != 0.0f; }
};
/* One queued joint change: the joint number and the matrix to apply. */
struct Item { s32 id; s128 rows[4]; };

inline void destroy(Item *) {}
struct Iter {
    Item *cur;
    Iter() {}
    explicit Iter(Item *const &p) : cur(p) {}
    Item &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Item *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }
inline int operator-(const Iter &a, const Iter &b) { return a.base() - b.base(); }
struct false_type {};
template <class I> inline void destroy_aux(I first, I last, false_type)
{
    for (; first != last; ++first) destroy(&*first);
}
template <class I> inline void destroy_range(I first, I last)
{
    destroy_aux(first, last, false_type());
}
template <class T> inline T *copy_items(T *first, T *last, T *out)
{
    for (int n = last - first; n > 0; --n) { *out = *first; ++first; ++out; }
    return out;
}
inline Iter copy_range(Iter first, Iter last, Iter out)
{
    return Iter(copy_items(first.base(), last.base(), out.base()));
}
struct Items {
    Item *start, *finish, *capacity;
    Iter begin() const { return Iter(start); }
    Iter end() const { return Iter(finish); }
    u32 size() const { return end() - begin(); }
    bool empty() const { return size() == 0; }
    void erase(Iter first, Iter last)
    {
        Iter i(copy_range(last, end(), first));
        destroy_range(i, end());
        finish = finish - (last - first);
    }
    void clear() { erase(begin(), end()); }
};
struct Object {
    s128 previous;
    Items turns;
    u8 pad1C[0x64];
    u8 timer[0x50];
    f32 limit;
    void apply(Model *model);
};
struct Params {
    u8 pad0[0x35C];
    f32 rate;
    u8 pad360[0xC];
    f32 full, gain;
};
struct Body {
    Object *object;
    u8 pad4[4];
    Params *params;
    u8 padC[8];
    Model *model;
    Turn *turn;
    u8 pad1C[4];
    void *target;
    void *head;
    u8 pad28[0xC];
    s32 *sound;
    u8 pad38[8];
    s32 mode;
    f32 aim, reach, shown;
    u8 fired;
    s128 velocity;
};

extern "C" {
extern const Name D_007063B0, D_007063D0, D_007063F0;
extern f32 game_pictureTime;
extern u8 D_00696D04;
void Puppet_update(Model *);
s128 senses_getTarget(void *);
/* matching device: same registers as the matched definition, which names the vectors with a float or word type. */
void MonkeyLookTurn_update(Turn *, s128, s128, s128);
void monkeyBody_turnJoint(Body *, const Name *, const Matrix *);
Matrix *Puppet_getLocalMatrices(Model *);
void Puppet_onLocalMatricesChanged(Model *);
Vec *monkeyBody_multiplyTurns(Item *, Item *, u32);
void Puppet_updateSimulations(Model *);
u8 Puppet_isOnScreen(Model *, s32);
Matrix Puppet_markMatrixByName(Model *, const Name *);
void senses_update(void *, s128, s128);
s32 monkeyEvent_chooseKind(u8, s32 *, f32);
void monkeyEvents_update(void *, s128, s128, s32);
#ifdef VERSION_SCPS_15096
void MonkeyBodyState_update(Object *, Model *, bool);
#else
void MonkeyBodyState_update(Object *, Model *, s32, bool);
#endif
void MonkeyGadget_passTime(s32 *);
void MonkeyTransmitter_countDown(void *);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline s128 raw(Vec v) { return (s128)v; }
static inline s128 setY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }
static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.w, p, 8, t);
}
/* The point the matrix moves the origin to. The first row is read before the constant, which lets the compiler load
   all rows ahead of the products. */
static inline Vec origin(const Matrix &m)
{
    Vec x = (Vec)m.x;
    Vec p = unit;
    Vec t;
    t = __builtin_mips5900_vmulbc(15, x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.w, p, 8, t);
}
static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}
static inline Vec UnitZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return v;
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: fixed operand order for min.s. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    /* matching device: fixed operand order for max.s. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Applies the queued joint turns and empties the queue. */
inline void Object::apply(Model *model)
{
    if (turns.size() == 0)
        return;
    Matrix *joints = Puppet_getLocalMatrices(model);
    monkeyBody_multiplyTurns(turns.start, turns.finish, (u32)joints);
    Puppet_onLocalMatricesChanged(model);
    turns.clear();
}

extern "C" void monkeyBody_update(Body *self)
{
    Puppet_update(self->model);
    Vec position = self->model->position;
    Vec direction = self->model->direction;
    MonkeyLookTurn_update(self->turn, raw(position), raw(direction), senses_getTarget(self->target));
    if (self->turn->turned()) {
        {
            Name bone = D_007063B0;
            monkeyBody_turnJoint(self, &bone, &self->turn->upper);
        }
        {
            Name bone = D_007063D0;
            monkeyBody_turnJoint(self, &bone, &self->turn->lower);
        }
    }

    self->object->apply(self->model);
    Puppet_updateSimulations(self->model);
    self->velocity = raw(scale(sub((Vec)self->model->position, (Vec)self->object->previous), 1.0f / game_pictureTime));

    s128 eye;
    Vec sight;
    if (Puppet_isOnScreen(self->model, 0)) {
        Name nose = D_007063F0;
        Matrix m = Puppet_markMatrixByName(self->model, &nose);
        eye = raw(origin(m));
        sight = transform(m, UnitZ());
    } else {
        eye = raw(add((Vec)self->model->position, scale(UnitY(), 7.0f)));
        sight = (Vec)self->model->direction;
    }
    s128 level = setY(raw(self->model->position), getY(eye));
    senses_update(self->target, eye, raw(sight));
    /* matching device: the fade value is read before the sound. */
    f32 shown = self->shown;
    s32 sound = monkeyEvent_chooseKind(self->fired, self->sound, shown);
    monkeyEvents_update(self->head, level, senses_getTarget(self->target), sound);

    if (D_00696D04)
        self->aim = self->params->full;
    else if (0.0f < self->aim)
        self->aim = smaller(self->aim + self->params->gain * game_pictureTime, self->params->full);
    else
        self->aim = self->params->full * 0.5f;
    if (0.0f < self->reach)
        self->reach = smaller(self->reach + self->params->rate * game_pictureTime, self->object->limit);
    if (0.0f < self->shown)
        self->shown = larger(self->shown - self->params->rate * game_pictureTime, 0.0f);
#ifdef VERSION_SCPS_15096
    MonkeyBodyState_update(self->object, self->model, 0.0f < self->shown);
#else
    MonkeyBodyState_update(self->object, self->model, self->mode, 0.0f < self->shown);
#endif
    if (self->sound)
        MonkeyGadget_passTime(self->sound);
    MonkeyTransmitter_countDown(self->object->timer);
    self->fired = 0;
}
