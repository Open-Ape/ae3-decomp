#include "common.h"

struct Element { u128 data[6]; };
struct Vector {
    void *allocator;
    Element *start, *finish, *end;
};
struct Shared {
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
void Scene_DirLight_copy_construct(Element *, const Element *);
void func_0051A980(Vector *, Element *, const Element *);
void func_00441F40(void *);
void func_0027B50C(Shared *, const Entry &);

int func_0027D194(Owner *self, const Element &val)
{
    Shared *shared = self->shared;
    if (shared->items.finish != shared->items.end) {
        if (shared->items.finish)
            Scene_DirLight_copy_construct(shared->items.finish, &val);
        ++shared->items.finish;
    } else {
        func_0051A980(&shared->items, shared->items.finish, &val);
    }

    int id = (self->shared->items.finish - self->shared->items.start) + 0x1FFF;
    Entry entry;
    func_00441F40(&entry);
    entry.index = -1;
    entry.id = id;
    func_0027B50C(self->shared, entry);
    return id;
}
}
