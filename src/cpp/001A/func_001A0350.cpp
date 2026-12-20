#include "common.h"

/* Layouts inferred from field offsets and the step initialization calls. */
struct Handler {
    const void *vt;
};

struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int func_0018B5E8(void *, int);

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const
    {
        if (i >= 0)
            return i < count ? entries[i] : 0;
        return 0;
    }
};
struct Actor;
struct VTable {
    void *unused[2];
    s32 (*kind)(Actor *);
};
struct Actor { VTable *vt; };

extern s8 D_00733B40;
extern Handler D_00733B50;
extern const void *D_006ABA10;
extern s8 D_00733B48;
extern Handler D_00733B58;
extern const void *D_006ABA00;
extern "C" void func_0017F138(void *, f32);
extern "C" void func_0017E988(void *, f32, f32, f32);

extern "C" int func_001A0350(u8 *p)
{
    void *first = p + 0x464;
    void *second = p + 0x540;
    if (!D_00733B40) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00733B40 = 1;
        D_00733B50.vt = &D_006ABA10;
    }
    if (!D_00733B48) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00733B48 = 1;
        D_00733B58.vt = &D_006ABA00;
    }
    *(s32 *)(p + 0x458) = 0;
    p[0x700] = 1;
    func_0018B5E8(first, 1);
    *(Handler **)(p + 0x534) = 0;
    func_0018B5E8(second, 1);
    func_0018B5E8(p + 0x628, 1);
    func_0018B5E8(p + 0x648, 1);

    Actor *actor = *(Actor **)(p + 0x660);
    /* matching device: issue the receiver load separately from the vtable load. */
    asm("" : "+r"(actor) : : "memory");
    s32 idx = actor->vt->kind(*(Actor **)(p + 0x660)) == 2 ? 10 : 12;

    State *state = (State *)(p + 0x500);
    state->item = (*(Table **)(p + 0x78))->get(idx);
    state->flag = 0;
    state->active = 1;
    state->timer = 0;
    *(Handler **)(p + 0x534) = &D_00733B58;
    func_0018B5E8(second, 3);
    *(s32 *)(p + 0x5AC) = 0;
    func_0017F138(p + 0x58C, 0.5f);
    func_0018B5E8(p + 0x5B0, 3);
    p[0x4D9] = 0;
    *(s32 *)(p + 0x4CC) = 2;
    func_0017E988(p + 0x470, 100.0f, 0.0f, 0.0f);
    *(f32 *)(p + 0x4DC) = *(f32 *)(p + 0x4D0) = 0.0f;
    p[0x4D8] = 0;
    *(f32 *)(p + 0x4D4) = 0.05f;
    *(s32 *)(p + 0x4E8) = 0;
    func_0018B5E8(p + 0x4F4, 3);
    return 0;
}
