// RenderContext_getState: find-or-create in a 256-bucket hash table of circular entry lists. The key (a float, a word
// array and three counts) is hashed, a hit is moved to the front of its bucket; a miss allocates a new entry
// (GsStateEntry_construct fills it in), links it into the bucket and appends a sort item (float bits made orderable)
// to the table's item list. Graphics library: EE GCC 030926 -O2 (see src/lib/graphics/README.md).
#include "common.h"

typedef struct Key {
    f32 f;
    u32 *data;
    u32 n;
    u32 a;
    u32 b;
    u32 c;
} Key;

typedef struct Entry {
    u32 hash;
    struct Entry *next;
    struct Entry *prev;
    u8 pad0C[0x14];
    f32 f;
    u32 *data;
    u32 n;
    u32 a;
    u32 b;
    u32 c;
} Entry;

typedef struct Item {
    u32 key;
    struct Item *next;
    Entry *entry;
} Item;

typedef struct Table {
    u8 pad0[0xC];
    void *tail;
    s32 count;
    Entry *buckets[0x200];
    void *alloc;
} Table;

s32 I3dRender_allocateFromTop(void *alloc, s32 n);
void GsStateEntry_moveBefore(Entry *e, Entry *head);
void GsStateEntry_insertBefore(Entry *e, Entry *head);
void GsStateEntry_construct(Entry *e, Table *t, Key *k, u32 hash);

static inline u8 RenderContext_getState_eq(Entry *e, Key *k)
{
    u32 i;
    u32 *p;
    if (e->f != k->f || e->n != k->n || e->a != k->a || e->b != k->b || e->c != k->c) {
        return 0;
    }
    p = e->data;
    for (i = 0; i < k->n; i++) {
        if (p[i] != k->data[i]) {
            return 0;
        }
    }
    return 1;
}

Entry *RenderContext_getState(Table *t, Key *k)
{
    u32 hash;
    u32 i;
    u32 idx;
    Entry *head;
    Entry *e;
    Entry *ne;
    Item *item;
    s32 fbits;
    u32 *data;
    u32 n;

    n = k->n;
    hash = *(u32 *)&k->f + n + k->a + k->c + k->b;
    data = k->data;
    for (i = 0; i < n; i++) {
        hash += data[i];
    }
    hash += hash >> 16;
    hash += hash >> 8;
    idx = hash & 0xFF;
    head = t->buckets[idx];
    if (head != 0) {
        e = head;
        do {
            if (hash == e->hash && RenderContext_getState_eq(e, k)) {
                if (e != head) {
                    GsStateEntry_moveBefore(e, head);
                    t->buckets[idx] = e;
                }
                return e;
            }
            e = e->next;
        } while (e != head);
    }
    ne = (Entry *)I3dRender_allocateFromTop(t->alloc, 4);
    GsStateEntry_construct(ne, t, k, hash);
    if (head != 0) {
        GsStateEntry_insertBefore(ne, head);
    }
    t->buckets[idx] = ne;
    item = (Item *)I3dRender_allocateFromTop(t->alloc, 1);
    item->entry = ne;
    ((Item *)t->tail)->next = item;
    t->tail = item;
    fbits = *(s32 *)&k->f;
    item->key = fbits ^ ((fbits >> 31) | 0x80000000);
    t->count++;
    return ne;
}
