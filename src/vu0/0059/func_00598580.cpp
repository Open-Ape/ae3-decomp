#include "common.h"

namespace {

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Field names inferred from the angle, animation and effect updates. */
struct Vectors {
    u8 pad[0x90];
    Vec previous, current;
    u8 padB0[0x24];
    u8 contact;
};
struct Turn {
    f32 time, length;
    u8 pad8[8];
    f32 angle, start, end;
};
struct Body {
    u8 pad[0xF0];
    Turn turn;
    u8 pad10C[0x3D0 - 0x10C];
    u8 voice[0x41C - 0x3D0];
    Vectors *vectors;
    u8 pad420[0x48C - 0x420];
    s32 flags;
    u8 pad490[0x7D0 - 0x490];
    s32 cooldown;
    u8 pad7D4[0x844 - 0x7D4];
    s32 reversed;
};
struct Effect {
    u8 pad[0x58];
    bool active;
    u8 pad59[3];
    s32 count;
    u8 pad60[0x50];
    s64 serial;
    u8 padB8[0xC];
    s32 enabled, pending;
    u8 padCC[0x50];
    s32 kind;
};
struct State {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x40 - 0x24];
    Effect effect;
    u8 pad160[0xC];
    s32 motion, contacts, stage, frames;
    f32 speed, direction;
    s32 remaining, delay, timer, aligned;
};
struct Name { u8 text[0x30]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Endpoint { u8 pad[0x10]; f32 scale; };
struct Params {
    u8 pad[0xC0];
    Endpoint *first, *second;
    u8 padC8[0x14];
    f32 start, end;
};
struct Config { u8 pad[0x34]; f32 value; };
struct Game { u8 pad[0xF0]; Config *config; };
struct Event { u8 pad[0x38]; u8 flags; };
struct System { void (**methods)(System *, s32); };

static inline f32 low(Vec v)
{
    f32 x;
    /* matching device: transfer the low word of the packed vector to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

}

extern "C" {
extern Params *D_006971D8;
extern Game *D_00697CF4;
extern void *D_00697CF8;
extern f32 D_00635484;
extern const char D_0070E390[], D_0070E3A0[], D_0070E3B0[];
f32 func_0034522C(Body *);
void func_00350FA8(Name *, const char *);
void *func_00344DA0(Body *);
Node *func_0031AF8C(void *, Name *, s32, f32);
void func_00345520(Body *, f32);
void func_0034528C(Body *, f32);
s32 func_003439A0(Body *, s32);
System *func_0032161C();
f32 func_003320BC(Turn *, f32, f32, f32);
s32 func_003455A4(Body *, f32, f32);
void func_00345570(Body *, f32);
void func_00598A40(State *);
void func_00353C74(Effect *);
void func_00349B50(void *, const char *);
/* matching device: the serial is passed as a whole doubleword, where the definition declares a word. */
Event *func_00333A2C(Body *, Effect *, s32, s64, f32, f32);
void func_0031C314(void *, Event *);
}

extern "C" s32 func_00598580(State *self)
{
    s32 moving = 0;
    s32 turn = 1;
    Body *body = self->body;
    Vec current = body->vectors->current;
    Vec previous = body->vectors->previous;
    Vec product = __builtin_mips5900_vmul(15, current, previous, current);
    product = __builtin_mips5900_vaddbc(11, product, product, 2, product);
    product = __builtin_mips5900_vaddbc(15, product, product, 4, product);
    Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(current, previous), previous, current);
    f32 side = low((Vec)__builtin_mips5900_prot3w((Words)cross));
    f32 dot = low(product);

    if (func_0034522C(body) == 0.0f) {
        if (--self->remaining == 0) {
            const char *label = self->motion == 0 || self->motion == 2 ? D_0070E3A0 : D_0070E390;
            Name name;
            func_00350FA8(&name, label);
            func_0031AF8C(func_00344DA0(body), &name, 8, 1.0f)->part->enabled = 1;
            if (self->direction < 0.0f)
                body->reversed = 1;
            func_00345520(body, -156.0f);
            D_006971D8->start = 0.0f;
            D_006971D8->end = 0.4f;
            self->stage = 3;
            return 0;
        }
    } else {
        self->remaining = (s32)(D_00635484 * 6.4999986f * 0.016666666f);
        if (dot > 0.999391f) {
            if (--self->aligned <= 0) {
                self->speed = 0.0f;
                self->timer = self->delay = (s32)(D_00635484 * 8.499998f * 0.016666666f);
                func_0034528C(body, 6.2831845f);
                turn = 0;
            }
        } else {
            if (--self->delay == 0 || self->direction == 0.0f) {
                f32 *direction = &self->direction;
                *direction = side < 0.0f ? -1.0f : 1.0f;
            }
            /* matching device: compute the unsigned turn after the direction decision. */
            f32 magnitude;
            __asm__("abs.s %0,%1" : "=f"(magnitude) : "f"(side));
            f32 delta;
            /* matching device: keep the clamp with the signed turn. */
            __asm__("max.s %0,%1,%2" : "=f"(delta) : "f"(magnitude * 17.453289f), "f"(0.0f));
            if (side < 0.0f)
                delta = -delta;
            f32 limit = 26.179935f;
            self->speed = ((self->speed + delta) >? -limit) <? limit;
            if (__builtin_fabsf(self->speed) >= limit)
                --self->timer;
            moving = func_003439A0(body, 2);
            f32 angle = body->turn.angle;
            body->turn.end = angle;
            body->turn.length = 0.0f;
            body->turn.time = 0.0f;
            body->turn.start = angle;
            self->aligned = 2;
        }
        System *system = func_0032161C();
        system->methods[7](system, 1);
    }

    if (turn)
        func_003320BC(&body->turn, self->speed, -3.1415927f, 3.1415927f);
    if (moving) {
        f32 speed = self->speed;
        /* matching device: take the magnitude in the second float argument. */
        __asm__("abs.s %0,%0" : "+f"(speed));
        func_003455A4(body, 3.0f, speed / 6.981316f * 4.8f);
    } else
        func_00345570(body, 0.8f);
    /* matching device: hold the enable value across both calls. */
    s32 enable = 1;
    func_00598A40(self);
    if (body->vectors->contact && body->cooldown <= 0 && ++self->contacts >= 4) {
        self->contacts = 0;
        self->effect.kind = 4;
        func_00353C74(&self->effect);
        self->effect.pending = enable;
        self->effect.enabled = enable;
        self->effect.active = false;
        /* matching device: read the flags before the count is cleared. */
        s32 flags = body->flags;
        self->effect.count = 0;
        body->flags = flags & ~0x2000;
        func_00349B50(body->voice, D_0070E3B0);
    }
    if (self->frames >= 3 && (u32)self->motion - 2 < 2) {
        Effect *effect = &self->effect;
        if (self->effect.pending > 0) {
            Params *params = D_006971D8;
            params->end = params->start = 0.4f;
            params->first->scale = 4.0f;
            params->second->scale = 4.0f;
            Event *event = func_00333A2C(self->body, effect, 0, self->effect.serial,
                                         D_00697CF4->config->value, 4.0f);
            event->flags |= 1;
            func_0031C314(D_00697CF8, event);
        }
    }
    ++self->frames;
    return 0;
}
