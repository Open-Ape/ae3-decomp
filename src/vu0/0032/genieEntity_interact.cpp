/* matching device: the folder enables the VU0 vector registers. */
#include "game/entity/genieEntity.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the four lanes in the game's order. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Layouts and names are inferred from the calls and the field accesses. */
struct Found {
    Entity *target;
    s32 part;
};

struct FoundList {
    Found *entries;
    s32 count;
    s32 pad[2];
};

struct Kind {
    u32 id;
};

extern "C" {
Kind *func_00238BF8(u128);
void func_0028552C(FoundList *, u128, f32, genieEntity *, s32);
void func_0032AA58(genieEntity *, f32);
void func_0032C224(genieEntity *);
void func_00347580(s32, u128, f32, s32);
s32 func_0037C6C0(void *, void *);
void func_0044BE94(FoundList *);
u128 func_0047DACC(u128, f32);

static inline u128 worldPosition(genieEntity *self)
{
    f32 height = self->height.value;
    return func_0047DACC((u128)self->path.value, height);
}

/* Ends the follower's idle state near a low-numbered kind of object; otherwise tells everything close by. */
void genieEntity_interact(genieEntity *self)
{
    if (self->mode != 0 && self->mode != 2) {
        u128 position = worldPosition(self);
        Vec probe = add((Vec)position, makeVec(0.0f, 10.0f, 0.0f, 0.0f));
        Kind *kind = func_00238BF8((u128)probe);
        if (kind && kind->id < 5) {
            func_0032AA58(self, 0.5f);
            return;
        }
    }

    FoundList list;
    u128 position = worldPosition(self);
    Vec head = add((Vec)position, makeVec(0.0f, 17.0f, 0.0f, 0.0f));
    u128 point = (u128)head;
    func_0028552C(&list, point, 10.0f, 0, 1);
    for (s32 i = 0; i < list.count; ++i) {
        /* matching device: add the byte offset before the list base. */
        Found *found = (Found *)(i * sizeof(Found) + (u32)list.entries);
        found->target->onTouch(self, 0, found->part, point);
    }
    func_00347580(2, point, 10.0f, 0);
    if (func_0037C6C0(self->pipe, &self->jumpTarget))
        func_0032C224(self);
    func_0044BE94(&list);
}
}
