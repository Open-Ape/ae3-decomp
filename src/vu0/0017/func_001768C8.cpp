#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Table {
    u8 pad[0x38];
    void **entries;
    int size;
    void *get(int i) const { return i < size ? entries[i] : 0; }
};
struct Link {
    u8 pad[0x10];
    void *state;
};
struct Params {
    u8 pad[0x14];
    Link *link;
    Table *table;
};
struct Body {
    u8 pad[0x40];
    v4sf pos;
    u8 pad50[0xC8 - 0x50];
    f32 spin;
};
struct Owner {
    u8 pad[0x14];
    Body *body;
    u8 pad18[0x1A0 - 0x18];
    v4sf pos;
};

extern "C" int func_004A0F80(void *, int);
extern "C" void func_00276600(Body *, v4sf);

extern "C" int func_001768C8(u8 *self)
{
    func_004A0F80(self + 0x4B0, 5);
    *(int *)(self + 0x3D8) = 8;
    Params *params = *(Params **)(self + 0x3B4);
    Table *table = params->table;
    params->link->state = self + 0x3B8;
    void **out = (void **)(self + 0x3DC);
    *out = table->get(5);
    func_004A0F80(self + 0x4B0, 4);
    Owner *o = *(Owner **)(self + 8);
    Body *b = o->body;
    v4sf d = __builtin_mips5900_vsub(15, o->pos, b->pos, o->pos);
    b->spin = 6.2831855f;
    func_00276600(b, d);
    return 0;
}
