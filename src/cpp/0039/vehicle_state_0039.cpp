#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the state update, the seven effect parts and the timers. */
struct Part {
    u8 pad[0x68];
    s32 state, previous;
    s32 getState() const { return state; }
};
struct Model {
    u8 pad[0xA4];
    s32 fadeA4;
    u8 padA8[0x48];
    bool turning;
    u8 padF1[0x2C];
    bool moving;
    void setTurning(bool on) { turning = on; }
};
struct Motion {
    s128 direction, position;
    u8 pad20[0xE4];
    f32 speed, range;
};
struct Owner {
    u8 pad0[0x770];
    u8 fade[8];
    f32 fadeLimit;
    u8 pad77C[0x44];
    Motion motion;
    Model *model;
    u8 pad8D4[0x94];
    s32 state;
    u32 frames;
    s32 step;
    f32 time;
    u8 pad978[8];
    s64 serial;
    u8 pad988[8];
    bool flag990;
    u8 pad991[3];
    f32 delay;
    void *spark;
    u8 pad99C[0xB4];
    f32 deadTime;
    u8 padA54[0xC];
    Part parts[7];
};

extern "C" {
extern f32 D_00635488;
void func_0039D108(Owner *, s32);
void func_0039B104(void *, u8);
void func_0039F684(Owner *);
void func_003A0670(Motion *, s128, s128);
void func_0039F80C(Owner *);
void func_0039F840(Owner *);
void func_0039F6D4(Owner *);
void func_0039F928(Owner *);
void func_0039F708(Owner *);
void func_00168A3C();
void func_003A63F0(void *, s128, s128);
}

/* Moves a part to its next state, except a part already in the kept one. */
static inline void setPartUnless(Owner *self, s32 i, s32 kept, s32 next)
{
    if (self->parts[i].getState() != kept)
        self->parts[i].state = next;
}

/* matching device: pack the low pair first; the shared helper packs the high pair first. */
static inline s128 packVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

extern "C" void func_0039CD40(Owner *self, s32 state)
{
    s32 old = self->state;
    self->state = state;
    self->frames = 0;
    if (old == 11)
        self->flag990 = false;
    switch (state) {
    case 1:
        self->delay = D_00635488 * 30.0f;
        func_0039D108(self, 2);
        self->model->moving = true;
        self->model->setTurning(false);
        break;
    case 2:
        self->delay = D_00635488 * 30.0f;
        self->model->moving = true;
        break;
    case 3:
        self->model->setTurning(true);
        if (old >= 5 && old <= 7)
            func_0039B104(self->spark, 0);
        else if (old == 1)
            func_0039D108(self, 1);
        setPartUnless(self, 0, 1, 2);
        setPartUnless(self, 5, 1, 2);
        setPartUnless(self, 6, 1, 2);
        setPartUnless(self, 1, 1, 0);
        setPartUnless(self, 2, 1, 0);
        setPartUnless(self, 3, 1, 0);
        setPartUnless(self, 4, 1, 0);
        func_0039F684(self);
        break;
    case 4:
        func_003A0670(&self->motion, m2c_ee_vec4_bits(0.0f, 2000.0f, 0.0f, 0.0f), self->motion.position);
        self->time = 0.0f;
        func_0039D108(self, 10);
        self->model->setTurning(false);
        setPartUnless(self, 0, 1, 3);
        setPartUnless(self, 5, 1, 3);
        setPartUnless(self, 6, 1, 3);
        func_0039F80C(self);
        func_0039F840(self);
        break;
    case 5:
        func_0039D108(self, 11);
        self->serial++;
        self->model->setTurning(false);
        func_0039F6D4(self);
        break;
    case 6:
        func_0039D108(self, 13);
        self->serial++;
        self->model->setTurning(false);
        func_0039F6D4(self);
        break;
    case 7:
        func_0039D108(self, 15);
        self->serial++;
        self->model->setTurning(false);
        setPartUnless(self, 0, 1, 3);
        setPartUnless(self, 5, 1, 3);
        setPartUnless(self, 6, 1, 3);
        func_0039F928(self);
        func_0039F708(self);
        func_00168A3C();
        break;
    case 8:
        func_0039D108(self, 17);
        self->serial++;
        self->model->setTurning(false);
        func_0039F6D4(self);
        break;
    case 9:
        func_0039D108(self, 16);
        self->serial++;
        self->model->setTurning(false);
        func_0039F6D4(self);
        break;
    case 10:
        break;
    case 11:
        self->flag990 = true;
        func_0039D108(self, 18);
        for (s32 i = 0; i < 7; i++)
            setPartUnless(self, i, 1, 0);
        break;
    case 12:
        func_003A0670(&self->motion, m2c_ee_vec4_bits(0.0f, 500.0f, 0.0f, 0.0f), self->motion.position);
        func_0039D108(self, 3);
        for (s32 i = 0; i < 7; i++)
            setPartUnless(self, i, 1, 2);
        break;
    case 13:
        func_0039D108(self, 0);
        func_003A63F0(self->fade, self->motion.position, packVec4(10.0f, 10.0f, 10.0f, 0.0f));
        self->fadeLimit = 2.0f;
        self->model->fadeA4 = 0;
        self->deadTime = 0.0f;
        break;
    }
    self->step = 0;
}
