#include "common.h"
#include "m2c_ee_packed.h"

namespace {

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Roles inferred from the target table, sight line, rifle sound and effect. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Body {
    u8 pad[0x20];
    Vec position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    Vec direction;
    s32 time, length;
    u8 padF8[8];
    f32 angle, start, end;
    u8 pad10C[0x3D0 - 0x10C];
    Body *sound;
    u8 pad3D4[0x7C0 - 0x3D4];
    f32 speed;
    bool moving() const { return speed != 0.0f; }
};
struct Factory { void *(**methods)(Factory *, Body *); };
struct Targets {
    void *start;
    Body **items;
    s32 count;
    u8 padC[0x10];
};
struct Gun {
    u8 pad[0xA0];
    Vec direction;
    u8 padB0[0x1C];
    s32 cooldown;
    u8 padD0[4];
    f32 height;
};
struct Player {
    void (**methods)(Player *, s32);
    u8 pad4[0x110 - 4];
    s128 position;
    bool active;
};
struct State {
    u8 pad[0x20];
    Body *body;
    u8 pad24[8];
    Gun *gun;
    s32 (State::*next)();
    Targets targets;
    u8 locked;
    u8 pad55[3];
    s32 delay;
    u8 pad5C[4];
    s32 interval;
    u8 pad64[4];
    f32 range;
    s32 sight;
    s128 from, to;
};

static inline Vec setY(Vec v, f32 y)
{
    u128 xy;
    /* matching device: insert Y without changing X or extending the scalar to 128 bits. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

}

extern "C" {
extern Player *D_0069712C;
extern f32 D_00635484;
extern const char D_0070A300[], D_0070A318[], D_0070A330[];
extern s32 (State::*const D_0070A2F8)();
s32 func_003439A0(Body *, s32);
/* matching device: the call passes the turn speed in f12. */
void func_00355A50(Vec *, Vec, f32);
void func_003451C0(Body *, f32);
s32 func_00343800(Body *);
void func_00345570(Body *, f32);
/* matching device: the handle is held as an integer. */
s32 func_002BFC60(s128, s128, s32, s32, s32, f32);
void func_00349BDC(s32, s32, s32);
void func_00326D70(Gun *, Targets *, s32, s32, u8, f32, f32);
void func_00326E50(Gun *, s32, u8);
void func_00357194(Targets *, Factory *);
void func_00349B50(Body **, const char *);
void func_003497A8(Body **, s32);
s32 func_00350970();
Name func_0035AB88(const char *);
void *func_00165494(Handle *, s128 *, s128, s128, s128);
void func_0020C0F8(f32, f32, f32, f32);
void func_00349EC8(Body **, s32, f32);
/* matching device: the call passes the sight handle. */
void func_002BFC74(s32);
void func_00349CB8(s32, s32);
s32 func_00351218(State *);
}

extern "C" s32 func_00583EC8(State *self, u8 fire, u8 aim, s32 kind, Factory *factory)
{
    Body *body = self->body;
    if (--self->delay == 0) {
        Player *player = D_0069712C;
        player->active = true;
        player->methods[12](player, 1);
    }
    if (!func_003439A0(body, 2)) {
        if (self->locked && self->targets.count > 0) {
            /* matching device: form the table address inside the branch, before the entry lookup. */
            register Targets *targets asm("t6") = &self->targets;
            __asm__ volatile("" : "+r"(targets));
            Body **items = targets->items;

            Vec target = items[0]->position;
            Vec origin = setY(body->position, body->height);
            Vec delta = __builtin_mips5900_vsub(15, target, origin, target);
            func_00355A50(&body->direction, delta, 10.471973f);
        } else {
            f32 angle = body->angle;
            body->start = body->end = angle;
            body->time = body->length = 0;
        }
    } else {
        func_003451C0(body, 3.490658f);
    }
    if (!func_00343800(body) && !body->moving())
        func_00345570(body, 0.0f);

    if (aim) {
        Gun *gun = self->gun;
        Vec dir = body->direction;
        gun->direction = dir;
        gun->height = 10.0f;
        f32 range = self->range;
        f32 margin = 15.0f;
        /* matching device: finish the reach operands before reading the player. */
        __asm__ volatile("" : "+f"(margin));
        s128 from = D_0069712C->position;
        Vec offset = __builtin_mips5900_vmulf(15, dir, range - margin, dir);
        Vec to = __builtin_mips5900_vadd(15, (Vec)from, offset, offset);
        if (!self->sight) {
            self->sight = func_002BFC60(from, (s128)to, 0, 0, 4, 0.3f);
            func_00349BDC((s32)&self->body->sound, (s32)D_0070A300, 0);
        }
        self->from = from;
        self->to = (s128)to;
        if (--self->interval == 0) {
            self->interval = (s32)(D_00635484 * 8.499998f * 0.016666666f);
            func_00326D70(self->gun, &self->targets, kind, 1, 0, 0.0f, self->range);
        }
        func_00326E50(self->gun, (s32)&self->targets, self->locked);
    }
    if (!fire)
        return 0;

    if (self->targets.count > 0)
        func_00357194(&self->targets, factory);
    else
        factory->methods[0](factory, NULL);

    self->interval = (s32)(D_00635484 * 0.499999f * 0.016666666f);
    /* matching device: keep a common zero for the two vector packs across the sound calls. */
    register f32 zero asm("s4") = 0.0f;
    Body **sound = &body->sound;
    func_00349B50(sound, D_0070A318);
#ifdef VERSION_SCPS_15096
    func_003497A8(sound, self->locked ? 43 : 44);
#else
    func_003497A8(sound, self->locked ? 44 : 45);
#endif
    f32 strength = 0.17f;
    if (!self->locked) {
        s128 position = D_0069712C->position;
        if (func_00350970() == 1) {
            /* matching device: pack the downward displacement in the second lane. */
            /* matching device: load the -3.0f bits before the zero pair is packed. */
            register s32 fall asm("t7") = 0xC0400000;
            Vec drop = (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, zero), m2c_ee_ppacw_bits(fall, zero));
            position = (s128)__builtin_mips5900_vadd(15, (Vec)position, drop, drop);
        }
        Handle handle;
        Name effect = func_0035AB88(D_0070A330);
        /* matching device: build the uniform effect scale with a zero W lane. */
        s128 size = m2c_ee_vec4_bits(1.5f, 1.5f, 1.5f, zero);
        func_00165494(&handle, &effect.lo, position, size, (s128)body->direction);
        strength = 0.3f;
    }
    func_0020C0F8(strength, 3.0f, 0.5f, 0.0f);
    /* matching device: form the cue number after the pitch address. */
    s32 cue = 11;
    __asm__("" : "+r"(cue));
    func_00349EC8(sound, cue, 0.6f);
    self->gun->cooldown = (s32)(D_00635484 * 60.499996f * 0.016666666f);
    func_002BFC74(self->sight);
    self->sight = NULL;
    func_00349CB8((s32)&self->body->sound, 0);
    self->next = D_0070A2F8;
    return func_00351218(self);
}
