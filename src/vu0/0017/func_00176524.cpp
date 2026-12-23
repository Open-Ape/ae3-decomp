/* matching device: -mvu0-use-vf1-vf31 for the offset from the tracked object. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the handle lookup, model access and four-byte array stride. */
struct Name {
    s128 lo, hi;
};
struct Value;
typedef Value *Item;
struct Part;
struct Slots {
    u8 pad[8];
    Part *(*find)(Part *, s128);
    u8 pad0C[0x38 - 0xC];
    Item *(*items)(Part *, s32 *);
};
struct Part { Slots *vt; u8 pad04[0x2C]; Vec position; };
struct Handle { Part *ptr; s32 generation; };
struct Body { u8 pad[0x40]; s128 position; };
struct Actor {
    u8 pad[0x14];
    Body *body;
    u8 pad18[0xBC - 0x18];
    f32 time;
    u8 padC0[0x10];
    Name key;
    bool keyEmpty() const { return equalHalf(key.lo, 0) && equalHalf(key.hi, 0); }
    u8 padF0[0x40];
    Name sound;
    s32 state;
    Item *items;
    s32 count;
    u8 pad15C[0x1F4 - 0x15C];
    f32 delay;
    u8 pad1F8[0x270 - 0x1F8];
    s32 track, channel;
};
struct Callback;
struct Context;
struct Vtable {
    u8 pad[0x18];
    s32 (*notify)(Callback *, Context *, void *);
    u8 pad1C[0x40 - 0x1C];
    s32 (*step)(Callback *, Callback **);
};
struct Callback { Vtable *vt; };
struct Context { void *data; Callback *listener; };
struct Self {
    u8 pad[4];
    bool pending;
    u8 pad05[3];
    Actor *actor;
    u8 pad0C[0x4F8 - 0xC];
    Callback *action;
    u8 pad4FC[0x570 - 0x4FC];
    Vec offset;
    u8 pad580[0x1C];
    bool flag, active;
    u8 pad59E[0x630 - 0x59E];
    u8 tracker[0x28];
    Handle source;
    u8 pad660[0x80];
    bool reset;
};
struct Matrix { s128 rows[4]; };
extern "C" {
extern s128 D_006CE780;
extern u8 D_006354E9, D_006354E0;
extern f32 D_00635488;
void func_0017FEA0(void *, const s128 *);
Part *entities_find_0020B130(const Name *);
void *EntityHandle_assign(Handle *, Part *);
s32 EntityHandle_isValid(Handle *);
Part *func_0020B468(Handle *);
void func_00174CB0(Self *);
Matrix *func_00275FF8(Body *);
s32 func_0018BFA4(void *, Matrix *);
s32 func_0018C12C(s32 *, Name *, s128 *, f32);

s32 func_00176524(Self *self, Context *ctx)
{
    self->reset = false;
    s128 position = self->actor->body->position;
    func_0017FEA0(self->tracker, &position);
    if (self->pending) {
        Actor *actor = self->actor;
        Name *key = &actor->key;
        if (!actor->keyEmpty()) {
            Handle *source = &self->source;
            EntityHandle_assign(source, entities_find_0020B130(key));
            if (EntityHandle_isValid(source)) {
                s128 pos = self->actor->body->position;
                Vec origin = func_0020B468(source)->position;
                Item *existing = self->actor->items;
                self->offset = __builtin_mips5900_vsub(15, (Vec)pos, origin, origin);
                if (!existing) {
                    Part *part = func_0020B468(source);
                    Part *child = part->vt->find(part, D_006CE780);
                    Item *items = child->vt->items(child, &self->actor->count);
                    Actor *owner = self->actor;
                    owner->items = new Item[owner->count];
                    for (s32 i = 0; i < self->actor->count; ++i)
                        self->actor->items[i] = items[i];
                }
            }
        }
    }
    bool flag = false;
    if (D_006354E9)
        flag = !D_006354E0;
    self->flag = flag;
    self->active = true;
    self->action->vt->step(self->action, &self->action);
    ctx->listener->vt->notify(ctx->listener, ctx, ctx->data);
    func_00174CB0(self);
    func_0018BFA4(&self->actor->track, func_00275FF8(self->actor->body));
    Actor *actor = self->actor;
    if (actor->delay != 0.0f) {
        actor->delay -= D_00635488;
        if (actor->delay < 0.0f) {
            Matrix *matrix = func_00275FF8(actor->body);
            func_0018C12C(&self->actor->channel, &self->actor->sound, &matrix->rows[3], 1.0f);
            self->actor->delay = 0.0f;
        }
    }
    self->actor->time -= D_00635488;
    self->pending = false;
    return 0;
}
}
