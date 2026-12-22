// func_00336ECC: updates the radar light: picks the best target in range, selects the name and state to show, and
// turns the light towards it.
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes for unit vectors. */
register Vec unit asm("vf0");

static inline bool same(s128 a, s128 b)
{
    s128 full = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 low = ~(u64)full;
    s32 result;
    /* matching device: 64-bit test for zero without the truncation the compiler adds. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(low));
    return result;
}

/* matching device: the same test in plain C, with the result bound to $15 so that its low word is read directly
 * and the branch delay slot stays open for the store before it. Used once, for the final name check. */
static inline bool sameLast(s128 a, s128 b)
{
    s128 full = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 low = ~(u64)full;
    register s64 wide asm("$15");
    wide = low == 0;
    register s32 result asm("$15");
    return result;
}

struct Name {
    union { s128 q[2]; s64 d[4]; };
    bool operator==(const Name &rhs) const { return same(q[0], rhs.q[0]) && same(q[1], rhs.q[1]); }
    bool empty() const { return same(q[0], 0) && same(q[1], 0); }
    bool operator!=(const Name &rhs) const { bool equal = *this == rhs; return !equal; }
};

struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x80];
    s128 facing;
    u8 padF0[0x39C];
    s32 flags;
    u8 pad490[0x3B0];
    s32 mode;
    u8 pad844[0xD];
    u8 blocked;
    u8 pad852[0xC2];
    f32 delay;
};

struct Candidate {
    Name name;
    u8 pad20[0x30];
    s128 position;
    s32 type;
};

struct Track {
    f32 time, limit;
    f32 (*curve)(f32);
    f32 pad, value, start, end;
};
struct Motion {
    f32 elapsed, duration;
    u8 pad08[8];
    s128 position, current, target;
    f32 time, limit;
    f32 (*curve)(f32);
    f32 value, start, end;
};
struct Params {
    f32 x, y, z, depth, pitch, roll;
    s32 flags;
    f32 height, yaw, pad24[2], speed;
    u8 pad30[0x38];
};
struct Context {
    u8 pad[0x60];
    Motion first;
    u8 padC0[0x60];
    Motion second;
    u8 pad180[0x84];
    Params current, saved;
};

struct Channel;
struct ChannelVtable {
    Context *(*get)(Channel *);
    void (*start)(Channel *, f32);
    void (*stop)(Channel *, f32);
    u8 pad0C[8];
    void (*select)(Channel *, s32);
};
struct Channel { ChannelVtable *vt; s32 state; };
struct Object;
struct ObjectVtable { u8 pad[8]; s128 (*point)(Object *); };
struct Object { ObjectVtable *vt; };
struct Owner;
struct OwnerVtable { u8 pad[0x18]; Channel *(*find)(Owner *, s128); };
struct Owner { OwnerVtable *vt; u8 pad04[0x88]; Object *object; };

/* The target name, heading and six scalar tracks are adjacent in the action. */
struct Action {
    u8 pad[0x6C];
    Body *body;
    u8 pad70[0x18];
    f32 strength, pad8C, distance;
    u8 pad94[0xC];
    s128 target;
    Name name;
    s128 direction;
    Vec origin;
    u8 padF0[0x20];
    s128 heading;
    Track tracks[6];
    u8 pad1C8[8];
    Owner *owner;
    bool latch; u8 pad1D5[3];
    s32 count;
};

static inline f32 magnitude(f32 a)
{
    f32 r;
    /* matching device: take the absolute value as one FPU instruction. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(a));
    return r;
}

static inline s128 setY(s128 position, f32 y)
{
    s128 lo;
    /* matching device: preserve Z and W while replacing the second word. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(position));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(position, position), lo);
}

static inline f32 x(Vec v)
{
    f32 result;
    /* matching device: transfer the low word to the FPU without conversion. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline Vec dotVector(Vec a, Vec b)
{
    Vec p = __builtin_mips5900_vmul(15, a, b, a);
    p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
    return __builtin_mips5900_vaddbc(15, p, p, 4, p);
}

static inline Vec normalize(Vec v)
{
    Vec square = dotVector(v, v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, square, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

static inline Vec forward()
{
    Vec v;
    /* matching device: clear X, Y and W before setting the forward Z lane. */
    asm("vsub.xyw %0,%1,%1" : "=j"(v) : "j"(unit));
    v = __builtin_mips5900_vmove(15, v, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

}

extern "C" {
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
f32 func_0044C3A8(s128);
extern s32 D_00649098;
extern const s128 D_0070F0F0;
extern const Name D_0070F100, D_0070F120;
extern const char D_0070F140[];
void *func_0029157C();
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
s32 func_003439A0(Body *, s32);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
f32 func_0034522C(Body *);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_00336C38(Action *, s32, s32);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_00344798(Body *);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
s128 func_0034526C(Body *);
const Name *func_00207F78();
void func_0035AB88(Name *, const char *);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
Candidate *func_00235278(s32);
f32 func_0036DBF4(f32);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_00333760(Name *, s32);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_002350EC(Name *);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
Object *func_00235158();
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
f32 func_00336508(Object *);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_0029188C(void *, s32, f32, f32);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_00355A50(s128 *, s128, f32);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_00355B5C(s128 *, s128, f32);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_00332060(Track *);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_00355794(s128 *);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
s32 func_0033C3B4(Action *);
/* matching device: caller-side types; the definition uses its own names or result type for the same registers. */
void func_002918DC(void *, s32);

void func_00336ECC(Action *self)
{
    Name chosen;
    chosen.q[1] = chosen.q[0] = 0;
    s32 named = 0;
    Body *body = self->body;
    s128 target = self->target;
    s32 follow = 0;
    s32 mode = 4;
    void *camera = func_0029157C();
    s32 ready = 0;
    if (func_003439A0(body, 4) && func_0034522C(body) >= 0.5f)
        ready = 1;
#ifdef VERSION_SCPS_15096
    if (!ready || (body->flags & 0x1000) || body->blocked) {
#else
    if (!ready || (body->flags & 0x1000) || body->mode == 1 || body->blocked) {
#endif
        self->direction = body->facing;
        func_00336C38(self, 0, 0);
    } else {
        func_00344798(self->body);
        self->direction = func_0034526C(body);
        if (!func_003439A0(body, 2))
            body->delay = 0.3f;

        Candidate *best = 0;
        s32 variant = -1;
        const Name *active = func_00207F78();
        bool radar;
        {
            Name tag;
            func_0035AB88(&tag, D_0070F140);
            radar = *active == tag;
        }
        f32 minimum = 99999.0f;
        for (s32 i = 0; i < D_00649098; ++i) {
            Candidate *c = func_00235278(i);
            s128 goal = c->position;
            Vec p = (Vec)setY(body->position, body->height);
            /* matching device: retain the full displacement in vf1 for the distance. */
            register Vec delta asm("vf1") = __builtin_mips5900_vsub(15, (Vec)goal, p, p);
            s128 raw = (s128)delta;
            /* matching device: keep a packed copy for the height and horizontal direction. */
            asm("" : "+j"(delta));
            Vec planar = normalize((Vec)setY(raw, 0.0f));
            f32 hi = 9999.0f, lo = -9999.0f;
            if (radar) {
                hi = 40.0f;
                lo = -40.0f;
            }
            /* matching device: spill the planar heading to the stack across the cosine call. */
            asm("" : "+j"(planar));
            f32 dy = x((Vec)__builtin_mips5900_prot3w((m2c_ee_v4si)raw));
            if (lo <= dy && dy <= hi) {
                Vec square = __builtin_mips5900_vmul(15, delta, delta, delta);
                f32 vertical = magnitude(dy) / magnitude(hi - lo);
                /* matching device: the clamp is issued straight after the division. */
                asm("min.s %0,%0,%1" : "+f"(vertical) : "f"(1.0f));
                square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
                square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
                f32 length = __builtin_sqrtf(x(square));
                if (radar && length > 500.0f)
                    continue;
                f32 distance = length * 0.00033333333f;
                f32 gate = func_0036DBF4(0.34906581f);
                f32 cosine = x((Vec)dotVector(planar, (Vec)self->direction));
                if (gate <= cosine) {
                    f32 angle = (1.0f - cosine) / (1.0f - gate);
                    f32 score = (vertical * 3.0f + distance) + angle * 0.25f;
                    f32 bias = 0.25f; if (c->type != 1) { f32 b = c->type == 2 ? 0.75f : 1.0f; bias = b; }
                    score *= bias;
                    if (score < minimum) {
                        minimum = score;
                        best = c;
                        target = goal;
                    }
                }
            }
        }
        if (best) {
            if (best->type == 1) {
                
#ifdef VERSION_SCPS_15096
                if (body->mode != 14) { follow = 1; named = 1; mode = 3; chosen = best->name; } else { follow = 1; named = 1; mode = 2; chosen = best->name; }
#else
                if (body->mode != 14 && body->mode != 7) { follow = 1; named = 1; mode = 3; chosen = best->name; } else { follow = 1; named = 1; mode = 2; chosen = best->name; }
#endif
            } else if (best->type == 2) {
                named = 0;
                follow = 1;
                mode = 0;
            } else if (best->type == 3 && !radar) {
                named = 0;
                follow = 1;
                mode = 1;
            } else if (best->type == 4) {
                Name temp;
                func_00333760(&temp, 0);
                follow = 1; named = 0; mode = 4; variant = best->name != temp;
            }
        }
        if (!chosen.empty()) {
            func_002350EC(&chosen);
            Object *obj = func_00235158();
            self->owner->object = obj;
            bool equal = same(self->name.q[0], chosen.q[0]) && same(self->name.q[1], chosen.q[1]);
            bool changed = !equal;
            if (changed) {
                target = self->target = obj->vt->point(obj);
                Channel *channel = self->owner->vt->find(self->owner, D_0070F0F0);
                if (channel) {
                    Params p = channel->vt->get(channel)->current;
#ifdef VERSION_SCPS_15096
                    p.speed = func_00336508(obj);
                    p.height = 30.0f;
                    p.yaw = p.roll = p.pitch = p.depth = p.z = p.y = p.x = 0.0f;
#else
                    f32 speed = func_00336508(obj);
                    f32 height = 30.0f, xOffset = 0.0f, depth = 0.0f;
                    if (best && (best->name == Name(D_0070F100) || best->name == Name(D_0070F120))) {
                        height = 300.0f;
                        xOffset = 150.0f;
                        depth = -300.0f;
                    }
                    p.x = xOffset;
                    p.depth = depth;
                    p.height = height;
                    p.speed = speed;
                    p.yaw = p.roll = p.pitch = p.z = p.y = 0.0f;
#endif
                    Context *ctx = channel->vt->get(channel);
                    ctx->second.elapsed = ctx->second.duration = 0.0f;
                    ctx->second.current = ctx->second.target = ctx->second.position = setY(0, 0.0f);
                    ctx->second.start = ctx->second.end = ctx->second.value = func_0044C3A8(0);
                    ctx->second.time = ctx->second.limit = 0.0f;
                    ctx->first.current = ctx->first.target = ctx->first.position = setY(0, 0.0f);
                    ctx->first.elapsed = ctx->first.duration = 0.0f;
                    ctx->first.start = ctx->first.end = ctx->first.value = func_0044C3A8(0);
                    ctx->first.time = ctx->first.limit = 0.0f;
                    ctx->saved = p;
                    ctx->current = ctx->saved;
                    p.flags &= ~0x40;
                    channel->vt->select(channel, 0);
                    channel->vt->start(channel, 0.0f);
                    channel->vt->stop(channel, 0.0f);
                }
            }
        }
        if (self->strength > 0.0f) {
            f32 amount = self->strength * 0.7f + 0.3f;
            void *control = func_0029157C();
            s32 id = variant == 0 ? 3 : variant == 1 ? 4 : named ? 1 : 2;
            func_0029188C(control, id, amount, amount);
        }
        func_00336C38(self, 1, follow);
    }

    /* The comparison follows the copy, even when both halves already agree. */
    self->name.q[0] = chosen.q[0];
    self->name.q[1] = chosen.q[1];
    bool equal = sameLast(self->name.q[0], chosen.q[0]) && sameLast(self->name.q[1], chosen.q[1]);
    bool changed = !equal;
    if (changed)
        self->count = 0;
    func_00355A50(&self->heading, self->direction, 26.1799355f);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, self->origin, self->origin);
    Vec copy = __builtin_mips5900_vmove(15, delta, delta);
    Vec direction = follow ? normalize(delta) : forward();
    self->distance = __builtin_sqrtf(x((Vec)dotVector(copy, copy)));
    func_00355B5C(&self->heading, (s128)direction, 3.49065804f);
    func_00332060(&self->tracks[0]);
    func_00332060(&self->tracks[1]);
    func_00332060(&self->tracks[2]);
    func_00332060(&self->tracks[3]);
    func_00332060(&self->tracks[4]);
    func_00332060(&self->tracks[5]);
    func_00355794(&self->heading);
    s32 handled = 0;
    if (func_0033C3B4(self)) {
        if (mode == 2) {
            if (!self->latch || self->count < 2) {
                self->latch = 1;
                ++self->count;
                func_002918DC(camera, 4);
            } else {
                func_002918DC(camera, 2);
            }
            handled = 1;
        } else if (mode == 3) {
            s32 n = self->count;
            if (n < 2) {
                self->count = ++n;
                self->latch = 1;
                func_002918DC(camera, 4);
            } else {
                self->latch = 0;
                func_002918DC(camera, 3);
            }
            handled = 1;
        }
    }
    if (!handled) {
        func_002918DC(camera, mode);
        self->latch = 0;
        self->count = 0;
    }
    Channel *channel = self->owner->vt->find(self->owner, D_0070F0F0);
    channel->state = chosen.empty() << 1;
}
}
