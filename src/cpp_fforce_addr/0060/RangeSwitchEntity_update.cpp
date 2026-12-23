/* matching device: -Os -G0 -fforce-addr preserves register allocation and scheduling. */
#include "game/entity/RangeSwitchEntity.h"
#include "mmi.h"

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
        bool empty = flag && EQ128_ZERO(b);
        return !empty;
    }
    bool empty() const { return EQ128_ZERO(a) && EQ128_ZERO(b); }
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
        return r && EQ128(b, hi);
    }
};

struct Model {
    u8 pad[0xFC];
    void *handle;
};
struct Matrix { s128 row[4]; };
struct Value { u8 pad[0x80]; s128 vector; };

extern "C" {
void EntityStateMachine_update(void **);
void func_0037B540(RangeSwitchEntity *, void *);
void func_00385368(void *, s32);
void *func_002716BC();
void func_00371424(void *, void *, s32);
f32 Timer_get(f32 *);
f32 func_0023CAE8(void *, s32);
void Timer_set(f32 *, f32);
f32 func_0023CAC8(void *, s32);
void func_0023C898(void *, f32);
void func_00268B04(Model *, f32);
s32 func_00381AB0(void *);
void *func_0023CAA4(void *, s32);
void func_0025E844(void *, f32, f32, Model *, s32, s32, Matrix *);
void func_00441F40(Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix *func_0037A1CC(void *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0038302C(void *);
Entity *entities_find_0020B150(const Name *);
extern const Name D_0071B650, D_0071B670, D_0071B690;
extern const s128 D_0071B6B0;
extern f32 D_00635488;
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
    func_0037B540(self, self->messages);
    if (self->settings.rememberA && self->trigger.on)
        func_00385368(&self->name, 1);
    if (self->settings.rememberB && self->trigger.on)
        func_00371424(func_002716BC(), &self->name, 1);

    if (self->model) {
        if (((Name *)&self->settings.animation)->nonempty(zero)) {
            void *handle = ((Model *)self->model)->handle;
            if (((Name *)&self->settings.animationMode)->copyAndCompare(loop, D_0071B650)) {
                if (Timer_get(&self->time) > func_0023CAE8(handle, 0)) {
                    f32 time = Timer_get(&self->time);
                    Timer_set(&wrapped, time - func_0023CAE8(handle, 0));
                    self->time = wrapped;
                }
            } else if (((Name *)&self->settings.animationMode)->copyAndCompare(once, D_0071B670)) {
                if (Timer_get(&self->time) > func_0023CAE8(handle, 0)) {
                    Timer_set(&clamped, func_0023CAE8(handle, 0));
                    self->time = clamped;
                }
            } else if (((Name *)&self->settings.animationMode)->copyAndCompare(value, D_0071B690) && !((Name *)&self->settings.animationSource)->empty()) {
                Entity *node = entities_find_0020B150((Name *)&self->settings.animationSource);
                if (node) {
                    Value *v = (Value *)node->query(D_0071B6B0);
                    if (v) {
                        Timer_set(&sampled, First(v->vector));
                        self->time = sampled;
                    }
                }
            }
            if (func_0023CAC8(handle, 0) != Timer_get(&self->time))
                func_0023C898(handle, Timer_get(&self->time));
            func_00268B04((Model *)self->model, Timer_get(&self->time));
            if (func_00381AB0(&self->activity)) {
                f32 delta = D_00635488;
                void *track = func_0023CAA4(handle, 0);
                f32 time = func_0023CAC8(handle, 0);
                func_0025E844(track, time - delta, delta, (Model *)self->model, 3, 0, (Matrix *)self->motionEvents);
            }
        }
    }

    Matrix *local = (Matrix *)self->local;
    EntityStateMachine_update((void **)self->extraStates);
    func_00441F40(&product);
    inverse = *func_00359F44(&product, (Matrix *)self->world);
    Matrix *base = func_0037A1CC(&self->transform);
    func_00441F40(&product);
    func_00441F70(&product, base, local);
    *(Matrix *)self->world = product;
    func_00441F40(&product);
    func_00441F70(&product, (Matrix *)self->world, &inverse);
    *(Matrix *)self->change = product;
    if (self->snap)
        func_0038302C(self->snap);
}
