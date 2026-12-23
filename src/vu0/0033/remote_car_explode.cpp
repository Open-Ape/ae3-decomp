// Destroys the remote control car, with an optional explosion that depends on the kind of car.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: the VU0 constant register vf0 (0, 0, 0, 1), named so that vector code can use it. */
register Vec unit asm("vf0");

struct Name {
    u128 a, b;
};

/* Field names are inferred from their uses. */
struct Body {
    u8 pad[0x80];
    s32 speed;
};
struct Shadow;
struct World;
struct Manager;
struct Car {
    u8 pad[0x30];
    u128 position;
    u8 pad40[0xC];
    s32 phase;
    u8 pad50[8];
    Body *body;
    u8 pad5C[0x34];
    Shadow *shadow;
    u8 pad94[0x3E8 - 0x94];
    s32 kind;
    u8 pad3EC[0xD];
    u8 active;

    bool running() const { return (u32)phase < 2; }
};

extern "C" {
extern World *D_00697CF0;
extern Manager *D_00697CF8;
extern const Name D_0070F2E0;
Name Octaword_fromText(const char *) throw();
s32 func_0036252C(const Name &, u128, s32, s32, u8, s32, u8, f32);
void func_0020C0F8(f32, f32, f32, f32);
void ExploadeEntity_create(const Name &, const char *, u128, Vec, World *);
void func_0033A950(Shadow **, u8);
void func_0031C390(Manager *, Car *);
void func_0033905C(Car *, u8);
void Entity_kill(Car *);
void func_00338A04(Car *, bool);
}

static inline Vec upward()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline void startEffect(const char *effect, u128 position, Vec direction, World *world)
{
    Name name = Octaword_fromText(effect);
    ExploadeEntity_create(name, effect, position, direction, world);
}

void func_00338A04(Car *self, bool explode)
{
    if (self->running()) {
        if (explode) {
            const char *effect;
            if (self->kind == 3) {
                func_0036252C(Name(D_0070F2E0), self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
                func_0020C0F8(0.4f, 4.0f, 0.7f, 0.0f);
                effect = "rccar3_explosion";
            } else {
                func_0020C0F8(0.2f, 2.0f, 0.4f, 0.0f);
                effect = "rccar_explosion";
            }
            startEffect(effect, self->position, upward(), D_00697CF0);
        }
        self->active = 0;
        func_0033A950(&self->shadow, 0);
        self->body->speed = 0;
        func_0031C390(D_00697CF8, self);
        func_0033905C(self, 0);
        Entity_kill(self);
    }
}
