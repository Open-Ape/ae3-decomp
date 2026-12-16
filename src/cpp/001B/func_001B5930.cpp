#include "common.h"

extern const void *D_006ACEE0;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006ACEE0) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int func_0018B5E8(void *, int);
extern const void *D_006ACED0;

struct Handler2 {
    const void *vt;
    Handler2() : vt(&D_006ACED0) {}
};

struct Param {
    u8 pad[0x1F8];
    f32 unk1F8;
    u8 pad1FC[0x200 - 0x1FC];
    f32 unk200;
    u8 pad204[0x208 - 0x204];
    f32 unk208;
};

struct Mover {
    u8 pad[0x4];
    void *body;
    u8 pad8[0x5C - 0x8];
    s32 mode;
    f32 unk60;
    f32 unk64;
    bool b68;
    bool b69;
    u8 pad6A;
    bool b6B;
    f32 unk6C;
    u8 pad70[0x78 - 0x70];
    void *handler;
    u8 pad7C[0x84 - 0x7C];
    u8 steps[4];
};

struct Body {
    u8 pad[0x148];
    s32 unk148;
    f32 unk14C;
    s32 unk150;
    f32 unk154;
    f32 unk158;
    u8 pad15C[0x170 - 0x15C];
    s32 unk170;
};

struct Data {
    u8 pad0[0x2C];
    f32 speed;
};

extern "C" void func_0017E988(Mover *, f32, f32, f32);

extern "C" int func_001B5930(u8 *p)
{
    static Handler handler;
    static Handler2 handler2;
    Body *b = *(Body **)(p + 0x28);
    b->unk150 = -1;
    b->unk148 = -1;
    b->unk170 = 1;
    b->unk158 = b->unk14C = b->unk154 = 0.0f;
    State *state = (State *)(p + 0x4F0);
    state->item = (*(Table **)(p + 0x70))->get(3);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler2 **)(p + 0x524) = &handler2;
    func_0018B5E8(p + 0x530, 3);
    Param *q = *(Param **)(p + 0x20);
    ((Mover *)(p + 0x3D0))->b69 = true;
    ((Mover *)(p + 0x3D0))->body = *(Body **)(p + 0x28);
    ((Mover *)(p + 0x3D0))->mode = 2;
    func_0017E988((Mover *)(p + 0x3D0), q->unk200, q->unk1F8, q->unk208 * 0.017453291f);
    ((Mover *)(p + 0x3D0))->unk6C = ((Mover *)(p + 0x3D0))->unk60 = 0.0f;
    ((Mover *)(p + 0x3D0))->unk64 = (*(Data **)(p + 0x1C))->speed;
    ((Mover *)(p + 0x3D0))->b68 = false;
    ((Mover *)(p + 0x3D0))->b6B = false;
    ((Mover *)(p + 0x3D0))->handler = &handler;
    func_0018B5E8(p + 0x454, 3);
    return 0;
}
