#include "common.h"

extern const void *D_006AC568;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AC568) {}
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

struct Name {
    u128 a, b;
    Name(const Name &o) { *this = o; }
};
struct Point {
    u128 q;
    Point(const Point &o) : q(o.q) {}
};
struct Body {
    u8 pad[0x40];
    Point pos;
};
struct State2 {
    void *table;
    u8 pad4[4];
    s32 timer;
    bool flag, pad, active;
    u8 pad13[9];
    void *handler;
};
struct Self {
    u8 pad[0x38];
    Body *body;
    u8 pad3C[0x65C - 0x3C];
    State2 state;
    u8 pad678[0x680 - 0x678];
    u8 steps[0x790 - 0x680];
    u128 pos;
    u8 pad7A0[0x7B4 - 0x7A0];
    f32 unk7B4;
    s32 unk7B8;
    u8 pad7BC[0x7C8 - 0x7BC];
    s32 unk7C8;
    s32 unk7CC;
    u8 pad7D0[0x3EFC - 0x7D0];
    u8 unk3EFC[4];
    u8 unk3F00[1];
};

extern u8 D_00734260[];
extern "C" const Name D_006D4120;
extern "C" const Name D_006D4140;
extern "C" void *func_00275FF8(Body *) throw();
extern "C" s32 func_0018BEDC(void *, Name, void *, s32) throw();
extern "C" s32 func_0018C12C(void *, Name, Point, f32) throw();

extern "C" int func_001AA0DC(Self *self)
{
    static Handler handler;
    self->state.timer = 0;
    self->state.flag = 0;
    self->state.table = D_00734260;
    self->state.active = 0;
    self->state.handler = 0;
    func_0018B5E8(self->steps, 3);
    self->unk7B8 = 16;
    self->pos = self->body->pos.q;
    func_0018BEDC(self->unk3EFC, D_006D4120, func_00275FF8(self->body), 1);
    func_0018C12C(self->unk3F00, D_006D4140, self->body->pos, 1.0f);
    self->unk7CC = 0;
    self->unk7C8 = 0;
    self->unk7B4 = 0.5f;
    return 0;
}
