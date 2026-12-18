#include "common.h"

/* The halfword indices select 0x180-byte entries. Field names follow their uses here. */
typedef struct {
    u8 pad00[0x20];
    u8 active;
    u8 pad21[3];
    void *owner;
    u8 pad28[0xC];
    s32 handle;
    u8 pad38[0x18];
    u8 member[0x38];
    s32 value;
    u8 pad8C[0xF4];
} Entry;

typedef struct {
    void *table;
    u8 pad04[0x70];
    Entry *entries;
    s16 *indices;
    s32 count;
} List;

extern s32 D_006478C0, D_006478C4, D_006478D0;
extern u8 D_006A2E98[], D_006AD920[];
void func_002465D0(void *);
void func_002801EC(void *, s32);
void func_00288530(s32);
void func_00288614(s32, s32);
void func_0036EDE8(void *);
void _ZdlPv(void *);

/* matching device: inline cleanup in both table entries. Only the second frees the list. */
static inline void releaseEntries(List *list)
{
    s32 i = 0;
    s32 count;

    list->table = D_006AD920;
    D_006478D0 = 0;
    if (list->count > 0) {
        do {
            Entry *entry = &list->entries[list->indices[i++]];
            if (entry->handle)
                func_002801EC(entry->owner, entry->handle);
            entry->handle = 0;
            entry->value = 0;
            func_002465D0(entry->member);
            count = list->count;
            entry->active = 0;
        } while (i < count);
    }
    list->count = 0;
    func_0036EDE8(list->indices);
    func_0036EDE8(list->entries);
    func_00288614(0x14, D_006478C0);
    func_00288614(0x14, D_006478C4);
    func_00288530(0x14);
    list->table = D_006A2E98;
}

void func_004D35E8(List *list)
{
    releaseEntries(list);
}

void func_004D36E0(List *list)
{
    releaseEntries(list);
    _ZdlPv(list);
}
