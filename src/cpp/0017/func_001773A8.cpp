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

extern "C" int func_004A0F80(void *, int);

extern "C" int func_001773A8(u8 *self)
{
    (*(u8 **)(self + 8))[0x60] = 1;
    func_004A0F80(self + 0x4B0, 5);
    *(int *)(self + 0x3D8) = 6;
    Params *params = *(Params **)(self + 0x3B4);
    Table *table = params->table;
    params->link->state = self + 0x3B8;
    void **out = (void **)(self + 0x3DC);
    *out = table->get(17);
    func_004A0F80(self + 0x4B0, 4);
    return 0;
}
