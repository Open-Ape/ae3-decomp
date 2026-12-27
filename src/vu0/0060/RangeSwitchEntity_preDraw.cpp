/* matching device: -mvu0-use-vf1-vf31 enables the vector transforms. */
#include "game/entity/RangeSwitchEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline s32 IsZero(s128 a, s128 b = 0)
{
    return sameNameAsm2(a, b);
}

/* Names are compared as two consecutive 16-byte values. */
typedef int Words __attribute__((vector_size(16)));
struct None {
    Words q[2];
    None() { q[0] = (Words)(s128)0; q[1] = (Words)(s128)0; }
};

struct Name {
    s128 lo, hi;
    bool operator==(const Name &o) const { return sameName(lo, o.lo) && sameName(hi, o.hi); }
    bool operator!=(const Name &o) const { return !(*this == o); }
};

struct Matrix {
    f32 m[4][4];
    const Vec &row(s32 i) const { return *(const Vec *)m[i]; }
} __attribute__((aligned(16)));

struct Rows { s128 row[4]; };
struct Model { u8 pad[0x30]; bool active; };
struct Switch { s32 words[4]; };

/* matching device: these prototypes use the local types; some differ from the matched definitions: 0026B5B4 and
   006058FC (result or argument type), 00359E74 and 0035A17C (128-bit integer instead of vector or string). */
extern "C" {
extern const char D_0071B5A0[], D_0071B5B0[], D_0071B5C8[], D_0071B5D8[], D_0071B5E8[], D_0071B5F8[], D_0071B590[],
    D_0071B608[], D_0071B618[], D_0071B100[], D_0071B198[];
extern s128 D_0071B200; /* "Trigger" */
void EntitySwitches_takeMessages(Switch *);
s32 EntitySwitches_isSensorOn(Switch *);
s32 EntitySwitches_isCollisionOn(Switch *);
s32 EntitySwitches_isDisplayOn(Switch *);
Name Octaword_fromText(const char *);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void collision_addBox(s32, s128, const Matrix &, s128, void *, s32);
void EntityStateMachine_preDraw(void *);
void Model_getDrawMatrix(Matrix *, Model *, s32);
Matrix *EntityTransform_makeMatrix(void *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Model_setMatrix(Model *, Matrix *);
Entity *entities_findByName(const Name *);
s128 quadword_fromText(const Name *);
void *Model_getCollision(Model *);
void ModelCollision_submit(void *, void *);
void *Model_getShapes(Model *);
void SensorSet_submit(void *, void *, s32, s32);
s32 isDebugDisplayOn();
void SensorSet_draw(void *, s32);
void TrapShadow_draw(void *, Matrix *, void *);
void SnapPlayer_preDraw(void *);
}

static inline bool named(const RangeSwitchEntity *self, const Name &o) { return sameName(self->settings.touchMeaning.lo, o.lo) && sameName(self->settings.touchMeaning.hi, o.hi); }
static inline bool inState(const RangeSwitchEntity *self, const Name &o) { return sameName(self->settings.state.lo, o.lo) && sameName(self->settings.state.hi, o.hi); }
static inline bool seenBy(const RangeSwitchEntity *self, const Name &o) { return sameName(self->settings.visibleTrigger.lo, o.lo) && sameName(self->settings.visibleTrigger.hi, o.hi); }
static inline bool seenBy(const RangeSwitchEntity *self, const None &o) { return IsZero(self->settings.visibleTrigger.lo, (s128)o.q[0]) && IsZero(self->settings.visibleTrigger.hi, (s128)o.q[1]); }
static inline bool named(const RangeSwitchEntity *self, const None &o) { return IsZero(self->settings.touchMeaning.lo, (s128)o.q[0]) && IsZero(self->settings.touchMeaning.hi, (s128)o.q[1]); }
static inline bool unseenBy(const RangeSwitchEntity *self, const None &o) { return !seenBy(self, o); }
static inline bool isRoot(const RangeSwitchEntity *self) { return IsZero(self->settings.parent.lo) && IsZero(self->settings.parent.hi); }
static inline bool powered(RangeSwitchEntity *self, s32 on) { return on && EntitySwitches_isDisplayOn((Switch *)&self->activity); }
static inline s32 unlocked(RangeSwitchEntity *self, TriggerPart *value)
{
    s32 on = 0;
    if (value->on)
        on = EntitySwitches_isDisplayOn((Switch *)&self->activity) != 0;
    return on;
}
static inline void show(RangeSwitchEntity *self, s32 on)
{
    if (!self->f880 && self->model)
        ((Model *)self->model)->active = powered(self, on);
}

extern "C" s32 RangeSwitchEntity_needsCollision(RangeSwitchEntity *);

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
    Matrix_construct(&tmp);
    return *Matrix_fromQuaternion(&tmp, q);
}

static inline void multiply(Matrix *out, const Matrix &a, const Matrix &b)
{
    Matrix_construct(out);
    Matrix_multiply(out, &a, &b);
}

extern "C" void RangeSwitchEntity_preDraw(RangeSwitchEntity *self)
{
    self->touched = false;
    ++self->frames;
    if (self->trigger.fixed)
        self->trigger.on = 1;
    else
        self->trigger.on = self->trigger.next;
    EntitySwitches_takeMessages((Switch *)&self->activity);
    s32 ready = RangeSwitchEntity_needsCollision(self);
    if (EntitySwitches_isSensorOn((Switch *)&self->activity) && ready) {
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
                    collision_addBox(1, self->boxPosition, rotation(self->boxRotation), (s128)(Vec &)self->boxSize, self, 0);
            }
        }
    }
    EntityStateMachine_preDraw(self->touchStates);
    EntityStateMachine_preDraw(self->states);
    EntityStateMachine_preDraw(self->extraStates);
    if (inState(self, Octaword_fromText(D_0071B198))) {
        Matrix m;
        Model_getDrawMatrix(&m, (Model *)self->model, 0);
        self->position = transform(m.row(0), m.row(1), m.row(2), m.row(3), unit);
    } else {
        self->position = transform(((Matrix *)self->world)->row(0), ((Matrix *)self->world)->row(1), ((Matrix *)self->world)->row(2), ((Matrix *)self->world)->row(3), unit);
    }
    if (self->model) {
        Name *parent = (Name *)&self->settings.parent;
        if (isRoot(self)) {
            Matrix m;
            multiply(&m, *(Matrix *)self->world, *EntityTransform_makeMatrix(&self->start));
            /* matching device: the volatile read keeps the first row load ahead of the other three. */
            s128 x = *(volatile s128 *)&m;
            s128 y = ((Rows &)m).row[1];
            s128 z = ((Rows &)m).row[2];
            s128 w = ((Rows &)m).row[3];
            ((Rows *)self->modelMatrix)->row[0] = x;
            ((Rows *)self->modelMatrix)->row[1] = y;
            ((Rows *)self->modelMatrix)->row[2] = z;
            ((Rows *)self->modelMatrix)->row[3] = w;
            Model_setMatrix((Model *)self->model, &m);
        } else {
            Entity *node = entities_findByName(parent);
            if (node) {
                Matrix m;
                Matrix_construct(&m);
                if (findMatrix(node, quadword_fromText((Name *)&self->settings.parentPoint), &m)) {
                    Model_setMatrix((Model *)self->model, &m);
                    *(Matrix *)self->world = m;
                }
            }
        }
        show(self, EntitySwitches_isDisplayOn((Switch *)&self->activity));
        Name *visibility = (Name *)&self->settings.visibleTrigger;
        if (unseenBy(self, None()))
            show(self, unlocked(self, (TriggerPart *)entities_findByName(visibility)->query(D_0071B200)));
        if (ready && EntitySwitches_isCollisionOn((Switch *)&self->activity))
            ModelCollision_submit(Model_getCollision((Model *)self->model), self);
        if (EntitySwitches_isSensorOn((Switch *)&self->activity) && ready) {
            SensorSet_submit(Model_getShapes((Model *)self->model), self, -1, 0);
            if (isDebugDisplayOn())
                SensorSet_draw(Model_getShapes((Model *)self->model), -1);
        }
    }
    if (self->shapes && EntitySwitches_isDisplayOn((Switch *)&self->activity))
        TrapShadow_draw(self->shapes, (Matrix *)self->world, self);
    if (self->snap)
        SnapPlayer_preDraw(self->snap);
}
