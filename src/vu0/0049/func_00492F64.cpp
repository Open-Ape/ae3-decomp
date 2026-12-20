#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix { Vec row[4]; };
struct Effect {
    s128 direction, position;
    f32 strength;
    s128 kind;
    s64 serial;
};
struct Component { s128 *value; s32 axis; };

/* Inferred from the state dispatch, motion update and effect arguments. */
struct Actor {
    struct Methods {
        void *gap[11];
        void (*transform)(Matrix *, Actor *);
    } *vt;
    u8 gap04[0x5c];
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
    u8 gap124[0x24];
    u8 waiting;
    f32 elapsed;
    u8 gap150[0x30];
    f32 duration, lead;
    u8 gap188[0x20];
    f32 limit;
    u8 gap1ac[0x2674-0x1ac];
    f32 current;
    u8 gap2678[4];
    f32 maximum;
    u8 gap2680[0x3310-0x2680];
    Vec velocity;
    f32 remaining;
    s128 path[4];
    s64 serial;
};

extern "C" {
void func_001043E8(Actor *, s32, u8);
void func_00104448(Actor *, s32);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
s32 func_001058B4(s32);
s128 func_001063BC(s128);
s32 func_00106610(s32, s32, f32);
s32 func_00106668(s128, s128, s32);
s128 func_001066C0(s128, s128, f32);
f32 func_00106E84(s128, s128);
s128 func_00108830(void);
void func_00108CD8(void *, s128, s128, Actor *, f32, Effect);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010EFE0(void *, const char *);
s128 func_0044BD80(s128, s32, f32);
s128 func_00495A60(Actor *);
void func_00495C60(Actor *);
extern s64 D_006A2F28;
extern const char D_006C2F68[], D_006C2F98[], D_006C2FC0[], D_006C2FF0[], D_006C3010[];
extern s128 D_006C3A70;

/* matching device: -mvu0-use-vf1-vf31 enables the matrix and motion operations. */
void func_00492F64(Actor *p)
{
    Component y;
    Matrix m;
    Effect effect;
    s128 target;
    u8 *base = (u8 *)p;
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case -1:
        break;
    case 0: {
        func_0010A73C(base + 0x26D0, 0);
        func_0010A744(base + 0x26D0, 0);
        p->direction = func_00495A60(p);
        func_0010EFE0(p->model, D_006C2F68);
        p->path[0] = p->position;
        p->path[1] = p->position;
        p->path[2] = p->position;
        p->path[3] = p->position;
        s64 serial = D_006A2F28++;
        p->serial = serial;
        func_00104470(p, 1);
        p->waiting = 1;
        p->delay = p->duration - p->lead;
        func_0010CD14(base + 0x13F0);
        break;
    }
    case 1:
        p->waiting = 0;
        target = func_00108830();
        /* matching device: retain the component reference and axis on the stack. */
        y.value = &target;
        y.axis = 1;
        target = func_0044BD80(target, y.axis, 0.0f);
        p->path[0] = target;
        func_00104470(p, 1);
        break;
    case 2:
        func_00495C60(p);
        func_0010EFE0(p->model, D_006C2F98);
        func_00104470(p, 1);
        func_0010CD14(base + 0x8E0);
        func_0010CD9C(base + 0x13F0);
        func_0010CD64(base + 0x1470, 0.1f);
        func_0010CD14(base + 0x1FF0);
        func_0010CD14(base + 0x11A0);
        break;
    case 3: {
        if (func_001044B8(p, 1) > 0.3f) {
            func_0010CD14(base + 0x8E0);
            func_0010CD14(base + 0x11A0);
            func_0010CD14(base + 0x1FF0);
            func_00104448(p, 1);
        }
        f32 dt = p->delta;
        Vec step = __builtin_mips5900_vmulf(15, p->velocity, dt, p->velocity);
        p->position = (s128)__builtin_mips5900_vadd(15, (Vec)p->position, step, (Vec)p->position);
        p->remaining -= dt;
        p->vt->transform(&m, p);
        Vec local = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 5.0f, 1.0f);
        Vec lift = (Vec)m2c_ee_vec4_bits(0.0f, 30.0f, 0.0f, 0.0f);
        Vec pos = __builtin_mips5900_vmulbc(15, m.row[0], local, 1, m.row[0]);
        pos = __builtin_mips5900_vmaddbc(15, pos, m.row[1], local, 2, m.row[1]);
        pos = __builtin_mips5900_vmaddbc(15, pos, m.row[2], local, 4, m.row[2]);
        Vec result = __builtin_mips5900_vmaddbc(15, pos, m.row[3], local, 8, pos);
        Vec end = __builtin_mips5900_vadd(15, result, lift, lift);
        effect.direction = p->direction;
        effect.position = p->position;
        effect.strength = 20.0f;
        effect.kind = D_006C3A70;
        effect.serial = p->serial;
        func_00108CD8(base + 0x29A0, (s128)result, (s128)end, p, 10.0f, effect);
        if (p->remaining <= 0.0f)
            func_00104470(p, 1);
        break;
    }
    case 4:
        func_0010EFE0(p->model, D_006C2FC0);
        func_00104470(p, 1);
        p->pending = 0;
        p->blocked = 1;
        func_0010CD9C(base + 0x1470);
        break;
    case 5:
        if (func_00106E84(p->direction, func_001063BC(p->position)) > 0.0f)
            func_0010EFE0(p->model, D_006C2FF0);
        else
            func_0010EFE0(p->model, D_006C3010);
        func_00104470(p, 1);
        break;
    case 6:
        p->direction = func_001066C0(p->direction, func_001063BC(p->position), 10.0f);
        if (func_001044B8(p, 1) > 0.5f) {
            s32 offset = 2 - func_00106668(p->position, func_00108830(), 0);
            s32 index = func_001058B4(func_00106610(0, 3, p->current / p->maximum) * 3 + offset);
            s32 choices[] = {5, 6, 7, 2, 3, 4};
            func_001043E8(p, choices[index], 1);
            p->active = 1;
            if (p->elapsed >= p->limit)
                func_001043E8(p, 7, 1);
        }
        break;
    }
}
}
