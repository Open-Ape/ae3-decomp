/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

namespace {

/* Layouts are inferred from the clip names, the aim tests and the motion calls. */
struct Run {
    const char *name;
    f32 angle;
    Run(const char *n, f32 a) : name(n), angle(a) {}
};
struct Runs { Run item[4]; };
struct Shoot {
    const char *name[3];
    f32 rate;
    Shoot(const char *a, const char *b, const char *c, f32 r)
    {
        name[0] = a;
        name[1] = b;
        name[2] = c;
        rate = r;
    }
};
struct Shoots { Shoot item[3]; };
struct Name { char text[32]; };
struct Clip { s128 data[3]; };
/* The same record as Clip. Its own type keeps the two clips in separate stack slots. */
struct BodyClip { f32 data[12]; } __attribute__((aligned(16)));
struct Matrix {
    s128 row[4];
    Matrix() {}
    Matrix &operator=(const Matrix &o)
    {
        row[0] = o.row[0];
        row[1] = o.row[1];
        row[2] = o.row[2];
        row[3] = o.row[3];
        return *this;
    }
};
struct Actor {
    u8 pad[0xE0];
    s128 facing;
    u8 padF0[0x840 - 0xF0];
    s32 motion;
    u8 pad844[8];
    s32 active;
};
struct Layer { u8 pad[0x30]; f32 speed; };
struct Node { u8 pad[0x160]; u8 upper[0x148]; Layer *layer; };
struct Handle { u8 pad[8]; Node *node; };
struct Key { u8 pad[0x10]; s128 name; };
struct Info {
    u8 pad[0xA0];
    s128 direction;
    s32 side, stance, nextStance;
    f32 angle;
    s32 run;
    u8 padC4[0x10];
    f32 turn, rate;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    Key *key;
    u8 pad28[0x10];
    Info *info;
};

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v) { return getX((Vec)__builtin_mips5900_prot3w((Words)v)); }

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return getX(__builtin_mips5900_vaddbc(15, d, d, 4, d));
}

static inline Vec cross(Vec a, Vec b)
{
    Vec t = __builtin_mips5900_vopmula(a, b);
    return __builtin_mips5900_vopmsub(t, b, a);
}

/* matching device: reduce the lane mask of the 128-bit comparison to a flag. */
static inline s32 same(s128 a, s128 b)
{
    s128 t = m2c_ee_pceqw(a, b);
    s32 r;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

static inline f32 absolute(f32 v) { return __builtin_fabsf(v); }

static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    /* matching device: the EE maximum in this form keeps its register order. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

}

extern "C" {
extern f32 D_00697004, D_00697008;
#ifdef VERSION_SCPS_15096
extern f32 D_0069700C;
#endif
extern const s128 D_0070A3D0;
Handle *func_00344D90(Actor *);
s32 func_003439A0(Actor *, s32);
s32 func_00343850(Actor *, const char *, s32);
s32 func_00343800(Actor *);
void func_00350FA8(void *, const char *);
Name func_0035AB88(const char *) throw();
void *func_0031B15C(void *);
void *func_0031AF8C(void *, void *, s32, f32);
s128 func_0034526C(Actor *);
s128 func_003451A0(Actor *);
void func_0034528C(Actor *, f32);
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
}

static inline const char *startClip(s32 motion)
{
    return motion == 0x15 ? "run_w_start" : 0;
}

static inline const char *walkClip(s32 motion)
{
    return motion == 0x16 ? "run_w" : startClip(motion);
}

static inline Vec F(s128 v) { return (Vec)v; }

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, F(m.row[0]), p, 1, p);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[1]), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[2]), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.row[3]), p, 8, p);
}

/* matching device: inline the rotation so its local and its result keep separate stack slots. */
static inline __attribute__((always_inline)) void rotateY(Matrix &out, f32 angle)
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
    out = m;
}

/* Selects the walking and shooting clips from the angle between the aim and the body. */
extern "C" void func_005845F4(Action *self)
{
    Actor *actor = self->actor;
    Actor *owner;
    /* matching device: empty; naming three fields puts the scheduler's memory-list flush where retail has it. */
    asm("" : "=r"(owner) : "0"(actor), "m"(actor->motion), "m"(actor->active), "m"(actor->facing));
    Runs runs = {{
        Run("run_w_f", 0.0f),
        Run("run_w_b", 3.1415923f),
        Run("run_w_l", -1.5707961f),
        Run("run_w_r", 1.5707961f),
    }};
    Shoots shoots = {{
        Shoot("sht_w_fm", "sht_w_ft", "sht_w_fb", 0.0f),
        Shoot("sht_w_lm", "sht_w_lt", "sht_w_lb", 0.0f),
        Shoot("sht_w_rm", "sht_w_rt", "sht_w_rb", 0.0f),
    }};
    Matrix m;
    Handle *handle = func_00344D90(owner);
    if (!func_003439A0(actor, 2))
        self->info->run = -1;
    if (same(self->key->name, D_0070A3D0))
        return;
    const char *name = 0;
    if (!func_003439A0(actor, 4)) {
        s32 motion = actor->motion;
        self->info->nextStance = 0;
        self->info->rate = 0.0f;
        name = walkClip(motion);
    } else {
        Info *aimInfo = self->info;
        aimInfo->direction = func_0034526C(actor);
        aimInfo->turn = 12.0f;
#ifndef VERSION_SCPS_15096
        if (actor->motion == 0x15)
            actor->motion = 0x16;
#endif
        s32 run = 0;
        if (!actor->active && func_003439A0(actor, 2)) {
            Vec aim = (Vec)func_003451A0(actor);
            Vec dir = (Vec)self->info->direction;
            f32 d = dot(aim, dir);
            if (absolute(d) < 0.5f) {
                run = 2;
                if (!(0.0f < getY(cross(aim, dir))))
                    run = 3;
            } else if (d < 0.0f) {
                run = 1;
            }
            self->info->run = run;
            name = runs.item[run].name;
        }
        f32 angle = runs.item[run].angle;
        self->info->angle = angle;
        rotateY(m, angle);
        Info *info = self->info;
        Vec dir = transform(m, (Vec)info->direction);
        Vec facing = (Vec)actor->facing;
        f32 d = dot(dir, facing);
        s32 side = 0;
        if (!(0.93969297f < d))
            side = getY(cross(dir, facing)) < 0.0f ? 1 : 2;
        bool changed = false;
        s32 blend = 2;
        if (info->side != side) {
            info->side = side;
            changed = true;
        }
        if (info->stance != info->nextStance) {
            info->stance = info->nextStance;
            blend = 20;
            changed = true;
        }
        if (changed) {
            Name text = func_0035AB88(shoots.item[info->side].name[info->stance]);
            Clip clip;
            func_00350FA8(&clip, text.text);
            func_0031AF8C(func_0031B15C(handle->node->upper), &clip, blend, 1.5f);
            Layer *layer = handle->node->layer;
#ifdef VERSION_SCPS_15096
            layer->speed = (layer->speed * D_00697008 * D_0069700C + 4.0f) * D_00697004 / D_0069700C;
#else
            layer->speed = (layer->speed * D_00697008 + 4.0f) * D_00697004;
#endif
            self->info->rate = shoots.item[self->info->side].rate;
        }
        if (d < 0.93969297f && (func_00343800(actor) || !func_003439A0(actor, 2)))
            func_0034528C(actor, maximum(0.93969297f - d, -1.0f) * 15.707961f);
    }
    if (name && !func_00343850(actor, name, 0)) {
        BodyClip clip;
        func_00350FA8(&clip, name);
        func_0031AF8C(func_0031B15C(handle->node), &clip, 8, 1.0f);
    }
}
