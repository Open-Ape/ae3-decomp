#include "common.h"

/* Partial layouts inferred from the allocator and the pointer vector at offset 0x0C. */
typedef struct {
    s128 name[2];
    s128 row[4];
    s128 value;
    s32 field70, field74, field78, field7C;
    u8 pad[0x20];
    s32 fieldA0;
} Entry;

typedef struct {
    Entry **begin;
    Entry **end;
    Entry **limit;
} Entries;

typedef struct {
    u8 pad[0xC];
    Entries entries;
    s32 pool[4];
} Owner;

void *MemoryPool_allocate(void *);
void vector_insert_SceneZone(Entries *, Entry **, Entry *const *);

/* Adds a zone from its name, matrix and half size, in use at first, and returns its number. */
s32 SceneZonesImpl_add(Owner *owner, const s128 *name, const s128 *rows, s128 value)
{
    Entry *item;
    /* matching device: -fno-cse-follow-jumps preserves the separate null assignment to t4. */
    register Entry *selected asm("t4");
    Entry *entry = MemoryPool_allocate(owner->pool);
    selected = entry;
    if (entry) {
        /* matching device: keep the pointer for insertion separate from the write base. */
        asm("" : "+r"(selected));
        entry->field74 = 2;
        entry->row[0] = rows[0];
        /* matching device: finish the first row before reusing t7 for the next flag. */
        asm volatile("" ::: "memory", "t7");
        entry->field78 = 1;
        /* matching device: hold the low name half in t5. */
        register s128 low asm("t5") = name[0];
        entry->name[0] = low;
        entry->field70 = 0;
        entry->fieldA0 = -1;
        /* matching device: load the high name half only after setting the sentinel. */
        asm("" ::: "memory");
        s128 high = name[1];
        entry->field7C = 0;
        entry->row[1] = rows[1];
        /* matching device: keep the second row store before the high name store. */
        while (0) {}
        entry->name[1] = high;
        entry->row[2] = rows[2];
        entry->row[3] = rows[3];
        entry->value = value;
    } else {
        selected = NULL;
    }

    item = selected;
    Entries *entries = &owner->entries;
    Entry **end = owner->entries.end;
    if (end != owner->entries.limit) {
        if (end)
            *end = selected;
        owner->entries.end = end + 1;
    } else {
        vector_insert_SceneZone(entries, end, &item);
    }
    return owner->entries.end - owner->entries.begin - 1;
}
