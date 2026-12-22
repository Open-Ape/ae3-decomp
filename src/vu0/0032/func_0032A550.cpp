/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 holds (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline f32 least(f32 a, f32 b)
{
    f32 r;
    /* matching device: the compiler would fold the minimum of two constants. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new height before restoring the two high words. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline f32 GetY(s128 v)
{
    f32 y;
    /* matching device: take the low word of the rotated vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline s128 Point(s128 v)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

/* Layouts and names are inferred from the calls and the field accesses. */
typedef f32 (*Curve)(f32);

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

struct Params {
    f32 start, end, rate;
};

struct Name {
    s128 text[2];
    Params params;
};

struct Node {
    u8 pad0[0x40];
    s32 looped;
};

struct Clip {
    u8 pad0[0x140];
    Node *node;
};

struct Body {
    u8 pad0[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x80];
    s128 direction;
};

struct Owner {
    u8 pad0[4];
    Body *body;
};

struct Scene {
    u8 pad0[0x160];
    u8 clips[1];
};

struct Link {
    u8 pad0[8];
    Scene *scene;
};

struct Holder {
    u8 pad0[4];
    Link *link;
};

struct View {
    u8 pad0[4];
    Holder *holder;
};

struct Blend {
    f32 time, duration;
    Curve curve;
    s32 active;
    f32 value, start, end;
};

struct Fade {
    f32 time, duration;
    Curve curve;
    f32 value, start, end;
};

struct Size {
    u8 pad0[0x10];
    s128 value;
    u8 pad20[0x20];
};

extern "C" s128 func_0047DACC(s128, f32);

struct Path {
    f32 time, duration;
    u8 pad8[8];
    s128 value, start, end;
    f32 heightTime, heightDuration;
    u8 pad48[4];
    f32 height, heightStart, heightEnd;
};

struct Follower {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0x1C];
    f32 delay;
    u8 pad60[4];
    Owner *owner;
    View *view;
    u8 pad6C[4];
    Path path;
    u8 padD0[0x70];
    u8 facing[0x64];
    Blend turn;
    u8 pad1C0[0x40];
    Size size;
    Fade fade;
    u8 pad258[0x150];
    s32 frames;
    s32 state;
    u8 pad3B0[8];
    f32 f3B8;
    u8 pad3BC[0xC];
    bool visible;

    void place(s128 point)
    {
        path.start = path.end = path.value = point;
        path.time = path.duration = 0.0f;
    }

    void lift(f32 y)
    {
        path.heightStart = path.heightEnd = path.height = y;
        path.heightTime = path.heightDuration = 0.0f;
    }
};

extern "C" {
void func_0031ADC4(Params *, f32, f32);
Clip *func_0031AF8C(void *, const Name *, s32, f32);
f32 func_003317FC(f32);
Name *func_00350F54(Name *, const char *, const Params *);
Name *func_00350FA8(Name *, const char *);
f32 func_0044C3A8(s128);
extern f32 D_00635484;
/* matching device: the result is used here; the definition is typed as returning nothing. */
void *func_0032A434(Follower *);
void func_0032A928(Follower *);
void *func_0031B15C(void *);
void func_003319A4(Size *, s128, Curve, f32);
s128 func_003544E0();
void func_00355934(void *, s128);
void func_003562D0(Path *, s128, s128, f32, f32);
f32 func_0057F64C(f32);
}


/* Brings the follower in: either at rest beside its owner or along an arc between two points. */
extern "C" void func_0032A550(Follower *self, u8 mode, s128 from, s128 to, f32 height)
{
    Name start, first;
    Params params;
    Name second, end;
    from = Point(from);
    to = Point(to);
    Body *body = self->owner->body;
    s128 direction;
    self->delay = -1.0f;
    if (mode) {
        self->state = 1;
        func_00350FA8(&start, "pl_b_mgc_djinn_std");
        func_0031AF8C(func_0032A434(self), &start, 0, 1.0f);
        direction = body->direction;
        Vec pos = (Vec)SetY(body->position, body->height);
        s128 point = (s128)__builtin_mips5900_vadd(15, pos, __builtin_mips5900_vmulf(15, (Vec)direction, 25.0f, pos), pos);
        self->place(func_0047DACC(point, 0.0f));
        self->lift(GetY(point));
        self->position = point;
    } else {
        self->state = 0;
        Path *path = &self->path;
        Vec forward = (Vec)func_003544E0();
        Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
        direction = (s128)__builtin_mips5900_vsub(15, zero, forward, forward);
        func_0031ADC4(&params, -1.0f, 25.0f);
        func_00350F54(&first, "pl_b_mgc_djinn_app", &params);
        func_00350FA8(&second, "pl_b_mgc_djinn_app2");
        Clip *clip = func_0031AF8C(func_0032A434(self), &first, 0, 1.0f);
        clip->node->looped = 1;
        clip = func_0031AF8C(clip, &second, 3, 1.0f);
        clip->node->looped = 1;
        self->size.value = Pack(0.1f, 0.0f, 0.1f, 0.0f);
        func_003319A4(&self->size, Pack(1.0f, 1.0f, 1.0f, 0.0f), func_0057F64C, 0.5f);
        self->fade.start = self->fade.value = 0.2f;
        self->fade.time = 0.0f;
        self->fade.time = least(0.0f, 0.6f);
        self->fade.curve = func_003317FC;
        self->fade.end = 1.0f;
        self->fade.duration = 0.6f;
        self->turn.active = 1;
        self->turn.end = 0.0f;
        self->turn.start = self->turn.value = 6.2831845f;
        self->turn.time = 0.0f;
        self->turn.duration = 0.7f;
        self->turn.time = least(0.0f, 0.7f);
        self->turn.curve = func_003317FC;
        self->place(func_0047DACC(from, 0.0f));
        self->lift(func_0044C3A8(from));
        self->position = from;
        func_003562D0(path, func_0047DACC(self->path.value, self->path.height), to, 0.6f, height);
        func_0032A928(self);
    }
    func_00350FA8(&end, "pl_b_mgc_djinn_nyoro");
    func_0031AF8C(func_0031B15C(self->view->holder->link->scene->clips), &end, 0, 1.0f);
    func_00355934(self->facing, direction);
    self->f3B8 = 0.0f;
    self->visible = true;
    self->frames = (s32)(D_00635484 * 30.499998f * 0.016666666f);
}
