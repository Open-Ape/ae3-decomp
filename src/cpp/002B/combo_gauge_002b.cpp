#include "common.h"

/* Layout inferred from the update and draw functions. The parts are shown with separate alpha values. */
struct ComboGauge {
    s32 group;
    f32 frame, frameEnd;
    bool shown;
    s32 state, previous;
    f32 blend;
    s32 digit, bonus, base, cover;
    f32 value;
    s32 held;
};
struct Mode {
    virtual s32 kind();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual s32 ready();
};
struct Owner {
    virtual void slot0();
    virtual void slot1();
    virtual Mode *find(s128);
};
struct Players { u8 pad[108]; s32 kind[4]; s32 current; };
struct Stick { u8 pad[16]; f32 x, y; };
struct Fade { u8 pad[132]; f32 level; };

extern "C" {
extern Players D_00649910;
extern Stick D_006496F8;
extern s32 D_00698E48[];
extern void *D_006A3318;
extern Fade *D_006A331C;
extern s128 D_006F6F60, D_006F7270;
Owner *func_00221644();
s32 func_00292DDC();
s32 func_0029D7E8();
s32 func_002A1988();
f32 func_002ABCB4(void *);
s32 func_002B803C(Fade *);
s32 func_0036F508(void *, s32, s32);
void func_0038D9CC(s32, s32);
void func_0038DBF8(s32, f32, u8);
void func_0038DC78(s32, s32, u8, f32);
void func_0038F10C(s32, f32);
void func_0038F5D4(s32, s32, f32);
void func_0038F858(s32, f32, f32, f32);
}

static inline s32 currentKind(Players *players)
{
    s32 *kind = players->kind;
    kind += players->current;
    return *kind;
}

/* Fades the gauge in while the player can move and out otherwise. */
extern "C" void func_002B20C0(ComboGauge *self)
{
    bool active = false;
    if (currentKind(&D_00649910) == 3)
        active = ((s32)(D_006496F8.x * 100.0f) != 0) | ((s32)(D_006496F8.y * 100.0f) != 0);
    if (D_006A331C->level < 1.0f)
        active = false;
    if (func_00292DDC())
        active = false;
    if (func_002A1988())
        active = false;
    if (func_002B803C(D_006A331C))
        active = false;
    if (!(u8)func_00221644()->find(D_006F7270)->ready())
        active = false;
#ifndef VERSION_SCPS_15096
    Mode *mode = func_00221644()->find(D_006F6F60);
    if (mode->kind() == 1)
        active = false;
    if (mode->kind() == 24)
        active = false;
    if (mode->kind() == 12)
        active = false;
    if (mode->kind() == 18)
        active = false;
    if (mode->kind() == 29)
        active = false;
    if (mode->kind() == 23)
        active = false;
#endif
    if (active) {
        if (func_0029D7E8()) {
            self->frame = 0.0f;
            self->blend = 0.0f;
            self->shown = false;
        } else {
            self->value = func_0036F508(D_00698E48, 0, 4);
            if (self->frameEnd <= self->frame)
                self->frame = self->frameEnd;
            else
                self->frame += 1.0f;
            self->shown = true;
            self->blend = 1.0f;
        }
    } else {
        if (self->frame <= 1.0f) {
            self->frame = 0.0f;
        } else {
            self->frame -= 1.0f;
            self->value = func_0036F508(D_00698E48, 0, 4);
        }
        self->blend = 0.0f;
        self->shown = false;
    }
}

extern "C" void func_002B2348(ComboGauge *self)
{
    if (self->group == 0 || self->frame <= 0.0f)
        return;
    f32 alpha = func_002ABCB4(D_006A3318);
    func_0038D9CC(self->group, 12);
    func_0038F10C(self->group, self->frame);
    if (self->shown)
        func_0038F858(self->group, self->frame, 1.0f, 1.0f);
    func_0038DBF8(self->group, alpha, 0);
    if (self->state == 2) {
        func_0038F5D4(self->group, self->digit, self->value);
        func_0038DC78(self->group, self->base, 0, alpha);
        func_0038DC78(self->group, self->bonus, 0, 0.0f);
        if (self->previous != self->state)
            self->held = 0;
        if (self->held++ >= 4) {
            func_0038DC78(self->group, self->digit, 0, 0.0f);
            func_0038DC78(self->group, self->cover, 0, alpha);
        } else {
            func_0038DC78(self->group, self->digit, 0, alpha);
            func_0038DC78(self->group, self->cover, 0, 0.0f);
        }
    } else if (self->state == 1) {
        func_0038F5D4(self->group, self->digit, self->value);
        func_0038DC78(self->group, self->base, 0, 0.0f);
        func_0038DC78(self->group, self->bonus, 0, alpha * 0.3f);
        func_0038DC78(self->group, self->cover, 0, 0.0f);
    } else if (self->state == 0) { /* same display as state 1 */
        func_0038F5D4(self->group, self->digit, self->value);
        func_0038DC78(self->group, self->base, 0, 0.0f);
        func_0038DC78(self->group, self->bonus, 0, alpha * 0.3f);
        func_0038DC78(self->group, self->cover, 0, 0.0f);
    } else if (self->state == 3) {
        func_0038F5D4(self->group, self->digit, self->value);
        func_0038DC78(self->group, self->digit, 0, alpha * 0.5f);
        func_0038DC78(self->group, self->base, 0, 0.0f);
        func_0038DC78(self->group, self->bonus, 0, 0.0f);
        func_0038DC78(self->group, self->cover, 0, alpha);
    } else {
        func_0038F5D4(self->group, self->digit, self->value);
        func_0038DC78(self->group, self->base, 0, 0.0f);
        func_0038DC78(self->group, self->bonus, 0, 0.0f);
        func_0038DC78(self->group, self->cover, 0, 0.0f);
    }
    self->previous = self->state;
}
