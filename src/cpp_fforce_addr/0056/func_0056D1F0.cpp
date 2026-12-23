/* matching device: -fforce-addr keeps the key address across the empty test. */
/* Field and task names are inferred from the call sites. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef float Floats __attribute__((vector_size(16)));

/* Compares four words with zero and packs the result into the low 64 bits. */
static inline u64 zeroMask(u128 v)
{
    Words mask = __builtin_mips5900_pceqw((Words)v, (Words)(u128)0);
    Halves packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)mask);
    u128 full = (u128)packed;
    return full;
}

static inline s32 zero(u128 v)
{
    u64 n = ~zeroMask(v);
    s32 result;
    /* matching device: test all 64 bits before converting to a Boolean. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

/* As zero; the test of the inverted mask stays a real comparison, so the loads around it keep their order. */
static inline s64 zeroFirst(u128 v)
{
    u64 n = ~zeroMask(v);
    s64 result = 0;
    if (n == 0) {
        result = 1;
        n = 1; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

struct Key {
    u128 a, b;
    bool emptyFirst() const { return zeroFirst(a) && zero(b); }
    bool empty() const { return zero(a) && zero(b); }
};

struct Entry;
struct Data { u8 pad[0x40]; s128 a, b; };
struct State { u8 pad[0x20]; Key key; };
struct Param { u8 pad[0x10]; Key key; };
struct Owner { void *vt; Param *param; State *state; u8 pad[8]; Data *data; };
struct Task;
struct TaskVt { void *slot0; void (*destroy)(Task *); };
struct Task { TaskVt *vt; };
struct Object;
struct ObjectVt { void (*init)(Object *, Param *); void *slot1; Object *(*create)(Object *, s128); };
struct Object { ObjectVt *vt; };
struct Step {
    void *vt;
    Owner *owner;
    Task *task;
    Key key;
    char handle[8];
    Object *object;
};

extern "C" {
extern Key D_007075C0, D_007075F0, D_00707610;
extern s128 D_007075E0;
extern u8 D_007075B0[];
Entry *entities_find_0020B130(const Key *);
void *EntityHandle_assign(void *, void *);
s32 func_0020B468(char *);
s32 EntityHandle_isValid(void *);
s32 func_00315ADC(s32, s32, s128, s128, s32, s32, s32, s32);
s32 func_003161B8(void *, s32, u8, u8);
void *_Znwj(u32);
void func_0056D460(Task *self, s32 owner, void *name, s32 object, s32 source, s32 params, u8 flag);
}

extern "C" s32 func_0056D1F0(Step *self, s32 arg)
{
    Owner *owner = self->owner;
    Data *data = owner->data;
    State *state = owner->state;
    if (self->key.emptyFirst())
        return 0;
    if (!self->task) {
        char *handle = self->handle;
        EntityHandle_assign(handle, entities_find_0020B130(&self->key));
        if (!EntityHandle_isValid(handle)) {
            s128 b = data->b;
            s128 a = data->a;
            Key next;
            next.a = D_007075C0.a;
            next.b = D_007075C0.b;
            func_00315ADC((s32)&state->key, (s32)&next, a, b, 0, 0, 0, 0);
            return 2;
        }
        Object *source = (Object *)func_0020B468(handle);
        Object *object = source->vt->create(source, D_007075E0);
        self->object = object;
        object->vt->init(object, owner->param);
        Task *task = (Task *)_Znwj(0x5C);
        func_0056D460(task, (s32)owner, 0, (s32)self->object, 0, 0, 0);
        if (self->task)
            self->task->vt->destroy(self->task);
        self->task = task;
    }

    if (func_003161B8(&self->task, arg, 0, 0)) {
        if (state->key.empty()) {
            Param *param = owner->param;
            /* matching device: read the two vectors through a restricted pointer, independent of the first key copy. */
            Data *__restrict view = data;
            Key current, next;
            s128 b = view->b;
            s128 a = view->a;
            /* matching device: access the first key as signed quadwords to order its loads and stores. */
            s128 currentA = *(s128 *)&param->key.a;
            *(s128 *)&current.a = currentA;
            s128 nextA = D_007075F0.a;
            s128 nextB = D_007075F0.b;
            s128 currentB = *(s128 *)&param->key.b;
            *(s128 *)&current.b = currentB;
            /* matching device: store the second key as vectors, behind the two vector reads. */
            *(Floats *)&next.a = (Floats)nextA;
            *(Floats *)&next.b = (Floats)nextB;
            s32 name = (s32)D_007075B0;
            func_00315ADC((s32)&current, (s32)&next, a, b, 0, name, name, name);
        } else {
            s128 b = data->b;
            s128 a = data->a;
            Key next;
            next.a = D_00707610.a;
            next.b = D_00707610.b;
            func_00315ADC((s32)&state->key, (s32)&next, a, b, 0, 0, 0, 0);
        }
        return 2;
    }
    return 0;
}
