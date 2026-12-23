#include "common.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Actor { u8 pad[0x3D0]; u8 sound[4]; };
struct Gauge { u8 pad[0x80]; u8 table[4]; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[0x68 - 0x24];
    s32 stage;
    u8 gap6C[0x74 - 0x6C];
    s32 timer;
    f32 power;
    s32 falling;
};

extern "C" {
s32 func_003439A0(Actor *, s32);
void func_00339578(Gauge *);
void func_00349B2C(void *, const char *);
f32 func_0034522C(Actor *);
void func_003395B0(Gauge *);
void func_00339314(Gauge *);
s32 func_00350988();
void *func_0029157C();
void func_0029181C(void *, f32, f32);
void func_00352CA4(void *);
void BulletEntity_sling_bomb_create(Action *);
extern const f32 D_00635484;
extern u8 D_00697218;
extern Gauge *D_0069721C;
extern const char D_0070F578[], D_0070F590[];

static inline bool Audible()
{
    return !func_00350988() && D_00697218;
}

s32 func_005A083C(Action *self)
{
    Actor *actor = self->actor;
    self->timer--;
    if (func_003439A0(actor, 23))
        func_00339578(D_0069721C);
    if (func_003439A0(actor, 22)) {
        if (self->timer <= 0)
            self->stage++;
        if (self->stage == 1)
            func_00349B2C(actor->sound, D_0070F578);
        f32 power = func_0034522C(actor);
        if (power < self->power)
            self->falling++;
        else if (self->power < power)
            self->falling = 0;
        self->power = power;
        func_003395B0(D_0069721C);
    } else {
        if (self->stage >= 5) {
            if (self->falling < 10) {
                BulletEntity_sling_bomb_create(self);
                self->timer = (s32)(D_00635484 * 25.499998f * 0.016666666f);
            } else {
                func_00349B2C(actor->sound, D_0070F590);
                func_00352CA4(D_0069721C->table);
            }
        }
        self->stage = 0;
        self->power = 0.0f;
        self->falling = 0;
    }
    func_00339314(D_0069721C);
    if (Audible()) {
        f32 power = func_0034522C(self->actor);
        func_0029181C(func_0029157C(), power, power);
    }
    return 0;
}
}
