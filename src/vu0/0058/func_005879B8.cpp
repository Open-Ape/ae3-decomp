#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the shot states of this actor. */
typedef float Vec __attribute__((vector_size(16)));
struct Tween {
    f32 time, duration;
    f32 (*curve)(f32);
    s32 active;
    f32 value, from, to;
};
struct Item { u8 pad[8]; void *target; };
struct Link { u8 pad[4]; Item *item; };
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0xE0 - 0x30];
    Vec facing;
    u8 padF0[0x160 - 0xF0];
    Tween lean, turn;
    u8 pad198[0x260 - 0x198];
    s128 offset;
    u8 pad270[0x2E4 - 0x270];
    Link *link;
    u8 pad2E8[0x3D0 - 0x2E8];
    u8 sound[0x8B8 - 0x3D0];
    s32 lookMode;
    f32 lookTime;
};
struct Targets { s32 pad; Actor **items; s32 count; };
struct Owner { u8 pad[0x34]; Targets targets; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    u8 pad30[0x50 - 0x30];
    s128 muzzle, direction;
};
struct Cone { s128 origin, direction; s32 kind; f32 range, angle, width; };
struct Camera;
struct CameraMethods { u8 pad[0xC]; void (*shake)(Camera *, s32, s128, f32); };
struct Camera { CameraMethods *methods; };
struct Random;

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: extract the signed low word after rotating Y into place. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

static inline Vec normalize(Vec v)
{
    Vec dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* matching device: preserve operand order in the scalar minimum. */
static inline f32 least(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

extern "C" {
extern Random D_00698E48;
s32 func_00343800(Actor *);
void func_003531A4(Targets *, Cone *, s32, s32);
Camera *func_0032161C();
void func_003460EC(Actor *, Vec);
f32 func_0036F548(Random *, f32, f32);
f32 func_0057F64C(f32);
f32 func_0057F658(f32);
void func_003452F8(Actor *, s128, f32 (*)(f32), f32, f32);
s32 func_00327934();
void func_002464B0(void *, s32, f32, f32);
void func_003497A8(void *, s32);
void func_00168968(f32, f32, f32);
void func_0020C0F8(f32, f32, f32, f32);
void func_0032734C(Owner *, Targets *, s128, s128, s32, s32);

void func_005879B8(Action *self)
{
    Owner *owner = self->owner;
    Actor *actor = self->actor;
    Targets *targets = &owner->targets;
    s32 airborne = func_00343800(actor);
    Cone cone;
    Vec ahead = (Vec)self->direction;
    Vec muzzle = (Vec)self->muzzle;
    Vec behind = __builtin_mips5900_vmulf(15, ahead, -15.0f, unit);
    Vec origin = __builtin_mips5900_vadd(15, muzzle, behind, unit);
    cone.origin = (s128)origin;
    cone.direction = (s128)ahead;
    cone.kind = 4;
    cone.range = 350.0f;
    cone.angle = 0.610865116f;
    cone.width = 60.0f;
    func_003531A4(targets, &cone, 1, 1);
    s128 direction = self->direction;
    if (owner->targets.count > 0) {
        s128 position = targets->items[0]->position;
        Vec toward = normalize(__builtin_mips5900_vsub(15, (Vec)position, (Vec)self->muzzle, unit));
        direction = (s128)toward;
        if (airborne) {
            Camera *camera = func_0032161C();
            camera->methods->shake(camera, 1, direction, 1.04719734f);
        }
        func_003460EC(actor, __builtin_mips5900_vadd(15, (Vec)position, (Vec)m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 0.0f), unit));
        actor->lookMode = 3;
        actor->lookTime = airborne ? 2.0f : 0.7f;
    }
    actor->offset = m2c_ee_vec4_bits(0.0f, 5.0f, 0.0f, 0.0f);
    f32 kick = airborne ? func_0036F548(&D_00698E48, 2.5f, 3.5f) : 1.0f;
    f32 lean = getY(direction) * -1.39626324f * kick;
    Vec facing = actor->facing, heading = (Vec)direction;
    Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(facing, heading), heading, facing);
    f32 turn = getY((s128)cross) * 0.436332256f * kick;
    f32 rest = 0.0f;

    actor->lean.time = rest;
    actor->lean.duration = 0.7f;
    actor->lean.from = actor->lean.value;
    actor->lean.to = lean;
    actor->lean.time = least(rest, 0.7f);
    actor->lean.curve = func_0057F658;
    actor->lean.active = 1;

    actor->turn.time = rest;
    actor->turn.duration = 0.6f;
    actor->turn.from = actor->turn.value;
    actor->turn.to = turn;
    actor->turn.time = least(rest, 0.6f);
    actor->turn.curve = func_0057F658;
    actor->turn.active = 1;

    if (!func_00343800(actor))
        func_003452F8(actor, direction, func_0057F64C, -8.0f, 0.3f);
    void *target = actor->link->item->target;
    func_002464B0(target, func_00327934(), 1.0f, 1.0f);
#ifdef VERSION_SCPS_15096
    func_003497A8(actor->sound, airborne ? 0x2D : 0x2B);
#else
    func_003497A8(actor->sound, airborne ? 0x2E : 0x2C);
#endif
    func_00168968(0.2f, 0.5f, 1.0f);
    func_0020C0F8(0.2f, 2.0f, 0.5f, 0.0f);
    func_0032734C(self->owner, targets, self->muzzle, self->direction, 3, 0);
}
}
