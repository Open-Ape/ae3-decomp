#include "common.h"

/* matching device: -fno-strict-aliasing keeps the record writes and context reads in source order. */

/* Layouts inferred from the accesses here and in the matched packet writers. */
typedef struct { u8 pad[8]; u16 id; u8 flag; } Info;
typedef struct { u32 pad; u32 count; } SurfaceList;
typedef struct { Info *info; u32 pad; SurfaceList *list; } Object;
typedef struct { u8 pad[0x20]; f32 time; u8 enabled; } Modifier;
typedef struct { u8 pad[0xC]; u32 count; } Skin;
typedef struct {
    void *lights;
    void *camera;
    void *fog;
    Object *object;
    u32 id;
} Key;
typedef struct Cached {
    u32 hash;
    struct Cached *next;
    struct Cached *prev;
    Skin *skin;
    u32 skinCount;
    u32 flagged;
    u32 count;
    u32 *starts;
    u32 address;
    Key key;
} Cached;
typedef struct {
    u8 pad[0x414];
    Cached *buckets[256];
    void *heap;
    u8 pad818[0x14];
    void *lights;
    void *fog;
    void *camera;
} Context;

/* matching device: the definition returns the allocated address as an s32 in the same register. */
extern void *func_003B3CE0(void *heap, u32 quadwords);
extern Skin *func_003B7950(Context *context, Object *object, const Modifier *modifier);
extern void func_003BB8E8(Cached *cached, Context *context, Modifier *modifier);
extern void func_003BBB10(Cached *node, Cached *head);
extern void func_003BBB28(Cached *node, Cached *head);

static inline u8 sameKey(const Cached *cached, const Key *key)
{
    if (cached->key.object != key->object || cached->key.id != key->id || cached->key.lights != key->lights
        || cached->key.fog != key->fog || cached->key.camera != key->camera)
        return 0;
    return 1;
}

static inline u32 hashKey(const Key *key)
{
    u32 hash = (u32)key->lights + (u32)key->camera + (u32)key->fog + (u32)key->object + key->id;
    hash += hash >> 16;
    hash += hash >> 8;
    return hash;
}

/* Returns the prepared record of an object. Without a modifier in effect, records are shared through a table of
 * circular lists and the one that is found moves to the front. */
Cached *func_003BBB50(Context *context, Object *object, Modifier *modifier)
{
    Key key;
    Cached *head = 0;
    u32 hash = 0;
    s32 shared = 1;
    Info *info = object->info;
    u32 bucket = 0;
    Cached *created;
    void *heap;

    if (modifier && (modifier->enabled || modifier->time != 0.0f))
        shared = 0;
    if (shared) {
        Cached *cached;
        u32 wanted;
        void *lights = context->lights;
        void *camera = context->camera;
        void *fog = context->fog;

        key.lights = lights;
        key.camera = camera;
        key.fog = fog;
        key.object = object;
        key.id = info->id;

        wanted = hashKey(&key);
        hash = wanted;
        bucket = hash & 0xFF;
        head = context->buckets[bucket];
        if (head) {
            cached = head;
            do {
                if (wanted == cached->hash && sameKey(cached, &key)) {
                    if (cached != head) {
                        func_003BBB28(cached, head);
                        context->buckets[bucket] = cached;
                    }
                    return cached;
                }
                cached = cached->next;
            } while (cached != head);
        }
    }
    heap = context->heap;
    created = func_003B3CE0(heap, 4);
    created->hash = hash;
    created->next = created;
    created->prev = created;
    created->skin = func_003B7950(context, object, modifier);
    created->skinCount = created->skin->count;
    created->flagged = info->flag != 0;
    created->count = (object->list->count << 8) >> 8;
    created->starts = func_003B3CE0(heap, (created->count * 4 + 15) >> 4);
    {
        void *camera = context->camera;
        void *fog = context->fog;
        void *lights = context->lights;

        created->key.camera = camera;
        created->key.fog = fog;
        created->key.lights = lights;
        created->key.object = object;
        created->key.id = info->id;
    }
    func_003BB8E8(created, context, modifier);
    if (shared) {
        if (head)
            func_003BBB10(created, head);
        context->buckets[bucket] = created;
    }
    return created;
}
