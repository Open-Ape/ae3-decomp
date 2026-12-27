/* matching device: -mvu0-use-vf1-vf31 for the position arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the two motion updates and the position at +0x40. */
struct Body {
    u8 pad[0x40];
    union { s128 bits; Vec value; } position;
    Vec direction;
};

extern const void *enemy_MoveGuide_vtable;
struct Handler { const void *vt; };
extern s8 D_0072C830;
extern Handler D_0072C998;

struct Horizontal {
    u8 pad[4];
    Body *body;
    u8 pad8[0x18];
    s128 target;
    u8 pad30[4];
    Handler *handler;
    u8 pad38[0x20];
    f32 limit;
    s32 mode;
    f32 elapsed, duration;
    bool flag, enabled;
    f32 progress;
};
struct Vertical {
    u8 pad[4];
    Body *body;
    u8 pad8[0x14];
    f32 duration;
};

extern "C" void enemy_Jump_begin(Vertical *, s32, f32, f32, f32, f32);
extern "C" void enemy_Move_begin(Horizontal *, f32, f32, f32);

static inline f32 GetX(s128 v)
{
    f32 f;
    /* matching device: extract the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 GetY(s128 v)
{
    return GetX(m2c_ee_prot3w(v));
}

extern "C" s128 groundEnemy_findGroundWithin(const Vec *, f32);

/* Configures a timed forward rush and, for nonzero height, adjusts the jump to use the same duration. */
extern "C" void groundEnemy_prepareRush(Horizontal *h, Vertical *v, Body *body, f32 speed, f32 height, f32 duration)
{
    Vec dir = __builtin_mips5900_vmulf(15, body->direction, speed, body->direction);
    dir = __builtin_mips5900_vmulf(15, dir, duration, dir);
    Vec probe = __builtin_mips5900_vadd(15, body->position.value, dir, body->position.value);
    s128 target = groundEnemy_findGroundWithin(&probe, 30.0f);
    if (!D_0072C830) {
        /* matching device: set the guard before the table pointer. */
        *(volatile s8 *)&D_0072C830 = 1;
        D_0072C998.vt = &enemy_MoveGuide_vtable;
    }
    h->body = body;
    h->handler = &D_0072C998;
    h->enabled = true;
    h->mode = 2;
    enemy_Move_begin(h, speed, 0.0f, 0.0f);
    h->flag = false;
    h->target = target;
    h->progress = 0.0f;
    h->duration = duration;
    h->elapsed = 0.0f;
    if (height != 0.0f) {
        f32 y = GetY(target);
        s128 pos = body->position.bits;
        v->body = body;
        enemy_Jump_begin(v, 0, GetY(pos), y, height, 98.0f);
        f32 ratio = v->duration / duration;
        enemy_Jump_begin(v, 0, GetY(body->position.bits), y, height, ratio * ratio * 98.0f);
    }
}
