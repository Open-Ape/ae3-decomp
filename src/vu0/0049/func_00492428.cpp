#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix {
    s128 row[4];
};
struct Name { s128 part[2]; };

/* Inferred from the state dispatch, step motion and event arguments. */
struct Actor {
    void *vt;
    u8 gap04[0x58];
    s32 kind;
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 pending;
    u8 blocked, gap79[2], active;
    u8 gap7c[0x64];
    void *model;
    u8 gapE4[12];
    s128 position, direction;
    u8 gap110[16];
    f32 delta;
    u8 gap124[0x28];
    f32 elapsed;
    u8 gap150[0x3c];
    f32 spread, speed;
    u8 gap194[0x14];
    f32 limit;
    u8 gap1ac[0x2674-0x1ac];
    f32 current;
    u8 gap2678[4];
    f32 maximum;
    u8 gap2680[0x32f0-0x2680];
    Vec velocity;
    f32 remaining;
};

/* matching device: each lane reference keeps its own 16-byte stack slot. */
struct Lane {
    s128 *value;
    s32 axis;
} __attribute__((aligned(16)));
extern "C" {
/* matching device: typed lane reference; the definition uses a pointer to a pointer. */
void func_0044BDCC(Lane *, s128 *, s32);
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
s32 func_001058B4(s32);
s32 func_00106610(s32, s32, f32);
/* matching device: the caller uses the result, so it is declared s32; the definition returns nothing. */
s32 func_00106668(s128, s128, s32);
s128 func_00108830(void);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010EFE0(void *, const char *);
void ShockWaveEntity_create(const Name &, const char *, s128, Actor *);
/* matching device: the name is returned through an explicit pointer to a chosen stack slot. */
void Octaword_fromText(Name *, const char *);
f32 fastSin(f32);
f32 fastCos(f32);
f32 func_0036F548(void *, f32, f32);
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044BD5C(s128, s32);
s128 func_0044BD80(s128, s32, f32);
s128 func_0044BE04(s128);
/* matching device: the matrix is a reference here and a vector pointer in the definition. */
s128 func_00468E24(const Matrix &, s128);
s128 func_0047DACC(s128, f32);
s128 func_00495A60(Actor *);
extern u8 D_00698E48[];
extern const char D_006C3050[], D_006C3A10[], D_006C3A18[];
}

static inline void RotationY(Matrix &result, Matrix &m, f32 angle)
{
    func_00441F40(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = func_0044BD3C(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    result.row[0] = m.row[0];
    result.row[1] = m.row[1];
    result.row[2] = m.row[2];
    result.row[3] = m.row[3];
}

static inline f32 Read(const Lane &lane) { return func_0044BD5C(*lane.value, lane.axis); }

static inline void Write(const Lane &lane, f32 v)
{
    s32 axis = lane.axis;
    s128 *value = lane.value;
    /* matching device: finish the clamp before fetching the vector. */
    asm("" : "+f"(v) : : "memory");
    *value = func_0044BD80(*value, axis, v);
}

/* matching device: a macro, so that no pointer to the lane slots is formed before the first call. */
#define CLAMP(v, lane) \
    func_0044BDCC(&lane[0], v, 0); \
    func_0044BDCC(&lane[1], v, 0); \
    Write(lane[0], Read(lane[1]) >? -105.0f); \
    func_0044BDCC(&lane[2], v, 0); \
    func_0044BDCC(&lane[3], v, 0); \
    Write(lane[2], Read(lane[3]) <? 105.0f); \
    func_0044BDCC(&lane[4], v, 2); \
    func_0044BDCC(&lane[5], v, 2); \
    Write(lane[4], Read(lane[5]) >? -55.0f); \
    func_0044BDCC(&lane[6], v, 2); \
    func_0044BDCC(&lane[7], v, 2); \
    Write(lane[6], Read(lane[7]) <? 65.0f);

static inline s128 Aim(Actor *p, Matrix &turn, Matrix &scratch) __attribute__((always_inline));
static inline s128 Aim(Actor *p, Matrix &turn, Matrix &scratch)
{
    f32 half = p->spread * 0.01745329f * 0.5f;
    RotationY(turn, scratch, func_0036F548(D_00698E48, -half, half));
    Vec dir = (Vec)func_00468E24(turn, p->direction);
    s128 target = (s128)__builtin_mips5900_vadd(15, (Vec)p->position,
        __builtin_mips5900_vmulf(15, dir, 40.0f, dir), (Vec)p->position);
    return target;
}

static inline void Launch(Actor *p, s128 target)
{
    s128 heading = func_0044BE04(func_0047DACC((s128)__builtin_mips5900_vsub(15, (Vec)target, (Vec)p->position, (Vec)target), 0.0f));
    p->direction = heading;
    p->velocity = __builtin_mips5900_vmulf(15, (Vec)heading, p->speed, (Vec)heading);
    p->remaining = 0.5f;
    func_00104470(p, 1);
}

extern "C" void func_00492428(Actor *p)
{
    /* matching device: the slots follow the order in which the original temporaries were created. */
    Matrix first, second;
    Lane lanes1[8];
    Name name;
    Lane lanes3[8];
    Lane lanes5[8];
    s128 target1, target3, target5;
    u8 *base = (u8 *)p;
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case -1:
        break;
    case 0:
        if (p->kind == 8) {
            func_0010A73C(base + 0x26D0, 0);
            func_0010A744(base + 0x26D0, 0);
        } else if (p->kind == 9) {
            func_0010A73C(base + 0x26D0, 0);
            func_0010A744(base + 0x26D0, 0);
        } else {
            func_0010A73C(base + 0x26D0, 1);
            func_0010A744(base + 0x26D0, 1);
        }
        func_0010EFE0(p->model, D_006C3050);
        p->direction = func_00495A60(p);
        func_00104470(p, 1);
        func_0010CD14(base + 0x14F0);
        p->delay = 0.7f;
        break;
    case 1: {
        void *part = base + 0x26D0;
        void *again = part;
        func_0010A73C(part, 0);
        /* matching device: an unused value after the first call frees a slot for the constant loads. */
        asm("" : "+r"(part));
        func_0010A744(again, 0);
        func_0010CD14(base + 0x1570);
        target1 = Aim(p, first, second);
        s128 *point = &target1;
        CLAMP(point, lanes1);
        Launch(p, target1);
        break;
    }
    case 2: {
        f32 dt = p->delta;
        p->position = (s128)__builtin_mips5900_vadd(15, (Vec)p->position,
            __builtin_mips5900_vmulf(15, p->velocity, dt, p->velocity), (Vec)p->position);
        p->remaining -= dt;
        if (p->remaining <= 0.0f) {
            Octaword_fromText(&name, D_006C3A10);
            ShockWaveEntity_create(name, D_006C3A18, p->position, p);
            func_00104470(p, 1);
            func_0010CD14(base + 0x11A0);
            p->delay = 0.2f;
            func_0010CD14(base + 0x9C0);
            func_0010CD14(base + 0x1F70);
        }
        break;
    }
    case 3:
        func_0010CD14(base + 0x1570);
        {
        target3 = Aim(p, second, first);
        s128 *point = &target3;
        CLAMP(point, lanes3);
        Launch(p, target3);
        }
        break;
    case 4: {
        f32 dt = p->delta;
        p->position = (s128)__builtin_mips5900_vadd(15, (Vec)p->position,
            __builtin_mips5900_vmulf(15, p->velocity, dt, p->velocity), (Vec)p->position);
        p->remaining -= dt;
        if (p->remaining <= 0.0f) {
            Octaword_fromText(&name, D_006C3A10);
            ShockWaveEntity_create(name, D_006C3A18, p->position, p);
            func_00104470(p, 1);
            func_0010CD14(base + 0x11A0);
            p->delay = 0.2f;
            func_0010CD14(base + 0x9C0);
            func_0010CD14(base + 0x1F70);
        }
        break;
    }
    case 5:
        func_0010CD14(base + 0x1570);
        {
        target5 = Aim(p, second, first);
        s128 *point = &target5;
        CLAMP(point, lanes5);
        Launch(p, target5);
        }
        break;
    case 6: {
        f32 dt = p->delta;
        p->position = (s128)__builtin_mips5900_vadd(15, (Vec)p->position,
            __builtin_mips5900_vmulf(15, p->velocity, dt, p->velocity), (Vec)p->position);
        p->remaining -= dt;
        if (p->remaining <= 0.0f) {
            Octaword_fromText(&name, D_006C3A10);
            ShockWaveEntity_create(name, D_006C3A18, p->position, p);
            func_00104470(p, 1);
            func_0010CD14(base + 0x11A0);
            p->pending = 0;
            p->blocked = 1;
            func_0010CD14(base + 0x9C0);
            func_0010CD14(base + 0x1F70);
        }
        break;
    }
    case 7: {
        func_0010A73C(base + 0x26D0, 0);
        s32 offset = 2 - func_00106668(p->position, func_00108830(), 0);
        s32 index = func_001058B4(func_00106610(0, 3, p->current / p->maximum) * 3 + offset);
        s32 choices[] = {5, 6, 7, 2, 3, 4};
        func_001043E8(p, choices[index], 1);
        p->active = 1;
        if (p->elapsed >= p->limit)
            func_001043E8(p, 7, 1);
        break;
    }
    }
}
