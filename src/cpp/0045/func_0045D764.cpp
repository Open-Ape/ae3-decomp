// func_0045D764: state 1 of the object that boss_Goliac2_doUpdate updates. It resets the three part states and
// starts the delayed effects, sets the frame range and shows the first effect once 24 seconds have passed, and
// leaves the state when the playback reaches the start frame. Between 24.0 and 24.1 seconds it also fires the ray
// effect with a message.
#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" s64 D_006A2F28;
static inline s64 nextSerial() { return D_006A2F28++; }

struct Message {
    s128 direction;
    s128 position;
    f32 scale;
    s128 key;
    s64 serial;
    Message(s128 dir, s128 pos, f32 s, s128 k)
        : direction(dir), position(pos), scale(s), key(k), serial(nextSerial()) {}
};

/* The two frame limits and the playback position are inferred from the time checks. */
struct Cursor { u8 pad[0x24]; f32 time; };
struct Playback {
    u8 pad[0x124];
    Cursor *cursor;
    u8 pad128[0x28];
    f32 start, end;
};
struct PartState {
    u8 enabled[3], pad;
    f32 angle[3], speed[3];
};
struct Delay { u8 pad[0x80]; };

struct Object {
    u8 pad[0x60];
    s32 step;
    u8 pad64[8];
    f32 timer;
    u8 pad70[8];
    u8 disabled;
    u8 pad79[0xBB];
    Playback *playback;
    u8 pad138[0x118];
    u8 left[0xA20];
    u8 right[0x880];
    Delay delays[5];
    u8 pad1770[0x12B0];
    u8 ray[0x410];
    PartState state;
};

extern "C" {
extern s128 D_006BC4B0;
extern s32 D_0072DDA8;
void func_001043E8(Object *, s32, u8);
void func_00104470(Object *, s32);
f32 func_001044B8(Object *, s32);
s128 func_00108830(void);
void func_00108CD8(void *, Vec, Vec, Object *, f32, Message);
f32 func_0010B0D4(s32, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
void func_0045D764(Object *self);
}

void func_0045D764(Object *self)
{
    f32 start = func_0010B0D4(0, 0) * 0.03333333f;
    s32 step = -1;
    if (!self->disabled && !(self->timer > 0.0f))
        step = self->step;

    switch (step) {
    case 0: {
        PartState *state = &self->state;
        self->playback->cursor->time = 0.0f;
        for (s32 i = 0; i < 3; i++) {
            state->angle[i] = 0.0f;
            state->speed[i] = 0.0f;
            state->enabled[i] = 0;
        }
        func_00104470(self, 1);
        func_0010CD64(&self->delays[0], 5.0f);
        func_0010CD64(&self->delays[1], 13.0f);
        func_0010CD64(&self->delays[2], 17.6f);
        func_0010CD64(&self->delays[3], 19.6f);
        func_0010CD64(&self->delays[4], 21.6f);
        D_0072DDA8 = 3;
        break;
    }
    case 2:
        if (start <= self->playback->cursor->time)
            func_001043E8(self, 2, 1);
        break;
    case 1:
        if (func_001044B8(self, 0) >= 24.0f) {
            func_00104470(self, 1);
            f32 first = func_0010B0D4(0, 0) * 0.03333333f;
            f32 last = func_0010B0D4(0, 1);
            Playback *playback = self->playback;
            playback->start = first;
            playback->end = (last - 1.0f) * 0.03333333f;
            func_0010D080(self->left, makeVec4(0.0f, 14.0f, 20.0f, 0.0f));
            func_0010CD14(self->left);
            func_0010CD14(self->right);
        }
        break;
    }

    if (func_001044B8(self, 0) >= 24.0f && func_001044B8(self, 0) <= 24.1f) {
        s128 key = D_006BC4B0;
        s128 direction = makeVec4(0.0f, 0.0f, -1.0f, 0.0f);
        s128 position = func_00108830();
        Message message(direction, position, 20.0f, key);
        f32 depth = 25.0f;
        s128 to = makeVec4(100.0f, 30.0f, depth, 0.0f);
        s128 from = makeVec4(-100.0f, 30.0f, depth, 0.0f);
        func_00108CD8(self->ray, (Vec)from, (Vec)to, self, 15.0f, message);
    }
}
