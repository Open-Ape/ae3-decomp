#include "common.h"

struct Name { u128 a, b; };
struct Entry;
struct Table { int count; int root; };
struct Owner { void *table; Table *items; };
extern "C" {
Entry *func_005E9A20(void *, const Name &);
void func_005E9ABC(void *, const Name &);
void _ZdlPv(void *);
}

extern "C" int MessagePipe_take(Owner *self, const Name &key)
{
    Name name = key;
    Entry *item = func_005E9A20(&self->items->root, name);
    if (item) {
        func_005E9ABC(&self->items->root, name);
        _ZdlPv(item);
        --self->items->count;
        return 1;
    }
    return 0;
}
