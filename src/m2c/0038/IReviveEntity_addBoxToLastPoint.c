#include "common.h"
#include "m2c_macros.h"

/* Inferred from the 160-byte allocation, seven quadword copies and list offsets. */
typedef struct { s128 lo, hi; } Name;
typedef struct { s128 rows[7]; } Data;
typedef struct Entry {
    void *owner;
    s32 field, index;
    Name name;
    Data data;
} Entry;
typedef struct { Entry **begin, **end, **limit; } List;
typedef struct { s32 pad, field; u8 gap[0x98]; List list; } Parent;
typedef struct { u8 pad[0xA8]; Parent **end; } Container;

void *_Znwj(u32);
void EntityTransform_construct(Data *);
void EntityTransform_constructFromName(Data *, Name *, s32);
void vector_insert_ReviveEntityBox(List *, Entry **, Entry **);
void *EntityTransform_makeMatrix(Data *);

/* Adds a touch box to the return place that was added last; a player who touches the box will return at that place. */
void IReviveEntity_addBoxToLastPoint(Container **container, const Name *key)
{
    struct { Name name, copy; Data data; Entry *entry; } work;
    Entry **end;
    /* matching device: keep the owner in t5 for the first header store. */
    register void *owner asm("t5");
    Entry *storage;
    Parent *parent = (*container)->end[-1];
    List *list = &parent->list;

    work.name.lo = *(const s128 *)key;
    work.name.hi = key->hi;
    storage = _Znwj(sizeof(Entry));
    s128 low = work.name.lo;
    s128 high = work.name.hi;
    work.copy.lo = low;
    work.copy.hi = high;
    owner = *container;
    M2C_FIELD(storage, s128 *, 0x10) = low;
    /* matching device: complete the name copy before loading the list bounds. */
    asm("" : "+r"(parent) : "m"(work.copy.hi));
    /* matching device: read the end before the start. */
    Entry **finish = ((volatile List *)&parent->list)->end;
    Entry **start = parent->list.begin;

    storage->owner = owner;
    s32 delta = (u8 *)finish - (u8 *)start;
    /* matching device: reuse t6 after reading the list start. */
    register s32 field asm("t6") = parent->field;
    /* matching device: read the parent field before scaling the byte count. */
    asm("" : "+r"(delta) : "r"(field) : "memory");
    /* matching device: store the index before the inherited field. */
    ((volatile Entry *)storage)->index = delta >> 2;
    ((volatile Entry *)storage)->field = field;

    /* matching device: force a reload of the high name half. */
    M2C_FIELD(storage, s128 *, 0x20) = ((volatile Name *)&work.copy)->hi;
    EntityTransform_construct(&storage->data);
    work.entry = storage;
    EntityTransform_constructFromName(&work.data, &work.name, 0);
    storage->data = work.data;
    EntityTransform_makeMatrix(&work.entry->data);
    end = parent->list.end;
    if (end != parent->list.limit) {
        if (end != NULL) {
            *end = work.entry;
        }
        parent->list.end = end + 1;
    } else {
        vector_insert_ReviveEntityBox(list, end, &work.entry);
    }
}
