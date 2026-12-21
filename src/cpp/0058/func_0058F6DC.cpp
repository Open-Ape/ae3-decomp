#include "common.h"

namespace {
/* Inferred from the action timer, the camera chain and the 0x38-byte table stride. */
struct Body { u8 pad[0x810]; s128 direction; };
struct Camera { u8 pad[0x34]; f32 zoom; };
struct Rig { u8 pad[0x148]; Camera *camera; };
struct Scene { u8 pad[8]; Rig *rig; };
struct Owner {
    u8 pad[4];
    Body *body;
    u8 pad08[0x4C];
    s32 count;
    u8 pad58[0x4C];
    s32 level;
    u8 padA8[12];
    s32 hits;
    f32 factors[5];
};
struct Action {
    u8 pad[0x20];
    Body *body;
    u8 pad24[8];
    Owner *owner;
    u8 pad30[16];
    s128 direction;
    s32 index;
    f32 elapsed;
    u8 pad58, active;
    s64 key;
};
struct Entry {
    u8 pad[8];
    s32 next;
    u8 pad0C[16];
    f32 start, duration;
    u8 pad24[20];
};
struct Request { s32 id; f32 time; s32 mode; };

static inline s32 limit(s32 hits)
{
    /* matching device: take the signed minimum in the low word and sign extend it. */
    register s32 words asm("t7");
    register s32 index asm("t5");
    asm("pminw %0,%1,%2" : "=r"(words) : "r"(hits), "0"(4));
    /* matching device: extract the signed low word into the index register. */
    asm("sll %0,%1,0" : "=r"(index) : "r"(words));
    return index;
}
}

extern "C" {
extern f32 D_00635488;
extern Entry D_006B23B8[];
s32 func_00343800(Body *);
void *func_003299BC(Owner *);
f32 func_0034522C(Body *);
s128 func_0034526C(Body *);
void func_0034528C(Body *, f32);
s32 func_003439A0(Body *, s32);
Scene *func_00344D90(Body *);
s32 func_00344E14(Body *);
void *func_0058F918(Action *, s32);
void *func_0033F41C(Body *, Request *);
void func_00329814(Owner *, s64, f32, f32, f32);

static inline bool poweredUp(Owner *owner)
{
    return owner->level > 0;
}

static inline bool canFinish(Owner *owner)
{
    return owner->count >= 4 && !func_00343800(owner->body);
}

void *func_0058F6DC(Action *self)
{
    Body *body = self->body;
    Entry *entry = &D_006B23B8[self->index];
    bool powered = poweredUp(self->owner);

    self->elapsed += D_00635488;
    if (self->elapsed > 0.4f && !powered) {
        Owner *owner = self->owner;
        bool ready = canFinish(owner);
        if (ready)
            return func_003299BC(self->owner);
    }
    if (self->elapsed > 0.1f) {
        if (func_0034522C(body) > 0.9f) {
            body->direction = func_0034526C(body);
            func_0034528C(body, 10.471973f);
        }
        if (func_003439A0(body, 5)) {
            self->active = 1;
            self->direction = func_0034526C(body);
            if (entry->next != -1) {
                f32 zoom = powered ? 3.0f : 2.5f;
                func_00344D90(body)->rig->camera->zoom = zoom;
            }
        }
    }
    if (func_00344E14(body)) {
        if (self->active && entry->next != -1)
            return func_0058F918(self, entry->next);
        Request request;
        request.id = 66;
        request.time = -1.0f;
        request.mode = 8;
        return func_0033F41C(body, &request);
    }
    Owner *owner = self->owner;
    f32 duration = entry->duration;
    /* matching device: pass the owner in a0 while retaining the table base. */
    register Owner *arg asm("a0") = owner;
    s32 i = limit(owner->hits);
    /* matching device: finish the clamp before loading the timing parameters. */
    asm("");
    /* matching device: preserve both copies across the timing loads. */
    asm("" : "+r"(owner), "+r"(arg));
    f32 start = entry->start;
    s64 key = self->key;
    f32 extra = 0.1f;
    /* matching device: release the constant address register for the scaled index. */
    asm("" : "+f"(extra) : "r"(i));
    func_00329814(arg, key, start, duration + extra,
                  owner->factors[i]);
    return 0;
}
}
