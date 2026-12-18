#include "common.h"

struct Name;
typedef struct List List;
typedef struct {
    void *slot0;
    void (*release)(List *);
    void *slot2;
    s32 (*count)(List *);
    void *slot4;
    const struct Name *(*key)(List *, s32);
} ListMethods;

struct List { ListMethods *methods; };
typedef struct { List *list; u8 pad[12]; } ListRef;
typedef struct { s16 index, present; } Slot;
typedef struct { s32 id; u8 pad[0x10]; Slot *slots; } Table;

void func_0023ABA0(void *, s32);
int func_0023C194(void *, const struct Name *, int);
void func_0025F5DC(ListRef *, s32);

void func_0023AC48(Table *self, s32 id, void *owner, u16 *indices)
{
    ListRef ref;
    self->id = id;
    func_0025F5DC(&ref, id);

    /* matching device: use v0 for the capacity argument and keep a copy across the call. */
    register s32 count asm("v0") = ref.list->methods->count(ref.list);
    s32 limit = count;
    asm("" : "+r"(limit));
    func_0023ABA0(self, count + 1);

    s32 i = 0;
    if (limit > 0) {
        do {
            s32 index = func_0023C194(owner, ref.list->methods->key(ref.list, i), 0);
            Slot *slot = (Slot *)(i * sizeof(Slot) + (u32)self->slots);
            slot->index = index;
            if (index >= 0) {
                slot->present = indices[index + 1] != 0xFFFF;
                indices[index + 1] = index;
            } else {
                slot->present = -1;
            }
            ++i;
        } while (i < limit);
    }

    if (ref.list)
        ref.list->methods->release(ref.list);
}
