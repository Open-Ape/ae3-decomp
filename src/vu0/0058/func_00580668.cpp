#include "common.h"

namespace {
/* Layouts inferred from the vector copies, sound calls and effect calls in this function. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Word __attribute__((vector_size(16)));

struct Trace {
    u128 point;
    u8 pad10[0x18];
    s32 index;
    bool hit;
};
struct Name { s128 key[2]; };
struct Handle { u16 id, generation; };
struct Actor {
    u8 pad[0xE0];
    s128 direction;
    u8 padF0[0x2E0];
    u8 sound[0x2F0];
    s128 position;
    u8 pad6D0[0x170];
    s32 state;
};
struct Settings { u8 pad[0x4C]; f32 power; };
struct Owner { u8 pad[0xF0]; Settings *settings; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x1C];
    Vec point;
    f32 speed;
    u8 pad54[0xC];
    s32 count, delay;
};
struct Shot { void *vt; u8 pad[0x5C]; };
struct Request { s32 kind; f32 range; s32 mode; };

/* matching device: pack each pair of float words before combining the four lanes. */
static inline Vec vec(f32 x, f32 y, f32 z, f32 w)
{
    Word xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
}

extern "C" {
extern s64 D_006A2F28;
extern Owner *D_00697CF4;
extern void *D_00697CF8;
extern f32 D_00635484;
extern u8 D_006B1B70[];
extern const char D_007099F0[], D_00709A00[], D_00709A18[];
void func_0029023C(Trace *, Vec, Vec, s32, s32, s32);
void Octaword_fromText(Name *, const char *);
void *func_00165494(Handle *, Name *, Vec, Vec, s128);
void func_0020C0F8(f32, f32, f32, f32);
void func_00349B2C(void *, const char *);
void func_00349B70(void *, const char *, f32);
void *_Znwj(u32);
void func_0035179C(void *, Actor *, s64, f32, s32, Vec *, Vec *);
void func_0031C314(void *, void *);
s32 func_00343800(Actor *);
s32 func_0033F41C(Actor *, Request *);
}

namespace {
static inline s64 nextSerial() { return D_006A2F28++; }
}

/* Counts down to the next step: probes ahead of the actor, plays the hit effect and sounds, and
   starts a new shot from the probed point. Always sends the current motion request. */
extern "C" s32 func_00580668(Action *self)
{
    Actor *actor = self->actor;
    if (self->count > 0 && --self->delay == 0) {
        --self->count;
        f32 reach = 6.0f;
        self->speed = reach;
        s128 dir = actor->direction;
        f32 lead = 3.0f;
        Vec forward = (Vec)dir;
        /* matching device: load the lead distance with the position; the clobbers keep it in vf6. */
        register Vec pos asm("vf1");
        asm("" : "=j"(pos) : "0"((Vec)actor->position), "j"(lead) : "vf3", "vf4", "vf5");
        Vec lift = vec(0.0f, 2.0f, 0.0f, 0.0f);
        Vec step = scale(forward, lead);
        pos = add(pos, lift);
        pos = add(pos, step);
        /* matching device: keep vf3 free here, so the direction takes vf2 and the reach vf4. */
        asm("" : "=j"(pos), "=j"(forward) : "0"(pos), "1"(forward) : "vf3");
        Vec start = pos;
        Trace trace;
        /* matching device: fix both probe ends in vf3 and vf2. */
        register Vec end asm("vf3");
        asm("" : "=j"(end) : "0"(add(pos, scale(forward, reach))));
        /* matching device: keep the step out of vf2 and vf4 until the subtraction. */
        asm("" : "+j"(step) : "j"(end), "j"(forward) : "vf4");
        register Vec from asm("vf2");
        from = sub(pos, step);
        /* matching device: finish both probe ends before the point is stored. */
        asm("" : "+j"(from), "+j"(pos), "+j"(end) : "j"(step));
        asm("" : "+j"(from));
        self->point = pos;
        /* matching device: move the end point to its argument register before the start point. */
        asm("" : "+j"(from));
        func_0029023C(&trace, from, end, 0, 0, 0);
        if (trace.hit) {
            Handle handle;
            Name name;
            Octaword_fromText(&name, D_007099F0);
            func_00165494(&handle, &name, start, vec(0.75f, 0.75f, 0.75f, 0.0f), dir);
            func_0020C0F8(0.05f, 2.0f, 0.2f, 0.0f);
            func_00349B2C(actor->sound, D_00709A00);
            func_00349B70(actor->sound, D_00709A18, 0.7f);
            if (self->count == 0)
                actor->state = 5;
        }
        void *list = D_00697CF8;
        f32 power = D_00697CF4->settings->power;
        Shot *shot = (Shot *)_Znwj(sizeof(Shot));
        func_0035179C(shot, actor, nextSerial(), power, 0, &self->point, &self->point);
        shot->vt = D_006B1B70;
        func_0031C314(list, shot);
        self->delay = (s32)(D_00635484 * 8.49999809f * 0.0166666657f);
    }
    Request request;
#ifdef VERSION_SCPS_15096
    request.kind = 0x35;
#else
    s32 kind = 0x25;
    if (!func_00343800(actor))
        kind = 0x35;
    request.kind = kind;
#endif
    request.range = 40.0f;
    request.mode = 6;
    return func_0033F41C(actor, &request);
}

