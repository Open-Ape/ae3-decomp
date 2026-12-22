/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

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
struct Follower;
struct Target;

struct TargetTable {
    u8 pad0[0x14];
    void (*notice)(Target *, Follower *, s32, s32, u128);
};

struct Target {
    TargetTable *table;
};

struct Found {
    Target *target;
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

struct Follower {
    u8 pad0[0x80];
    u128 position;
    u8 pad90[0x2C];
    f32 height;
    u8 padC0[0x2EC];
    s32 state;
    u8 pad3B0[0x2F8];
    u8 homeName[8];
    u8 areaName[8];
};

extern "C" {
Kind *func_00238BF8(u128);
void func_0028552C(FoundList *, u128, Follower *, s32, f32);
void func_0032AA58(Follower *, f32);
void func_0032C224(Follower *);
void func_00347580(s32, u128, s32, f32);
s32 func_0037C6C0(void *, void *);
void func_0044BE94(FoundList *);
u128 func_0047DACC(u128, f32);

static inline u128 worldPosition(Follower *self)
{
    f32 height = self->height;
    return func_0047DACC(self->position, height);
}

/* Ends the follower's idle state near a low-numbered kind of object; otherwise tells everything close by. */
void func_0032AF80(Follower *self)
{
    if (self->state != 0 && self->state != 2) {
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
    func_0028552C(&list, point, 0, 1, 10.0f);
    for (s32 i = 0; i < list.count; ++i) {
        /* matching device: add the byte offset before the list base. */
        Found *found = (Found *)(i * sizeof(Found) + (u32)list.entries);
        found->target->table->notice(found->target, self, 0, found->part, point);
    }
    func_00347580(2, point, 0, 10.0f);
    if (func_0037C6C0(self->homeName, self->areaName))
        func_0032C224(self);
    func_0044BE94(&list);
}
}
