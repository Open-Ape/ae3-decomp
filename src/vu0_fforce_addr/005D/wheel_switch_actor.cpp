/* matching device: compile with -Os -G0 -mvu0-use-vf1-vf31 -fforce-addr for the retained member addresses. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the constructor, the per-frame update and the model calls. Names are guesses. */
struct Name { u128 lo, hi; };
struct Settings { Name self, place, extra; };
struct Pose { u128 rows[7]; };
struct Config { Name model, clip; u128 pad; Pose pose; u128 tail; };
struct Model { u8 data[0xE0]; };
struct Effect { u8 pad[0x80]; s128 value; u8 rest[0x60]; };
struct Channel { u8 pad[0xA0]; s128 value; };
struct Timer { f32 value; };

struct Iterator { void **p; };
struct Range { Iterator first, last; void **end; };
struct Fn {};

struct Switch;
struct SwitchMethods { void (*set)(Switch *, s32); };
struct Switch {
    const SwitchMethods *vt;
    u8 active;
    s32 on, off;
};

struct Object;
struct Slot { Object *owner; };
struct Registry;
struct RegistryMethods { void *slots[2]; Slot *(*find)(Registry *, s128); };
struct Registry { RegistryMethods *vt; };

struct Object {
    const void *vt;
    u8 pad4[0x2C];
    u128 position;
    u8 pad40[0x20];
    Settings settings;
    Model *first, *wheel, *third;
    Range models, effects;
    s32 state;
    Timer age;
    u8 clip[8];
    Switch toggle;
    f32 amount;
    u8 enabled;
    Timer speed;
    f32 angle;
    Effect *effect;
    Timer fade;
    s32 count;
    void *registry;
    Timer clock;
    u8 done;
};

extern "C" {
extern const char D_007189B0[], D_006B5248[];
extern const SwitchMethods D_006B5280;
extern const char D_007189C0[], D_007189D0[], D_007189E8[], D_007189F8[], D_00718A10[];
extern const char D_00718A50[], D_00718A58[], D_00718A68[];
extern const s128 D_00718A40;
void func_0020AE70(Object *, const char *, s32, const Settings *, s32);
void func_0037A6DC(Timer *, f32);
f32 func_0037A6E4(Timer *);
void func_0037A738(Timer *, f32);
void func_0037D5C0(void *);
void func_0037E7A8(Config *, Object *);
void func_00379B9C(Pose *, const Name *, s32);
void func_0035AB88(Name *, const char *);
void func_0037F5DC(Model *, Config *);
void func_0037F180(Model *, const Name *, f32);
void func_0037F268(Model *);
void *func_0037EF3C(Model *);
Channel *func_0037B2D4(void *, const char *);
void func_005DEFEC(Range *, Model **);
void func_005242F4(Range *, Effect **);
void func_0038A8C0(Effect *, f32);
void func_0038A498(Effect *, f32, f32);
void func_0038A5D0(Channel *, s128);
s32 func_0037E060(void *, const char *);
void func_0037E3F4(void *);
Fn func_005DFC8C(Iterator, Iterator, Fn);
Fn func_00525304(Iterator, Iterator, Fn);
Registry *func_00221644(void);
void func_005DEBC4(Object *self, const Settings *settings);
void func_005DF4E8(Object *self);
}

static inline f32 lowLane(s128 v)
{
    f32 x;
    /* matching device: sign extend the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 clamp(f32 x, f32 lo, f32 hi)
{
    f32 r;
    /* matching device: keep max.s and min.s when the operands are constants. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(x), "f"(lo));
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(r), "f"(hi));
    return r;
}

static inline void place(Config &config, Pose &pose, Name &name, Object *self)
{
    func_0037E7A8(&config, self);
    name = self->settings.place;
    func_00379B9C(&pose, &name, 1);
    config.pose = pose;
}

static inline Model *build(Config &config)
{
    Model *model = new Model;
    func_0037F5DC(model, &config);
    return model;
}

void func_005DEBC4(Object *self, const Settings *settings)
{
    /* matching device: the frame starts with two unused quadwords. */
    u128 unused[2];
    Config config;
    Pose pose;
    Name name;
    func_0020AE70(self, D_007189B0, 0x130, settings, 5);
    /* matching device: form both member addresses before the field stores. */
    Range *effects = &self->effects;
    Effect **effectSlot = &self->effect;
    self->vt = D_006B5248;
    self->settings = *settings;
    self->models.first.p = 0;
    self->models.last.p = 0;
    self->models.end = 0;
    self->effects.first.p = 0;
    self->effects.last.p = 0;
    self->effects.end = 0;
    self->state = 0;
    func_0037A6DC(&self->age, 0.0f);
    func_0037D5C0(self->clip);
    self->toggle.vt = &D_006B5280;
    self->toggle.active = 0;
    self->toggle.off = 9;
    self->toggle.on = 9;
    self->amount = 0.0f;
    self->enabled = 0;
    func_0037A6DC(&self->speed, 0.0f);
    func_0037A6DC(&self->fade, 0.0f);
    self->count = 0;
    self->registry = 0;
    func_0037A6DC(&self->clock, 0.0f);
    self->done = 0;

    place(config, pose, name, self);
    func_0035AB88(&name, D_007189C0);
    config.model = name;
    func_0035AB88(&name, D_007189D0);
    config.clip = name;
    self->first = build(config);

    place(config, pose, name, self);
    func_0035AB88(&name, D_007189E8);
    config.model = name;
    func_0035AB88(&name, D_007189F8);
    config.clip = name;
    self->wheel = build(config);
    name = config.clip;
    func_0037F180(self->wheel, &name, 0.0f);

    place(config, pose, name, self);
    func_0035AB88(&name, D_00718A10);
    config.model = name;
    self->third = build(config);

    func_005DEFEC(&self->models, &self->first);
    func_005DEFEC(&self->models, &self->wheel);
    func_005DEFEC(&self->models, &self->third);
    config.model = self->settings.place;
    func_00379B9C(&pose, &config.model, 1);
    self->position = pose.rows[0];
    Effect *effect = new Effect;
    func_0038A8C0(effect, 0.0f);
    self->effect = effect;
    func_005242F4(effects, effectSlot);
}

void func_005DF4E8(Object *self)
{
    func_0037A738(&self->clock, 1.0f);
    switch (self->state) {
    case 0: {
        self->amount = clamp(0.0f, 0.0f, 1.0f);
        func_0038A498(self->effect, 0.0f, 2.0f);
        if (func_0037E060(self->clip, D_00718A50)) {
            self->state = 1;
            Timer start;
            func_0037A6DC(&start, 3.0f);
            self->speed = start;
        }
        break;
    }
    case 1: {
        self->amount = clamp(0.0f, 0.0f, 1.0f);
        func_0038A498(self->effect, self->speed.value * 0.19999999f, 1.0f);
        if (func_0037E060(self->clip, D_00718A50))
            self->speed.value += 3.0f;
        else
            func_0037A738(&self->speed, -1.0f);
        f32 rate = func_0037A6E4(&self->speed) * 0.125f;
        void *channels = func_0037EF3C(self->wheel);
        s128 v = m2c_ee_vec4_bits(lowLane(func_0037B2D4(channels, D_00718A58)->value) * rate, 0.0f, 0.0f, 0.0f);
        func_0038A5D0(func_0037B2D4(channels, D_00718A58), v);
        if (func_0037A6E4(&self->speed) < 0.0f) {
            self->state = 0;
        } else if (func_0037A6E4(&self->speed) >= 8.0f) {
            self->state = 2;
            func_0038A498(self->effect, 0.0f, 0.3f);
            self->fade.value = 0.0f;
            self->count = 0;
            self->toggle.vt->set(&self->toggle, 1);
            Name name;
            func_0035AB88(&name, D_00718A68);
            func_0037F180(self->wheel, &name, 0.0f);
            func_0038A5D0(func_0037B2D4(func_0037EF3C(self->wheel), D_00718A58),
                          m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f));
            func_0037F268(self->wheel);
        }
        break;
    }
    case 2: {
        ++self->count;
        func_0037A738(&self->fade, 1.0f);
        if (self->count == 30)
            func_0038A498(self->effect, -0.031415924f, 2.0f);
        Switch *toggle = &self->toggle;
        self->amount = clamp(1.0f - self->fade.value * 0.0666666627f, 0.0f, 1.0f);
        void *channels = func_0037EF3C(self->wheel);
        s128 v = m2c_ee_vec4_bits(lowLane(func_0037B2D4(channels, D_00718A58)->value) * (1.0f - self->amount),
                                  0.0f, 0.0f, 0.0f);
        func_0038A5D0(func_0037B2D4(channels, D_00718A58), v);
        if (self->fade.value >= 15.0f) {
            Name name;
            func_0035AB88(&name, D_007189F8);
            func_0037F180(self->wheel, &name, 0.0f);
            self->state = 0;
            toggle->vt->set(toggle, 0);
        }
        break;
    }
    }
    func_0037E3F4(self->clip);
    Iterator modelsEnd = self->models.last;
    func_005DFC8C(self->models.first, modelsEnd, Fn());
    Iterator effectsEnd = self->effects.last;
    func_00525304(self->effects.first, effectsEnd, Fn());
    self->angle += lowLane(self->effect->value);
    func_0037A738(&self->age, 1.0f);
    if (func_0037A6E4(&self->age) > 1.0f) {
        Registry *registry = func_00221644();
        Slot *slot = registry->vt->find(registry, D_00718A40);
        if (self == slot->owner)
            slot->owner = 0;
    }
}
