#include "common.h"

struct Element { u128 data[7]; };
struct Vector {
    void *allocator;
    Element *start, *finish, *end;
};
struct Shared {
    u8 pad[0x20];
    Vector items;
};
struct Owner {
    u8 pad[0x28];
    Shared *shared;
};
struct Entry {
    u128 data[7];
    int index, id;
};
extern "C" {
void Scene_HemiSphLight_copy_construct(Element *, const Element *);
void func_0051B10C(Vector *, Element *, const Element *);
void func_00441F40(void *);
void func_0027B50C(Shared *, const Entry &);

int func_0027D3C4(Owner *self, const Element &val)
{
    Shared *shared = self->shared;
    if (shared->items.finish != shared->items.end) {
        if (shared->items.finish)
            Scene_HemiSphLight_copy_construct(shared->items.finish, &val);
        ++shared->items.finish;
    } else {
        func_0051B10C(&shared->items, shared->items.finish, &val);
    }

    int id = (self->shared->items.finish - self->shared->items.start) + 0x3FFF;
    Entry entry;
    func_00441F40(&entry);
    entry.index = -1;
    entry.id = id;
    func_0027B50C(self->shared, entry);
    return id;
}
}
