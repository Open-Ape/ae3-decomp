/* matching device: -fforce-addr keeps the key address across the empty test. */
/* Field and task names are inferred from the call sites. */
#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef float Floats __attribute__((vector_size(16)));

/* As zero; the test of the inverted mask stays a real comparison, so the loads around it keep their order. */
static inline s64 zeroFirst(u128 v)
{
    u64 n = ~equalWords(v, 0);
    s64 result = 0;
    if (n == 0) {
        result = 1;
        n = 1; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

struct Key {
    u128 a, b;
    bool emptyFirst() const { return zeroFirst(a) && emptyName(b); }
    bool empty() const { return emptyName(a) && emptyName(b); }
};

struct Entry;
struct Data { u8 pad[0x40]; s128 a, b; };
struct State { u8 pad[0x20]; Key key; };
struct Param { u8 pad[0x10]; Key key; };
struct Owner { void *vt; Param *param; State *state; u8 pad[8]; Data *data; };
struct Task;
struct TaskVt { void *slot0; void (*destroy)(Task *); };
struct Task { TaskVt *vt; };
struct Step {
    void *vt;
    Owner *owner;
    Task *task;
    Key key;
    char handle[8];
    MonkeyHangerPart *object;
};

extern "C" {
extern Key D_007075C0, D_007075F0, D_00707610;
extern s128 D_007075E0; /* "monkey_hanger" */
extern u8 D_007075B0[];
Entry *entities_find(const Key *);
void *EntityHandle_assign(void *, void *);
s32 EntityHandle_get(char *);
s32 EntityHandle_isValid(void *);
s32 MonkeyEntity_createWithProcess(s32, s32, s128, s128, s32, s32, s32, s32);
s32 monkeyTask_update(void *, s32, u8, u8);
void *_Znwj(u32);
void monkey_HangingProcess_construct(Task *self, s32 owner, void *name, s32 object, s32 source, s32 params, u8 flag);
}

extern "C" s32 monkey_AirborneProcess_update(Step *self, s32 arg)
{
    Owner *owner = self->owner;
    Data *data = owner->data;
    State *state = owner->state;
    if (self->key.emptyFirst())
        return 0;
    if (!self->task) {
        char *handle = self->handle;
        EntityHandle_assign(handle, entities_find(&self->key));
        if (!EntityHandle_isValid(handle)) {
            s128 b = data->b;
            s128 a = data->a;
            Key next;
            next.a = D_007075C0.a;
            next.b = D_007075C0.b;
            MonkeyEntity_createWithProcess((s32)&state->key, (s32)&next, a, b, 0, 0, 0, 0);
            return 2;
        }
        Entity *source = (Entity *)EntityHandle_get(handle);
        MonkeyHangerPart *object = (MonkeyHangerPart *)source->query(D_007075E0);
        self->object = object;
        object->attach(owner->param);
        Task *task = (Task *)_Znwj(0x5C);
        monkey_HangingProcess_construct(task, (s32)owner, 0, (s32)self->object, 0, 0, 0);
        if (self->task)
            self->task->vt->destroy(self->task);
        self->task = task;
    }

    if (monkeyTask_update(&self->task, arg, 0, 0)) {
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
            MonkeyEntity_createWithProcess((s32)&current, (s32)&next, a, b, 0, name, name, name);
        } else {
            s128 b = data->b;
            s128 a = data->a;
            Key next;
            next.a = D_00707610.a;
            next.b = D_00707610.b;
            MonkeyEntity_createWithProcess((s32)&state->key, (s32)&next, a, b, 0, 0, 0, 0);
        }
        return 2;
    }
    return 0;
}
