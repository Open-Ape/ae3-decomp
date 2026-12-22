#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -fforce-addr to retain effect and member addresses across calls. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Attachment {
    s32 duration, frame;
    s128 *position;
};
struct Motion {
    f32 x, y;
    u8 pad[8];
    s128 position, previous, next;
    f32 velocity, acceleration;
    u8 pad48[4];
    f32 height, oldHeight, nextHeight;
};
struct Body {
    u8 pad[0x10];
    Motion main;
    u8 pad70[0x70];
    Vec forward;
    u8 padF0[0x110];
    Motion offset;
    u8 pad260[0x170];
    u8 sound[0x94];
    f32 factor;
    u8 pad468[0x118];
    s128 anchor;
    u8 pad590[0x25C];
    f32 progress, goal;
};
struct Source {
    u8 pad[4];
    void *owner;
    u8 pad8[0x88];
    Vec position;
    f32 scale;
    u8 padA4[12];
    Vec origin;
    u8 padC0[0x10];
    f32 range;
};
struct Curve { f32 time, duration, value, distance; };
struct Action {
    u8 pad[0x20];
    Body *body;
    u8 pad24[8];
    Source *source;
    u8 pad30[8];
    f32 length;
    u8 pad3C[8];
    u8 check, pad45, update;
    bool type;
    const char *effect;
    u8 pad4C[4];
    s64 id;
    Curve curve;
    u8 pad68[8];
    Vec direction;
    s32 timer;
    Handle *handle;
    u8 pad88[4];
    f32 elapsed;
};
struct Hit { s128 point, normal; u8 pad[12]; u8 valid; };
struct Particle { u8 pad[0x40]; s128 size; };
struct Object { void *vtable; u8 pad4[0x18]; s32 flags; u8 pad20[0x40]; bool type; u8 pad61[15]; };
struct Time { u8 pad[0x34]; f32 rate; };
struct Game { u8 pad[0xF0]; Time *time; };

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 reverse(Vec dir)
{
    /* matching device: use vf0 for a zero vector in all four lanes. */
    register Vec unit asm("vf0");
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return (s128)__builtin_mips5900_vsub(15, zero, dir, zero);
}

}

extern "C" {
extern f32 D_00635488;
extern Game *D_00697CF4;
extern void *D_00697CF8;
extern u8 D_006B1FF0[];
extern const char D_0070AA10[], D_0070AA28[], D_0070AA40[];
void *func_00165494(void *, s128 *, s128, s128, s128);
void *func_001652F0(u16 *);
void *func_0016533C(u16 *);
Particle *func_001652A8(u16 *);
void func_0020C0F8(f32, f32, f32, f32);
void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);
void func_0031C314(void *, Object *);
f32 func_003318A0(Curve *, f32);
f32 func_00331948(Curve *);
s32 func_003439A0(Body *, s32);
void func_003497A8(void *, s32);
void func_00349B50(void *, const char *);
/* matching device: the caller returns the value this function leaves in v0. */
void *func_003513D0();
void func_0035179C(Object *, void *, s64, s32, Vec *, Vec *, f32);
void func_003555C4(Motion *);
void func_0035AB88(Name *, const char *);
f32 func_0044C3A8(Vec);
s128 func_0047DACC(s128, f32);
s32 func_00588C9C(Source *);
void func_00588DB0(Source *);
void *_Znwj(u32);

static inline bool reached(f32 end, f32 v)
{
    return end <= v;
}

/* Places the source below the anchor, scales it with the curve and starts one effect object. */
static inline void emit(Action *self, Body *body)
{
    f32 t = self->curve.distance / self->length;
    Vec base = (Vec)body->anchor;
    Vec down = (Vec)m2c_ee_vec4_bits(0, -5.0f, 0, 0);
    Source *source = self->source;
    Vec *position = &source->position;
    *position = __builtin_mips5900_vadd(15, base, down, base);
    source->scale = (1.0f - t * 0.5f) * 10.0f;
    Object *obj = (Object *)_Znwj(sizeof(Object));
    bool type = self->type;
    /* matching device: keep the two equal pointer arguments as separate copies. */
    Vec *start = position;
    asm("" : "+r"(start));
    func_0035179C(obj, self->source->owner, self->id, 0, start, position,
                  D_00697CF4->time->rate);
    obj->vtable = D_006B1FF0;
    obj->type = type;
    obj->flags |= 2;
    void *manager = D_00697CF8;
    func_0031C314(manager, obj);
}

/* Runs one step of the effect: counts down, starts the effect when the timer reaches zero, then
   moves the body and keeps emitting. A ray ahead of the body ends it with a hit effect. */
s32 func_00585E20(Action *self)
{
    Handle handle;
    Name name;
    Hit hit;
    s32 done = 0;
    Body *body = self->body;
    if (--self->timer <= 0) {
        if (self->timer == 0) {
            func_0020C0F8(0.4f, 3.0f, D_00635488 * 40.0f, 0.0f);
            Handle *out = self->handle;
            func_0035AB88(&name, self->effect);
            Vec origin = self->source->origin;
            Vec up = (Vec)m2c_ee_vec4_bits(0, 13.0f, 0, 0);
            Vec point = __builtin_mips5900_vadd(15, origin, up, origin);
            s128 size = m2c_ee_vec4_bits(1, 1, 1, 0);
            func_00165494(&handle, &name.lo, (s128)point, size, reverse(self->direction));
            __builtin_memcpy(out, &handle, sizeof(Handle));
            ((Attachment *)func_0016533C(&self->handle->id))->position = &body->anchor;
            Attachment *a = (Attachment *)func_0016533C(&self->handle->id);
            a->duration = -1;
            a->frame = 0;
            ((u8 *)func_001652F0(&self->handle->id))[1] = 1;
            func_00349B50(body->sound, D_0070AA10);
        } else {
            if (self->update)
                func_00588C9C(self->source);
            if (reached(body->goal, body->progress)) {
                f32 rate = func_00331948(&self->curve);
                Vec delta = __builtin_mips5900_vmulf(15, self->direction, rate, self->direction);
                delta = __builtin_mips5900_vmulf(15, delta, body->factor, delta);
                s128 flat = func_0047DACC((s128)delta, 0);
                body->offset.position = flat;
                body->offset.next = flat;
                body->offset.previous = flat;
                body->offset.x = body->offset.y = 0;
                f32 h = func_0044C3A8(delta);
                body->offset.height = h;
                body->offset.nextHeight = h;
                body->offset.acceleration = 0;
                body->offset.oldHeight = h;
                body->offset.velocity = 0;
            }
            if (reached(self->curve.duration, self->curve.time)) {
                if (reached(body->goal, body->progress))
                    done = 1;
            } else if (self->check && reached(0.3f, func_003318A0(&self->curve, self->curve.time)) &&
                       (!func_003439A0(body, 2) || func_003439A0(body, 4))) {
                ((Attachment *)func_0016533C(&self->handle->id))->duration = 0;
                done = 1;
            } else {
                emit(self, body);
            }
        }
    }

    if (self->elapsed >= 0.2f) {
        Motion *main = &body->main;
        Vec pos = (Vec)setY(body->main.position, body->main.height);
        Vec up = (Vec)m2c_ee_vec4_bits(0, 8.0f, 0, 0);
        Vec start = __builtin_mips5900_vadd(15, pos, up, start);
        Vec step = __builtin_mips5900_vmulf(15, body->forward, 8.0f, body->forward);
        Vec end = __builtin_mips5900_vadd(15, start, step, start);
        func_0029023C(&hit, start, end, 0, 0, 0);
        if (hit.valid) {
            func_0035AB88(&name, D_0070AA28);
            done = 1;
            s128 size = pack(1, 1, 1, 0);
            func_00165494(&handle, &name.lo, hit.point, size, hit.normal);
            func_0020C0F8(0.4f, 3.0f, 0.3f, 0.0f);
            Particle *p = func_001652A8(&self->handle->id);
            p->size = pack(0.05f, 0.4f, 0.05f, 0);
            ((Attachment *)func_0016533C(&self->handle->id))->duration = 0;
            func_00349B50(body->sound, D_0070AA40);
            func_003497A8(body->sound, 23);
            body->offset.position = 0;
            body->offset.y = 0;
            body->offset.next = 0;
            body->offset.x = 0;
            body->offset.previous = 0;
            body->offset.height = 0;
            body->offset.nextHeight = 0;
            body->offset.oldHeight = 0;
            body->offset.acceleration = 0;
            body->offset.velocity = 0;
            func_003555C4(main);
            self->source->range = 999999.0f;
        }
    }
    func_00588DB0(self->source);
    self->elapsed += D_00635488;
    return done ? (s32)func_003513D0() : 0;
}
}
