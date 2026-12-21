#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the VU0 constant W lane as the numerator. */
register Vec unit asm("vf0");

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

struct Lane { Vec *v; s32 index; };
struct Part { u8 data[0xD0], handle[0x10]; };
struct Sound { u8 data[0x80]; };
/* Layout inferred from the state dispatch, the two steering values and repeated part calls. */
struct Actor {
    u8 pad[0x60];
    s32 state;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 limit, gap79[2], active;
    f32 delay;
    u8 gap80[0x60];
    void *model;
    u8 gapE4[12];
    Vec position;
    s128 direction;
    u8 gap110[16];
    f32 dt;
    u8 gap124[0x1C];
    f32 left;
    u8 gap144[0x1C];
    f32 right;
    u8 gap164[0x1C];
    Vec target;
    u8 gap190[0x58];
    u8 started, ready;
    u8 gap1EA[10];
    u8 pulse, flash;
    u8 gap1F6[6];
    f32 elapsed;
    u8 gap200[16];
    f32 speed, turnScale;
    u8 gap218[0x18];
    Part part[4];
    u8 gap5B0[0x590];
    Sound sound[31];
    u8 gap1AC0[4];
    f32 current;
    u8 gap1AC8[4];
    f32 maximum;
    u8 gap1AD0[0x2274-0x1AD0];
    s32 phase, ticks, frame, count;
};

extern "C" {
extern const char D_006C1240[], D_006C1270[];
extern s32 D_0072C760;
void func_0010EFE0(void *, const char *);
void func_0010F074(void *, const char *, const char *);
void func_00104470(Actor *, s32);
s32 func_001651E4(void *);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void *func_00107118(s32, void *, void *, void *, void *, s32);
f32 func_00106E84(s128, s128);
f32 func_004748AC(s128, s128);
s128 func_00359D08();
s128 func_0044BD80(s128, s32, f32);
void func_001043E8(Actor *, s32, u8);
}

static inline void startFirst(Actor *p, Part &part)
{
    if (!func_001651E4(part.handle)) {
        func_0010CD14(&part);
        func_0010CD14(&p->sound[21]);
        func_0010CD64(&p->sound[22], 0.5f);
    }
}

static inline void start(Part &part)
{
    if (!func_001651E4(part.handle))
        func_0010CD14(&part);
}

static inline u8 canMove(Actor *p, f32 threshold)
{
    u8 result = 0;
    if (p->active && p->delay <= threshold)
        result = 1;
    return result;
}

static inline void play(s32 id, Sound &s)
{
    func_0010CD14(func_00107118(id, &s, 0, 0, 0, 0));
}

/* matching device: inline steering into the state dispatch. */
static inline __attribute__((always_inline)) void steer(Actor *p)
{
    Lane lane;
    Vec point;
    /* matching device: keep the two steering references and the threshold over the angle call. */
    f32 *left = &p->left, *right = &p->right;
    f32 threshold = 0.0f;
    asm("" : "+r"(left), "+r"(right), "+f"(threshold));
    p->active = 1;
    Vec delta = __builtin_mips5900_vsub(15, p->target, p->position, p->target);
    Vec facing = normalize(delta);
    f32 turn = func_00106E84(p->direction, (s128)facing) * 0.318309873f;
    u8 moving = canMove(p, threshold);
    f32 speed;
    if (moving) {
        speed = p->speed;
        /* matching device: keep the alternate speed load on its own branch. */
        asm("" : "+f"(speed));
    } else {
        speed = 800.0f;
    }
    delta = __builtin_mips5900_vsub(15, p->target, p->position, p->target);
    /* matching device: keep the correction and steering targets separate until interpolation. */
    register f32 correction asm("$f0") = turn * p->turnScale;
    register f32 leftTarget asm("$f3") = speed + correction;
    register f32 rightTarget asm("$f20") = speed - correction;
    asm("" : "+f"(leftTarget));
    /* matching device: reuse f0 for the two interpolation differences. */
    register f32 leftGap asm("$f0") = leftTarget - *left;
    *left += leftGap * p->dt;
    register f32 rightGap asm("$f0") = rightTarget - *right;
    *right += rightGap * p->dt;
    if (__builtin_sqrtf(func_004748AC((s128)delta, (s128)delta)) < 300.0f) {
        point = (Vec)func_00359D08();
        lane.v = &point;
        lane.index = 1;
        /* matching device: retain the flat vector until normalization and reuse vf1 for both stores. */
        register Vec flat asm("vf1") = (Vec)func_0044BD80((s128)point, lane.index, 0.0f);
        point = flat;
        register Vec v asm("vf2") = normalize(flat);
        asm("" : "+j"(v) : "j"(flat));
        register Vec scaled asm("vf1") = __builtin_mips5900_vmulf(15, v, 500.0f, v);
        asm("" : : "j"(scaled));
        p->target = point = scaled;
    }
    if (p->elapsed >= 25.0f) {
        if (p->current / p->maximum > 0.5f)
            func_001043E8(p, 3, 1);
        else
            func_001043E8(p, 4, 1);
        p->elapsed = 0;
    }
}

extern "C" void func_00484438(Actor *p)
{
    s32 state = -1;
    if (!p->limit && !(p->timer > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        func_0010EFE0(p->model, D_006C1240);
        func_0010F074(p->model, D_006C1240, D_006C1270);
        func_00104470(p, 1);
        p->started = 1;
        startFirst(p, p->part[0]);
        start(p->part[1]);
        start(p->part[2]);
        start(p->part[3]);
        break;
    case 1:
        steer(p);
        break;
    case 2:
        break;
    }
    switch (p->phase) {
    case 0:
        if (!p->ready) {
            if (++p->ticks >= 30) {
                play(1, p->sound[0]);
                p->pulse = 1;
                p->ticks = 0;
            }
        } else if (++D_0072C760 == 120) {
            D_0072C760 = 0;
            p->phase = 1;
            p->frame = p->count = 0;
            play(0, p->sound[1]);
            func_0010CD64(&p->sound[17], 0.1f);
            func_0010CD64(&p->sound[18], 0.5f);
        }
        break;
    case 1:
        if (++p->frame >= 5) {
            p->flash = 1;
            p->frame = 0;
            if (++p->count >= 6) {
                p->count = 0;
                p->phase = 0;
            }
        }
        break;
    case 2:
        break;
    }
    p->elapsed += p->dt;
    play(5000, p->sound[11]);
}
