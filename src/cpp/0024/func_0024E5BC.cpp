#include "common.h"

struct Alloc {};
struct Str { char *p; };
/* Layout inferred from the 100-byte allocation and initial field stores. */
struct Item {
    Str name;
    s32 field4, field8;
    u8 pad[8];
    s32 field14, field18;
    u8 pad1C[0x44];
    s32 field60;
};
struct List { Item **first, **last, **limit; };
struct Owner { u8 pad[12]; List list; };
extern "C" {
void func_00627128(Str *, const char *, Alloc *);
void func_00626FB0(Str *, const Str *);
s32 func_00627E60(const Str *, const Str *);
void func_00626D48(void *, Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(Str *);
void func_00509A14(List *, Item **, Item *const *);
}

static inline void dispose(Str *s, Alloc *a)
{
    func_00626D48(s->p - 12, a);
    func_00626C70(a);
    func_00626C68(s);
}

extern "C" bool func_0024E5BC(Owner *self, const char *text)
{
    /* matching device: keep the string, allocator and pointer 16 bytes apart. */
    struct Temps {
        Str name;
        u8 pad04[12];
        Alloc alloc;
        u8 pad11[15];
        Item *item;
    } tmp;
    Alloc &alloc = tmp.alloc;
    func_00627128(&tmp.name, text, &alloc);
    List *list;
    Item *item;
    u32 i = 0;
retry:
    if (i < (u32)(self->list.last - self->list.first))
        goto compare;
    list = &self->list;
    item = new Item;
    func_00626FB0(&item->name, &tmp.name);
    item->field4 = 0;
    item->field8 = -1;
    item->field14 = 0;
    item->field18 = 0;
    item->field60 = 0;
    tmp.item = item;
    if (self->list.last != self->list.limit) {
        if (self->list.last)
            *self->list.last = item;
        ++self->list.last;
    } else {
        func_00509A14(list, self->list.last, &tmp.item);
    }
    dispose(&tmp.name, &alloc);
    return true;

compare:
    /* matching device: compute the byte offset explicitly to preserve operand order. */
    u32 slot = (u32)self->list.first + i++ * sizeof(Item *);
    Item *existing = *(Item **)slot;
    if (func_00627E60(&existing->name, &tmp.name))
        goto retry;
    dispose(&tmp.name, &alloc);
    return false;
}
