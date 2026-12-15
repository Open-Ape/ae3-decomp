#include "common.h"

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
struct Data {
    u8 pad[0x1C0];
    f32 f1C0;
    u8 pad1C4[0x21C - 0x1C4];
    f32 f21C;
    f32 f220;
    u8 pad224[0x258 - 0x224];
    s32 i258;
};
struct Owner { u8 pad[0x10]; Data *data; };

extern "C" int func_004A0F80(void *, int);

extern "C" int func_00177550(u8 *self)
{
    *(bool *)(self + 0x5A4) = 0;
    Data *d = (*(Owner **)(self + 0x8))->data;
    f32 a = d->f21C * 0.0174532905f;
    bool b = d->i258 == 0;
    f32 c = d->f1C0;
    *(bool *)(self + 0x590) = b;
    *(f32 *)(self + 0x584) = d->f220;
    *(f32 *)(self + 0x580) = a;
    *(f32 *)(self + 0x58C) = c;
    *(f32 *)(self + 0x588) = 40.0f;
    func_004A0F80(self + 0x4B0, 5);
    *(int *)(self + 0x3D8) = 0;
    Params *params = *(Params **)(self + 0x3B4);
    Table *table = params->table;
    params->link->state = self + 0x3B8;
    void **out = (void **)(self + 0x3DC);
    *out = table->get(2);
    func_004A0F80(self + 0x4B0, 4);
    return 0;
}
