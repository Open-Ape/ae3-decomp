#include "common.h"

struct Name { u128 a, b; };
struct Entry {
    Name key;
    u128 words[4];
    float value;
    u8 gap[12];
    u128 payload[7];
};
struct Table { int count; int root; };
struct Owner { void *table; Table *items; };
extern "C" {
Entry *func_005E9A20(void *, const Name &);
void func_005E9ABC(void *, const Name &);
void _ZdlPv(void *);
}

extern "C" int func_0037E32C(Owner *self, const Name &key, u128 *out, u128 *second)
{
    Name name = key;
    Entry *item = func_005E9A20(&self->items->root, name);
    if (item) {
        func_005E9ABC(&self->items->root, name);
        out[0] = item->words[0];
        out[1] = item->words[1];
        second[0] = item->words[2];
        second[1] = item->words[3];
        _ZdlPv(item);
        --self->items->count;
        return 1;
    }
    return 0;
}
