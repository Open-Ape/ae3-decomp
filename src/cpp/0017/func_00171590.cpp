#include "common.h"

extern const void *D_006A6240;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006A6240) {}
};

struct Table {
    u8 pad[0x38];
    s32 *entries;
    int count;
    s32 get(int i) const { return i < count ? entries[i] : 0; }
};
extern "C" int func_0018B5E8(void *, int);

struct Param {
    u8 pad[0x1C4];
    f32 unk1C4;
    u8 pad1C8[0x1D0 - 0x1C8];
    f32 unk1D0;
    u8 pad1D4[0x1F8 - 0x1D4];
    f32 unk1F8;
    f32 unk1FC;
    f32 unk200;
    u8 pad204[0x208 - 0x204];
    f32 unk208;
    u8 pad20C[0x21C - 0x20C];
    f32 unk21C;
    u8 pad220[0x258 - 0x220];
    s32 unk258;
};

struct Mover {
    u8 pad[0x4];
    void *body;
    u8 pad8[0x44 - 8];
    f32 unk44;
    u8 pad48[0x5C - 0x48];
    s32 mode;
    f32 unk60;
    f32 speed;
    bool b68;
    bool b69;
    u8 pad6A[2];
    f32 unk6C;
    u8 pad70[8];
    Handler *handler;
    u8 pad7C[0x84 - 0x7C];
    u8 steps[1];
};

struct Name { u128 a, b; };
struct Body {
    u8 pad[0x40];
    s128 pos;
};

extern const Name D_006CE480;
extern "C" void *func_00275FF8(Body *);
extern "C" s32 func_0018BEDC(void *, Name *, void *, s32);

struct Self {
    u8 pad0[0x30];
    Param *param;
    Body *body;
    u8 pad38[0x58];
    Table *table;
    u8 pad94[0x42C];
    Mover mover;
    u8 pad548[0x264];
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    bool flag;
    u8 pad7BD[0xF];
    void *current;
    bool active;
    u8 pad7D1[0xB];
    u8 steps[1];
    u8 pad7DD[0x3E3];
    u8 handle[4];
};

extern "C" void func_0017E988(Mover *, f32, f32, f32);
extern "C" void func_00276DF4(void *, s32, u32, s32);

extern "C" int func_00171590(Self *self)
{
    static Handler handler;
    Param *p = self->param;
    self->current = self->steps;
    f32 ang = p->unk21C * 0.017453291f;
    f32 r = p->unk1D0;
    bool z = p->unk258 == 0;
    self->x = r;
    self->y = 40.0f;
    self->z = r;
    self->angle = ang;
    self->flag = z;
    self->mover.b69 = 1;
    self->mover.body = self->body;
    self->mover.mode = 2;
    self->active = 0;
    func_0017E988(&self->mover, p->unk200, p->unk1F8, p->unk208 * 0.017453291f);
    Param *q = self->param;
    self->mover.unk44 = q->unk1FC;
    self->mover.unk6C = 0.0f;
    self->mover.unk60 = 100.0f;
    self->mover.speed = q->unk1C4;
    self->mover.b68 = 0;
    self->mover.handler = &handler;
    func_0018B5E8(self->mover.steps, 3);
    func_00276DF4(self->body, self->table->get(4), 0, 0);
    Name name = D_006CE480;
    func_0018BEDC(self->handle, &name, func_00275FF8(self->body), 1);
    return 0;
}
