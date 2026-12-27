/* matching device: -Os -G0 -fforce-addr preserves register allocation and scheduling. */
#include "game/entity/RangeSwitchEntity.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    int nonempty(volatile Name &zero) const
    {
        zero.a = 0;
        Words cmp = __builtin_mips5900_pceqw((Words)a, (Words)(u128)0);
        zero.b = 0;
        int flag;
        /* matching device: finish the test after the second empty-name store. */
        asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(cmp), "m"(zero.b));
        bool empty = flag && emptyName(b);
        return !empty;
    }
    bool empty() const { return emptyName(a) && emptyName(b); }
    bool copyAndCompare(Name &n, const Name &v) const
    {
        u128 lo = v.a, hi = v.b;
        Words cmp = __builtin_mips5900_pceqw((Words)a, (Words)lo);
        /* matching device: compare the low half before copying it. */
        asm("" : "+r"(lo) : "r"(cmp));
        n.a = lo;
        Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)cmp);
        s32 r;
        /* matching device: store the high half after packing the low comparison. */
        asm("sq %1,%0" : "=m"(n.b) : "r"(hi), "r"(packed));
        /* matching device: reduce the mask once both stores are complete. */
        asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(packed), "m"(n.b));
        return r && sameName(b, hi);
    }
};

struct Model {
    u8 pad[0xFC];
    void *handle;
};
struct Matrix { s128 row[4]; };

extern "C" {
void EntityStateMachine_update(void **);
void playEffectFromMessage(RangeSwitchEntity *, void *);
void flags_setInStage(void *, s32);
void *getGameValues();
void Variables_setNumber(void *, void *, s32);
f32 Timer_get(f32 *);
f32 Animator_getLength(void *, s32);
void Timer_set(f32 *, f32);
f32 Animator_getTime(void *, s32);
void Animator_setFirstTime(void *, f32);
void Model_setTime(Model *, f32);
s32 EntitySwitches_isDisplayOn(void *);
void *Animator_getMotionId(void *, s32);
void motionEvents_play(void *, f32, f32, Model *, s32, s32, Matrix *);
void Matrix_construct(Matrix *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
Matrix *EntityTransform_makeMatrix(void *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void SnapPlayer_update(void *);
Entity *entities_findByName(const Name *);
extern const Name D_0071B650, D_0071B670, D_0071B690;
extern const s128 D_0071B6B0; /* "ValueIfc" */
extern f32 game_pictureTime;
}

static inline f32 First(s128 v)
{
    /* matching device: transfer the low word through t7. */
    register f32 f asm("t7");
    /* matching device: take the low word of the selected vector. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

extern "C" void RangeSwitchEntity_update(RangeSwitchEntity *self)
{
    /* matching device: retain both empty-name stores. */
    volatile Name zero;
    Name loop, once, value;
    Matrix inverse, product;
    f32 wrapped, clamped, sampled;

    ++self->updates;
    EntityStateMachine_update((void **)self->touchStates);
    EntityStateMachine_update((void **)self->states);
    playEffectFromMessage(self, self->messages);
    if (self->settings.rememberA && self->trigger.on)
        flags_setInStage(&self->name, 1);
    if (self->settings.rememberB && self->trigger.on)
        Variables_setNumber(getGameValues(), &self->name, 1);

    if (self->model) {
        if (((Name *)&self->settings.animation)->nonempty(zero)) {
            void *handle = ((Model *)self->model)->handle;
            if (((Name *)&self->settings.animationMode)->copyAndCompare(loop, D_0071B650)) {
                if (Timer_get(&self->time) > Animator_getLength(handle, 0)) {
                    f32 time = Timer_get(&self->time);
                    Timer_set(&wrapped, time - Animator_getLength(handle, 0));
                    self->time = wrapped;
                }
            } else if (((Name *)&self->settings.animationMode)->copyAndCompare(once, D_0071B670)) {
                if (Timer_get(&self->time) > Animator_getLength(handle, 0)) {
                    Timer_set(&clamped, Animator_getLength(handle, 0));
                    self->time = clamped;
                }
            } else if (((Name *)&self->settings.animationMode)->copyAndCompare(value, D_0071B690) && !((Name *)&self->settings.animationSource)->empty()) {
                Entity *node = entities_findByName((Name *)&self->settings.animationSource);
                if (node) {
                    ValuePart *v = (ValuePart *)node->query(D_0071B6B0);
                    if (v) {
                        Timer_set(&sampled, First(v->value));
                        self->time = sampled;
                    }
                }
            }
            if (Animator_getTime(handle, 0) != Timer_get(&self->time))
                Animator_setFirstTime(handle, Timer_get(&self->time));
            Model_setTime((Model *)self->model, Timer_get(&self->time));
            if (EntitySwitches_isDisplayOn(&self->activity)) {
                f32 delta = game_pictureTime;
                void *track = Animator_getMotionId(handle, 0);
                f32 time = Animator_getTime(handle, 0);
                motionEvents_play(track, time - delta, delta, (Model *)self->model, 3, 0, (Matrix *)self->motionEvents);
            }
        }
    }

    Matrix *local = (Matrix *)self->local;
    EntityStateMachine_update((void **)self->extraStates);
    Matrix_construct(&product);
    inverse = *Matrix_invert(&product, (Matrix *)self->world);
    Matrix *base = EntityTransform_makeMatrix(&self->transform);
    Matrix_construct(&product);
    Matrix_multiply(&product, base, local);
    *(Matrix *)self->world = product;
    Matrix_construct(&product);
    Matrix_multiply(&product, (Matrix *)self->world, &inverse);
    *(Matrix *)self->change = product;
    if (self->snap)
        SnapPlayer_update(self->snap);
}
