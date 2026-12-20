#include "common.h"
#include "m2c_ee_packed.h"

namespace {

/* Inferred from the action transitions, interpolation timers and effect updates. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; s128 *position; };
struct Point { s128 position; f32 radius; };
struct State {
    u8 pad[0x84];
    Point *start, *end;
    u8 pad8C[0x14];
    s128 first, second;
    f32 distance, weight;
    Handle handle;
    bool active;
    s128 position;
    u8 padE0[0x20];
    bool enabled;
};
struct Actor {
    u8 pad[0x580];
    s128 source;
    u8 pad590[0x2BC];
    s32 active;
};
struct Owner {
    u8 pad[4];
    Actor *actor;
    u8 pad8[0x4C];
    s32 count;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x144];
    Owner *owner;
    u8 ready, hit;
    u8 pad16E[10];
    s32 timer;
    f32 angle[6], scale[6];
    s128 point;
};

struct Matrix { s128 row[4]; };

}

extern "C" {
void func_00441F40(void *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
}

/* matching device: retain both the local and returned rotation in the caller. */
static inline __attribute__((always_inline)) Matrix rotateY(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 xy = m2c_ee_ppacw_bits(0.0f, c);
    s128 zw = m2c_ee_ppacw_bits(0.0f, -s);
    s128 x = m2c_ee_ppacw(zw, xy);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

extern "C" {
extern State *D_00697154;
extern const char D_0070B6C0[];
f32 func_00344DC4(void *);
s32 func_003439A0(Actor *, s32);
s32 func_00344E14(Actor *);
f32 func_003318A0(void *, f32);
void *func_003287B4(Owner *);
void *func_00328A90(s32);
void *func_0033CD88(Actor *, s32);
Name func_0035AB88(const char *);
void *func_00165518(void *, s128 *, s128, s128);
Effect *func_0016533C(Handle *);
void func_00168838(f32, f32);
void func_00168AD8(f32, f32);
void func_0020C0F8(f32, f32, f32, f32);
void *func_00344E88(void *);
Matrix *func_00441F70(Matrix *, Matrix *, Matrix *);
u128 func_00468E24(Matrix *, u128);
f32 func_00331948(f32 *);

void *func_0058E268(Action *self)
{
    Actor *actor = self->actor;
    if (func_00344DC4(actor) > 32.0f && func_003439A0(actor, 5))
        self->hit = 1;

    s32 advance = 0;
    if (func_00344E14(actor) && func_003318A0(self->angle, self->angle[0]) >= 1.0f)
        advance = 1;
    if (advance) {
        Owner *owner = self->owner;
        s32 canUpdate = 0;
        if (owner->count >= 4)
            canUpdate = owner->actor->active == 0;
        /* matching device: test just the low byte of the combined condition. */
        if (canUpdate & 0xFF)
            return func_003287B4(owner);
        if (self->hit)
            return func_00328A90((s32)owner);
        if (func_003439A0(actor, 4))
            return func_00328A90((s32)self->owner);
        return func_0033CD88(actor, 12);
    }

    if (--self->timer == 0) {
        State *state = D_00697154;
        s128 *position = &state->position;
        state->active = false;
        *position = state->end->position;
        Handle handle;
        Name name = func_0035AB88(D_0070B6C0);
        /* matching device: keep both addresses and zero live while delaying the 0.2f load into f20. */
        asm("" : : "r"(&name.lo), "r"(&state->handle), "f"(0.0f) : "$f20");
        func_00165518(&handle, &name.lo, state->position, func_0044BD3C(1.25f, 1.25f, 1.25f, 0.0f));
        state->handle = handle;
        func_0016533C(&state->handle)->position = position;
        Effect *effect = func_0016533C(&state->handle);
        effect->duration = 30;
        effect->frame = 0;
        func_00168838(0.2f, 0.4f);
        func_00168AD8(0.3f, 0.2f);
        func_0020C0F8(0.2f, 3.0f, 0.8f, 0.0f);
    }

    f32 *scaleTimer = self->scale;
    f32 *angleTimer = self->angle;
    f32 scale = self->scale[3];
    f32 height = scale * 13.0f + 3.0f;
    f32 depth = scale * -8.0f + 25.0f;
    Matrix world;
    Matrix *base = (Matrix *)func_00344E88(actor);
    Matrix rotation = rotateY(self->angle[3]);
    func_00441F40(&world);
    /* matching device: set the destination before loading the second source argument. */
    register Matrix *dest asm("a0") = &world;
    func_00441F70(dest, base, &rotation);
    s128 xy = m2c_ee_ppacw_bits(height, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(1.0f, depth);
    self->point = func_00468E24(&world, m2c_ee_ppacw(zw, xy));
    if (self->timer <= 0) {
        func_00331948(angleTimer);
        func_00331948(scaleTimer);
        State *state = D_00697154;
        state->distance = 6.0f;
        state->second = state->first = 0;
        state->start->position = actor->source;
        state->start->radius = 10.0f;
        state->end->position = self->point;
        state->end->radius = 10.0f;
        state->enabled = true;
    }
    return 0;
}
}
