#include "common.h"

struct Entry {
    virtual void update();
    u8 pad[12];
    u128 first, second;
};
struct Output {
    u8 pad[0x30];
    u128 first, second;
};
struct Context {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void update();
};

extern "C" {
extern const char D_00717390[], D_007173B8[], D_007173C0[];
void _ZSt20__throw_out_of_rangePKc(const char *);
}

/* Field roles inferred from the ten-entry loop and the two state transitions. */
struct List {
    u8 pad[0x60];
    u8 data[0x38];
    f32 start, end;
    u8 padA0[0x30];
    u8 active;
    s32 counter;
    Output *output;
    u8 fieldDC[8];
    Entry **first, **last, **limit;

    Entry *&at(u32 index) {
        if (index >= (u32)(last - first))
            _ZSt20__throw_out_of_rangePKc(D_00717390);
        return first[index];
    }
};

extern "C" {
Entry *func_005CF624(List *);
s32 func_0037E060(void *, const char *);
void func_0020BD78(void *, s32, f32);
Context *func_0032161C();
void *func_003216BC();
void func_0020BC3C(void *, s32, f32);
}

extern "C" void func_005CF1CC(List *list)
{
    ++list->counter;
    for (s32 i = 0; i < 10; ++i) {
        if (list->at(i))
            list->at(i)->update();
    }
    Entry *entry = func_005CF624(list);
    if (entry) {
        list->output->first = entry->first;
        list->output->second = entry->second;
    }
    if (!list->active) {
        if (func_0037E060(list->fieldDC, D_007173B8)) {
            func_0020BD78(list->data, 0, list->start);
            list->active = 1;
        }
    } else {
        func_0032161C()->update();
        if (func_0037E060(list->fieldDC, D_007173C0)) {
            func_0020BC3C(func_003216BC(), 0, list->end);
            list->active = 0;
        }
    }
}
