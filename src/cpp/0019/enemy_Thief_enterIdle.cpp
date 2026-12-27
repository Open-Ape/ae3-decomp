#include "common.h"
#include "game/enemies/enemy_Thief.h"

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

extern "C" void Puppet_play(void *, s32, u32, s32);

/* Resets the turn settings from the parameters (angle in degrees) and starts the third table entry. */
extern "C" int enemy_Thief_enterIdle(enemy_Thief *self)
{
    self->unknown_6E0 = 0;
    Param *p = self->param;
    f32 angle = p->unk21C * 0.017453291f;
    f32 x = p->unk220;
    f32 z = p->unk1C0;
    self->unknown_6C0 = x;
    self->angle = angle;
    self->unknown_6C4 = 40.0f;
    self->unknown_6CC = p->unk258 == 0;
    self->unknown_6C8 = z;
    self->unknown_6DC = (u8 *)&self->unknown_6E4;
    Puppet_play(self->body, ((Table *)self->table)->get(2), 0, 0);
    return 0;
}
