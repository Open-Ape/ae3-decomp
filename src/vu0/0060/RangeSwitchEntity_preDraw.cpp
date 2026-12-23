/* matching device: -mvu0-use-vf1-vf31 enables the vector transforms. */
#include "game/entity/RangeSwitchEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline s32 Eq128(s128 a, s128 b)
{
    u64 different = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test all four packed lanes with one unsigned comparison. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline s32 IsZero(s128 a, s128 b = 0)
{
    s128 equal = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce all four comparison masks to a scalar flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

/* Names are compared as two consecutive 16-byte values. */
typedef int Words __attribute__((vector_size(16)));
struct None {
    Words q[2];
    None() { q[0] = (Words)(s128)0; q[1] = (Words)(s128)0; }
};

struct Name {
    s128 lo, hi;
    bool operator==(const Name &o) const { return Eq128(lo, o.lo) && Eq128(hi, o.hi); }
    bool operator!=(const Name &o) const { return !(*this == o); }
};

struct Matrix {
    f32 m[4][4];
    const Vec &row(s32 i) const { return *(const Vec *)m[i]; }
} __attribute__((aligned(16)));

struct Rows { s128 row[4]; };
struct Value { u8 pad[4]; bool set; };
struct Model { u8 pad[0x30]; bool active; };
struct Switch { s32 words[4]; };

/* matching device: these prototypes use the local types; some differ from the matched definitions: 0026B5B4 and
   006058FC (result or argument type), 00359E74 and 0035A17C (128-bit integer instead of vector or string). */
extern "C" {
extern const char D_0071B5A0[], D_0071B5B0[], D_0071B5C8[], D_0071B5D8[], D_0071B5E8[], D_0071B5F8[], D_0071B590[],
    D_0071B608[], D_0071B618[], D_0071B100[], D_0071B198[];
extern s128 D_0071B200;
void func_00381ACC(Switch *);
s32 func_00381A78(Switch *);
s32 func_00381A94(Switch *);
s32 func_00381AB0(Switch *);
Name Octaword_fromText(const char *);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, s128);
void func_0028572C(s32, s128, const Matrix &, s128, void *, s32);
void EntityStateMachine_preDraw(void *);
void func_0026B5B4(Matrix *, Model *, s32);
Matrix *func_0037A1CC(void *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00267F8C(Model *, Matrix *);
Entity *entities_find_0020B150(const Name *);
s128 func_0035A17C(const Name *);
void *func_00268A50(Model *);
void func_002460A0(void *, void *);
void *func_002689F8(Model *);
void func_00285C44(void *, void *, s32, s32);
s32 isDebugDisplayOn();
void func_00285C7C(void *, s32);
void func_00384EF8(void *, Matrix *, void *);
void func_00383024(void *);
}

static inline bool named(const RangeSwitchEntity *self, const Name &o) { return Eq128(self->settings.touchMeaning.lo, o.lo) && Eq128(self->settings.touchMeaning.hi, o.hi); }
static inline bool inState(const RangeSwitchEntity *self, const Name &o) { return Eq128(self->settings.state.lo, o.lo) && Eq128(self->settings.state.hi, o.hi); }
static inline bool seenBy(const RangeSwitchEntity *self, const Name &o) { return Eq128(self->settings.visibleTrigger.lo, o.lo) && Eq128(self->settings.visibleTrigger.hi, o.hi); }
static inline bool seenBy(const RangeSwitchEntity *self, const None &o) { return IsZero(self->settings.visibleTrigger.lo, (s128)o.q[0]) && IsZero(self->settings.visibleTrigger.hi, (s128)o.q[1]); }
static inline bool named(const RangeSwitchEntity *self, const None &o) { return IsZero(self->settings.touchMeaning.lo, (s128)o.q[0]) && IsZero(self->settings.touchMeaning.hi, (s128)o.q[1]); }
static inline bool unseenBy(const RangeSwitchEntity *self, const None &o) { return !seenBy(self, o); }
static inline bool isRoot(const RangeSwitchEntity *self) { return IsZero(self->settings.parent.lo) && IsZero(self->settings.parent.hi); }
static inline bool powered(RangeSwitchEntity *self, s32 on) { return on && func_00381AB0((Switch *)&self->activity); }
static inline s32 unlocked(RangeSwitchEntity *self, Value *value)
{
    s32 on = 0;
    if (value->set)
        on = func_00381AB0((Switch *)&self->activity) != 0;
    return on;
}
static inline void show(RangeSwitchEntity *self, s32 on)
{
    if (!self->f880 && self->model)
        ((Model *)self->model)->active = powered(self, on);
}

extern "C" s32 func_006058FC(RangeSwitchEntity *);

static inline Vec transform(Vec x, Vec y, Vec z, Vec w, Vec p)
{
    Vec v = __builtin_mips5900_vmulbc(15, x, p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, y, p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, z, p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, w, p, 8, v);
}

static inline bool findMatrix(Entity *object, u128 point, Matrix *out) { return object->getMatrix(point, out); }

static inline Matrix rotation(s128 q)
{
    Matrix tmp;
    func_00441F40(&tmp);
    return *func_00359E74(&tmp, q);
}

static inline void multiply(Matrix *out, const Matrix &a, const Matrix &b)
{
    func_00441F40(out);
    func_00441F70(out, &a, &b);
}

extern "C" void RangeSwitchEntity_preDraw(RangeSwitchEntity *self)
{
    self->touched = false;
    ++self->frames;
    if (self->trigger.always)
        self->trigger.on = 1;
    else
        self->trigger.on = self->trigger.next;
    func_00381ACC((Switch *)&self->activity);
    s32 ready = func_006058FC(self);
    if (func_00381A78((Switch *)&self->activity) && ready) {
        Name *name = (Name *)&self->settings.touchMeaning;
        /* The name constructors are conditional even though the final result is discarded. */
#ifdef VERSION_SCPS_15096
        (void)(named(self, None()) ||
               named(self, Octaword_fromText(D_0071B5A0)) ||
               named(self, Octaword_fromText(D_0071B5C8)) ||
               named(self, Octaword_fromText(D_0071B5D8)) ||
               named(self, Octaword_fromText(D_0071B5E8)) ||
               named(self, Octaword_fromText(D_0071B5F8)) ||
               named(self, Octaword_fromText(D_0071B590)) ||
               named(self, Octaword_fromText(D_0071B608)) ||
               named(self, Octaword_fromText(D_0071B618)));
#else
        (void)(named(self, None()) ||
               named(self, Octaword_fromText(D_0071B5A0)) ||
               named(self, Octaword_fromText(D_0071B5B0)) ||
               named(self, Octaword_fromText(D_0071B5C8)) ||
               named(self, Octaword_fromText(D_0071B5D8)) ||
               named(self, Octaword_fromText(D_0071B5E8)) ||
               named(self, Octaword_fromText(D_0071B5F8)) ||
               named(self, Octaword_fromText(D_0071B590)) ||
               named(self, Octaword_fromText(D_0071B608)) ||
               named(self, Octaword_fromText(D_0071B618)));
#endif
        if (*name != Octaword_fromText(D_0071B5C8)) {
            if (self->settings.box) {
                if (!inState(self, Octaword_fromText(D_0071B100)))
                    func_0028572C(1, *(s128 *)&self->boxPosition, rotation(*(s128 *)&self->boxRotation), (s128)self->boxSize, self, 0);
            }
        }
    }
    EntityStateMachine_preDraw(self->touchStates);
    EntityStateMachine_preDraw(self->states);
    EntityStateMachine_preDraw(self->extraStates);
    if (inState(self, Octaword_fromText(D_0071B198))) {
        Matrix m;
        func_0026B5B4(&m, (Model *)self->model, 0);
        self->position = transform(m.row(0), m.row(1), m.row(2), m.row(3), unit);
    } else {
        self->position = transform(((Matrix *)self->world)->row(0), ((Matrix *)self->world)->row(1), ((Matrix *)self->world)->row(2), ((Matrix *)self->world)->row(3), unit);
    }
    if (self->model) {
        Name *parent = (Name *)&self->settings.parent;
        if (isRoot(self)) {
            Matrix m;
            multiply(&m, *(Matrix *)self->world, *func_0037A1CC(&self->start));
            /* matching device: the volatile read keeps the first row load ahead of the other three. */
            s128 x = *(volatile s128 *)&m;
            s128 y = ((Rows &)m).row[1];
            s128 z = ((Rows &)m).row[2];
            s128 w = ((Rows &)m).row[3];
            ((Rows *)self->modelMatrix)->row[0] = x;
            ((Rows *)self->modelMatrix)->row[1] = y;
            ((Rows *)self->modelMatrix)->row[2] = z;
            ((Rows *)self->modelMatrix)->row[3] = w;
            func_00267F8C((Model *)self->model, &m);
        } else {
            Entity *node = entities_find_0020B150(parent);
            if (node) {
                Matrix m;
                func_00441F40(&m);
                if (findMatrix(node, func_0035A17C((Name *)&self->settings.parentPoint), &m)) {
                    func_00267F8C((Model *)self->model, &m);
                    *(Matrix *)self->world = m;
                }
            }
        }
        show(self, func_00381AB0((Switch *)&self->activity));
        Name *visibility = (Name *)&self->settings.visibleTrigger;
        if (unseenBy(self, None()))
            show(self, unlocked(self, (Value *)entities_find_0020B150(visibility)->query(D_0071B200)));
        if (ready && func_00381A94((Switch *)&self->activity))
            func_002460A0(func_00268A50((Model *)self->model), self);
        if (func_00381A78((Switch *)&self->activity) && ready) {
            func_00285C44(func_002689F8((Model *)self->model), self, -1, 0);
            if (isDebugDisplayOn())
                func_00285C7C(func_002689F8((Model *)self->model), -1);
        }
    }
    if (self->shapes && func_00381AB0((Switch *)&self->activity))
        func_00384EF8(self->shapes, (Matrix *)self->world, self);
    if (self->snap)
        func_00383024(self->snap);
}
