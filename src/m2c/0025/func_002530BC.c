/* func_002530BC: add key (v, a, b) to the track of `id`. If the id has no slot, allocate a 0x50-byte
 * Track from the pool at +0x24, construct it (func_0050BF88) and insert it (func_0050BD38). Otherwise
 * insert the key sorted by .v.a into the track's 12-byte keys (count +0x20, keys +0x28).
 * Plain C, -Os -G0, default compiler. Notes on the shape:
 * - the result is the index of the track's slot: v0 keeps it from func_00253260 (or func_0050BD38) to the end.
 * - the key is built in a temporary of its own type (KeyTmp); the element store goes through a pointer
 *   computed before a one-pass loop (for (;;) { ...; break; }). The loop notes are a scheduling barrier:
 *   retail keeps k.b/addu before the k.id store and the k.id store before keys[].id.
 * - "s32 dummy[0]" in Pair keeps the count reload after the Pair copies (as in boot16). */
#include "common.h"

typedef struct Pair {
    f32 a;
    f32 b;
    s32 dummy[0];
} Pair;

typedef struct Key {
    s32 id;
    Pair v;
} Key;

typedef struct KeyTmp {
    s32 id;
    Pair v;
} KeyTmp;

typedef struct Track {
    u8 pad[0x20];
    s32 count;
    s32 pad24;
    Key keys[1];
} Track;

typedef struct Slot {
    s32 pad;
    Track *track;
} Slot;

typedef struct Set {
    u8 pad[0x14];
    Slot **slots;
    u8 pad18[0xC];
    u8 pool[1];
} Set;

s32 func_00253260(Set **self, s32 id);
void *func_0036F1EC(void *pool);
s32 func_0050BF88(void *obj, s32 id, s32 v, f32 a, f32 b);
s32 func_0050BD38(Set *set, s32 id, void *obj);

s32 func_002530BC(Set **self, s32 id, s32 v, f32 a, f32 b)
{
    s32 slot = func_00253260(self, id);
    s32 idx;
    Track *t;
    s32 i;
    s32 j;
    KeyTmp k;

    if (slot < 0) {
        void *obj = func_0036F1EC((*self)->pool);
        func_0050BF88(obj, id, v, a, b);
        slot = func_0050BD38(*self, id, obj);
        goto done;
    }
    t = (*self)->slots[slot]->track;
    idx = -1;
    if (a == 0.0f && t->keys[0].v.a == 0.0f) {
        return slot;
    }
    for (i = 0; i < t->count; i++) {
        if (b <= t->keys[i].v.a) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        s32 m = t->count;
        Key *d = (Key *)(m * sizeof(Key) + (u32)t + 0x28);
        k.v.a = a; k.v.b = b;
        for (;;) {
            k.id = v;
            d->id = k.id;
            *&t->keys[m].v = k.v;
            break;
        }
        t->count++;
    } else {
        s32 n = t->count;
        Key *d;

        for (j = idx; j < n; j++) {
            t->keys[j + 1].id = t->keys[j].id;
            *&t->keys[j + 1].v = *&t->keys[j].v;
        }
        d = (Key *)(idx * sizeof(Key) + (u32)t + 0x28);
        k.v.a = a; k.v.b = b;
        for (;;) {
            k.id = v;
            d->id = k.id;
            *&t->keys[idx].v = k.v;
            break;
        }
        t->count++;
    }
done:
    return slot;
}
