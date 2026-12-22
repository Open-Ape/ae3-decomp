#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the constructor's stores and calls. Field names are guesses. */
struct Name { s128 key[2]; };
struct Handle { s16 index, serial; };
struct VectorTrack {
    f32 time, duration;
    s32 curve, pad;
    s128 value, start, end;
};
struct ScalarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};
struct Position {
    VectorTrack path;
    ScalarTrack height;
    u32 pad[2];
};
struct Figure { u8 pad[0x40]; };
/* Size 0x440, as passed to the base constructor. */
struct Vehicle {
    const char *table;
    u8 pad4[0x58 - 4];
    void *owner;
    u8 gap5C[4];
    const char *listener;
    u8 gap64[0x80 - 0x64];
    Vehicle *target;
    u8 gap84[0x90 - 0x84];
    Figure figure;
    Position position;
    u8 gap130[0x1A0 - 0x130];
    u8 facing[0x2C0 - 0x1A0];
    Position velocity;
    u8 gap320[0x3B0 - 0x320];
    Vec up;
    s128 field3C0;
    s32 field3D0;
    u8 gap3D4[0x3E8 - 0x3D4];
    s32 field3E8, field3EC, field3F0, field3F4;
    bool flag3F8, flag3F9, flag3FA, flag3FB, flag3FC;
    s32 field400;
    Handle effect;
    u8 gap408[0x430 - 0x408];
    s32 field430;
    const char *callback;
    Vehicle *callbackTarget;
};

/* matching device: vf0 holds the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

extern "C" {
void func_0020AE70(Vehicle *, const char *, s32, const Name *, s32);
void func_0033A08C(Figure *);
void func_0033A270(Figure *, const Name *, const Name *, s32);
const Name *func_0034A890();
void func_003554D4(Position *);
void func_00355934(void *, s128);
f32 func_0044C3A8(s128);
extern s32 D_006499AC;
extern const char D_006B30F0[], D_006B3128[], D_006B3138[], D_0070F480[];
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

/* World up. The first masked write fills x, z and w, the second fills y. */
static inline Vec Up()
{
    Vec v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

extern "C" void func_0059FE80(Vehicle *self, void *owner, const Name *name, s128 position, s128 facing)
{
    func_0020AE70(self, D_0070F480, sizeof(Vehicle), name, 2);
    self->table = D_006B30F0;
    self->owner = owner;
    self->listener = D_006B3138;
    self->target = self;
    func_0033A08C(&self->figure);
    func_003554D4(&self->position);
    self->field3C0 = 0;
    self->field3D0 = 0;
    self->field3EC = 0;
    self->field3F0 = 0;
    self->field3F4 = 0;
    self->flag3F8 = false;
    self->flag3FA = false;
    self->flag3FB = true;
    self->flag3FC = false;
    self->field400 = 0;
    self->effect.index = -1;
    self->effect.serial = -1;
    self->field430 = 0;
    self->callback = D_006B3128;
    self->field3E8 = D_006499AC;
    self->callbackTarget = self;
    self->up = Up();

    const Name *model = func_0034A890();
    func_0033A270(&self->figure, model, model, 1);
    self->flag3F9 = true;

    s128 flat = SetY(position, 0.0f);
    self->position.path.start = self->position.path.end = self->position.path.value = flat;
    self->position.path.time = self->position.path.duration = 0.0f;
    f32 y = func_0044C3A8(position);
    self->position.height.start = self->position.height.end = self->position.height.value = y;
    self->position.height.time = self->position.height.duration = 0.0f;

    func_00355934(self->facing, facing);

    s128 speed = (s128)__builtin_mips5900_vmulf(15, (Vec)facing, 30.0f, (Vec)facing);
    flat = SetY(speed, 0.0f);
    self->velocity.path.start = self->velocity.path.end = self->velocity.path.value = flat;
    self->velocity.path.time = self->velocity.path.duration = 0.0f;
    y = func_0044C3A8(speed);
    self->velocity.height.start = self->velocity.height.end = self->velocity.height.value = y;
    self->velocity.height.time = self->velocity.height.duration = 0.0f;
}
