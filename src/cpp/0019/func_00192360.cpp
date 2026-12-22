#include "common.h"

struct Table {
    u8 pad[0x38];
    s32 *entries;
    int count;
    s32 get(int i) const { return i < count ? entries[i] : 0; }
};

struct Param {
    u8 pad[0x1C0];
    f32 unk1C0;
    u8 pad1C4[0x21C - 0x1C4];
    f32 unk21C;
    f32 unk220;
    u8 pad224[0x258 - 0x224];
    s32 unk258;
};

struct Self {
    u8 pad0[0x28];
    Param *param;
    void *body;
    u8 pad30[0x70];
    Table *table;
    u8 padA4[0x6BC - 0xA4];
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    bool flag;
    u8 pad6CD[0xF];
    void *current;
    bool active;
    u8 pad6E1[3];
    u8 steps[1];
};

extern "C" void func_00276DF4(void *, s32, u32, s32);

/* Resets the turn settings from the parameters (angle in degrees) and starts the third table entry. */
extern "C" int func_00192360(Self *self)
{
    self->active = 0;
    Param *p = self->param;
    f32 angle = p->unk21C * 0.017453291f;
    f32 x = p->unk220;
    f32 z = p->unk1C0;
    self->x = x;
    self->angle = angle;
    self->y = 40.0f;
    self->flag = p->unk258 == 0;
    self->z = z;
    self->current = self->steps;
    func_00276DF4(self->body, self->table->get(2), 0, 0);
    return 0;
}
