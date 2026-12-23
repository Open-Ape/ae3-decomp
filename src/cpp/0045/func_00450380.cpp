#include "common.h"

/* The loop builds a temporary entry with a copied name and the selected index. */
struct Name { s128 x, y; };
struct Object { u8 pad[4]; s32 id; u8 gap[8]; Name name; };
struct Owner { u8 pad[0x94]; u8 items[4]; };
struct List { u8 data[16]; };
struct Entry {
    void *vt;
    s32 value;
    Name name;
    u8 enabled;
    s32 index;
};

extern "C" {
extern u8 D_006A3608[], D_006A38A8[];
Owner *entities_find_0020B130(const Name *);
void func_0015DB9C(List *);
s32 func_0010E344(void *);
s32 func_0010E324(void *, s32);
s32 func_0010E310(void *, s32);
void func_0015DC68(List *, Entry *);
void func_0044E654(Entry *);
s32 func_0015DCF4(List *);
void *func_0015C1E8();
void func_0015C098(void *, s32, s32, s32, s32, List *);
void func_0015C0B4(void *, s32);
void func_0015DC24(List *);

/* matching device: pass the copied name by reference and install the table last. */
static inline void Init(Entry *entry, s32 value, const Name &name, s32 index)
{
    entry->value = value;
    entry->name = name;
    entry->enabled = 1;
    entry->index = index;
    entry->vt = D_006A38A8;
}

void func_00450380(Object *p)
{
    if (!entities_find_0020B130(&p->name))
        return;
    Entry entry;
    Name name;
    /* matching device: reserve the argument copy before the list. */
    Name argument;
    List list;
    func_0015DB9C(&list);
    void *items = entities_find_0020B130(&p->name)->items;
    s32 count = func_0010E344(items);
    for (s32 i = 0; i < count; ++i) {
        if (func_0010E324(items, i)) {
            name = p->name;
            s32 value = func_0010E310(items, i);
            argument = name;
            Init(&entry, value, argument, i);
            func_0015DC68(&list, &entry);
            entry.vt = D_006A3608;
            func_0044E654(&entry);
        }
    }
    if (func_0015DCF4(&list)) {
        func_0015C098(func_0015C1E8(), 10, 20, 160, 380, &list);
        func_0015C0B4(func_0015C1E8(), p->id);
    }
    func_0015DC24(&list);
}
}
