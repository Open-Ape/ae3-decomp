#include "common.h"

struct Model { u8 pad[0x114]; f32 blend; };
struct boss_Beam { u8 pad[0x5B0]; };

/* Inferred from the common timer test, the repeated part calls and the two counters. */
struct Actor {
    u8 pad[0x60];
    s32 state;
    u8 gap64[8];
    f32 timer;
    u8 gap70[4];
    s32 frames;
    bool paused;
    u8 gap79[2], active;
    f32 delay;
    u8 gap80[0x60];
    Model *model;
    u8 gapE4[0x106];
    u8 ready;
    u8 gap1EB[0x585];
    u8 mouth[0x4D0];
    u8 glow[0x900];
    u8 beam[0x584];
    f32 current, level, maximum;
    u8 gap1AD0[0x7B4];
    s32 ticks, limit;
    boss_Beam *mark;

    void pause()
    {
        frames = 0;
        paused = true;
    }
    f32 ratio() const { return current / maximum; }
};

extern "C" {
void func_0010CD14(void *);
void func_0010CD9C(void *);
void func_0010CD64(void *, f32);
void func_00104470(void *, s32);
void func_001043E8(Actor *, s32, u8);
s32 func_0010F894(Model *);
void boss_Beam_construct(boss_Beam *, s32, const char *, Actor *);
f32 func_0010B138(const char *, s32);
s32 boss_Cutin_create(const char *, u8, f32);
void func_0010EFE0(Model *, const char *);
extern const char D_006C12B8[], D_006C12D0[], D_006C12E8[], D_006C1330[];
extern const char D_006C18A8[], D_006C18B8[], D_006C18C8[];

void func_00484A24(Actor *p)
{
    s32 state = -1;
    if (!p->paused && !(p->timer > 0.0f))
        state = p->state;
    switch (state) {
    case 0: {
        p->active = 0;
        func_0010CD14(p->mouth);
        if (p->mark)
            func_00104470(p->mark, 1);
        boss_Beam *mark = (boss_Beam *)::operator new(sizeof(boss_Beam));
        boss_Beam_construct(mark, func_0010F894(p->model), D_006C18A8, p);
        p->mark = mark;
        p->model->blend = 0.0f;
        f32 percent = p->ratio() * 100.0f;
        if (percent < func_0010B138(D_006C18B8, 1))
            func_0010EFE0(p->model, D_006C12B8);
        else if (percent < func_0010B138(D_006C18B8, 2))
            func_0010EFE0(p->model, D_006C12E8);
        else
            func_0010EFE0(p->model, D_006C1330);
        boss_Cutin_create(D_006C18C8, 0, 0.0f);
        func_00104470(p, 1);
        p->ticks = 0;
        f32 ratio = p->ratio();
        p->timer = 2.0f;
        if (ratio >= 0.66f)
            p->limit = 2;
        else if (ratio >= 0.33f)
            p->limit = 3;
        else
            p->limit = 4;
        p->ready = 0;
        func_0010CD64(p->glow, 0.333f);
        func_0010CD14(p->beam);
        p->active = 0;
        break;
    }
    case 1:
        p->pause();
        if (++p->ticks > p->limit) {
            func_0010EFE0(p->model, D_006C12D0);
            func_00104470(p->mark, 1);
            func_0010CD9C(p->beam);
            func_00104470(p, 1);
            p->mark = 0;
        }
        break;
    case 2:
        func_00104470(p, 1);
        p->pause();
        p->model->blend = 0.3f;
        break;
    case 3:
        func_0010CD9C(p->mouth);
        p->ready = 1;
        p->delay = 0.5f;
        func_001043E8(p, 1, 1);
        break;
    }
}
}
