#include "common.h"

typedef struct { u8 pad[0xC]; f32 level; } Cfg;
typedef struct {
    u8 pad[0x5C];
    Cfg *cfg;
    u8 pad60[5];
    u8 started;
} boss_Cutin;

extern s32 D_006A3318;
extern s32 D_006A331C;
extern f32 D_00635488;
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
void func_002ABCA0(s32, f32, f32);
void func_002B8354(s32, f32, f32);
void func_00168AD8(f32, f32);
void func_00168838(f32, f32);

void boss_Cutin_virtual_2C(boss_Cutin *self)
{
    s32 buf[4];
    f32 zero, fade, v;
    self->started = 1;
    func_0020AD90(buf, 1, 0, 0, 0);
    entities_setRunningKinds(buf[0]);
    fade = 0.08f;
    zero = 0.0f;
    func_002ABCA0(D_006A3318, zero, fade);
    func_002B8354(D_006A331C, zero, fade);
    v = self->cfg->level * D_00635488 + 0.2f;
    func_00168AD8(v, 0.7f);
    func_00168838(v, 0.5f);
}
