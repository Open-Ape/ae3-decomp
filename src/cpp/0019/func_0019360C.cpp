#include "common.h"
struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    f32 timer;
    bool flag, pad29, active;
};
extern "C" int func_0018B5E8(void *, int);

extern "C" int func_0019360C(u8 *self)
{
    Table *table = *(Table **)(self + 0xA0);
    State *state = (State *)(self + 0x598);
    state->item = table->get(11);
    state->flag = 0;
    state->active = 1;
    state->timer = 0;
    *(int *)(self + 0x5CC) = 0;
    func_0018B5E8(self + 0x5D8, 3);
    return 0;
}
