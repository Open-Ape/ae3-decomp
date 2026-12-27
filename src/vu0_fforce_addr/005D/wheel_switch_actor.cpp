/* matching device: compile with -Os -G0 -mvu0-use-vf1-vf31 -fforce-addr for the retained member addresses. */
#include "game/entity/HeroSwitchEntity.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef simd::Octaword Name;
struct Pose { u128 rows[7]; };
struct Config { Name model, clip; u128 pad; Pose pose; u128 tail; };
struct Model { u8 data[0xE0]; };
struct Effect { u8 pad[0x80]; s128 value; u8 rest[0x60]; };
struct Channel { u8 pad[0xA0]; s128 value; };

struct Iterator { void **p; };
struct Range { Iterator first, last; void **end; };
struct Fn {};

/* The table of the trigger. */
struct TriggerMethods { void (*set)(TriggerPart *, s32); };

extern "C" {
extern const char D_007189B0[], HeroSwitchEntity_vtable[];
extern const TriggerMethods HeroSwitchTrigger_vtable;
extern const char D_007189C0[], D_007189D0[], D_007189E8[], D_007189F8[], D_00718A10[];
extern const char D_00718A50[], D_00718A58[], D_00718A68[];
extern const s128 D_00718A40; /* "iHeroSwitch" */
void Entity_construct_base(HeroSwitchEntity *, const char *, s32, const HeroSwitchEntitySettings *, s32);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
void MessagePipe_construct(void *);
void EntityModelSettings_construct(Config *, HeroSwitchEntity *);
void EntityTransform_constructFromName(Pose *, const Name *, s32);
void Octaword_fromText(Name *, const char *);
void EntityModel_construct(Model *, Config *);
void EntityModel_playMotion(Model *, const Name *, f32);
void EntityModel_applyMotionTime(Model *);
void *EntityModel_getValues(Model *);
Channel *ValueInterfaceMap_get(void *, const char *);
void vector_pushBack_EntityModel(Range *, Model **);
void TrackList_add(Range *, Effect **);
void ValueInterface_constructX(Effect *, f32);
void ValueInterface_reqDstX(Effect *, f32, f32);
void ValueInterface_reqImm(Channel *, s128);
s32 MessagePipe_takeText(void *, const char *);
void MessagePipe_clear(void *);
Fn EntityModels_update(Iterator, Iterator, Fn);
Fn TrackList_update(Iterator, Iterator, Fn);
Entity *getPlayer(void);
void HeroSwitchEntity_construct(HeroSwitchEntity *self, const HeroSwitchEntitySettings *settings);
void HeroSwitchEntity_update(HeroSwitchEntity *self);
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

static inline void place(Config &config, Pose &pose, Name &name, HeroSwitchEntity *self)
{
    EntityModelSettings_construct(&config, self);
    name = self->settings.place;
    EntityTransform_constructFromName(&pose, &name, 1);
    config.pose = pose;
}

static inline Model *build(Config &config)
{
    Model *model = new Model;
    EntityModel_construct(model, &config);
    return model;
}

void HeroSwitchEntity_construct(HeroSwitchEntity *self, const HeroSwitchEntitySettings *settings)
{
    /* matching device: the frame starts with two unused quadwords. */
    u128 unused[2];
    Config config;
    Pose pose;
    Name name;
    Entity_construct_base(self, D_007189B0, sizeof(HeroSwitchEntity), settings, 5);
    /* matching device: form both member addresses before the field stores. */
    Range *values = (Range *)&self->values;
    Effect **spin = (Effect **)&self->spin;
    *(const void **)self = HeroSwitchEntity_vtable;
    self->settings = *settings;
    ((Range &)self->models).first.p = 0;
    ((Range &)self->models).last.p = 0;
    ((Range &)self->models).end = 0;
    ((Range &)self->values).first.p = 0;
    ((Range &)self->values).last.p = 0;
    ((Range &)self->values).end = 0;
    self->step = 0;
    Timer_set(&self->touchTime, 0.0f);
    MessagePipe_construct(self->messages);
    self->trigger.vtable = (const TriggerPartMethods *)&HeroSwitchTrigger_vtable;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0.0f;
    self->trigger.next = 0;
    Timer_set(&self->speed, 0.0f);
    Timer_set(&self->onTime, 0.0f);
    self->onFrames = 0;
    self->target = 0;
    Timer_set(&self->hitTime, 0.0f);
    self->hit = 0;

    place(config, pose, name, self);
    Octaword_fromText(&name, D_007189C0);
    config.model = name;
    Octaword_fromText(&name, D_007189D0);
    config.clip = name;
    self->base = build(config);

    place(config, pose, name, self);
    Octaword_fromText(&name, D_007189E8);
    config.model = name;
    Octaword_fromText(&name, D_007189F8);
    config.clip = name;
    self->wheel = build(config);
    name = config.clip;
    EntityModel_playMotion((Model *)self->wheel, &name, 0.0f);

    place(config, pose, name, self);
    Octaword_fromText(&name, D_00718A10);
    config.model = name;
    self->panel = build(config);

    vector_pushBack_EntityModel((Range *)&self->models, (Model **)&self->base);
    vector_pushBack_EntityModel((Range *)&self->models, (Model **)&self->wheel);
    vector_pushBack_EntityModel((Range *)&self->models, (Model **)&self->panel);
    config.model = self->settings.place;
    EntityTransform_constructFromName(&pose, &config.model, 1);
    self->position = pose.rows[0];
    Effect *effect = new Effect;
    ValueInterface_constructX(effect, 0.0f);
    self->spin = effect;
    TrackList_add(values, spin);
}

void HeroSwitchEntity_update(HeroSwitchEntity *self)
{
    Timer_advance(&self->hitTime, 1.0f);
    switch (self->step) {
    case 0: {
        self->trigger.value = clamp(0.0f, 0.0f, 1.0f);
        ValueInterface_reqDstX((Effect *)self->spin, 0.0f, 2.0f);
        if (MessagePipe_takeText(self->messages, D_00718A50)) {
            self->step = 1;
            f32 start;
            Timer_set(&start, 3.0f);
            self->speed = start;
        }
        break;
    }
    case 1: {
        self->trigger.value = clamp(0.0f, 0.0f, 1.0f);
        ValueInterface_reqDstX((Effect *)self->spin, self->speed * 0.19999999f, 1.0f);
        if (MessagePipe_takeText(self->messages, D_00718A50))
            self->speed += 3.0f;
        else
            Timer_advance(&self->speed, -1.0f);
        f32 rate = Timer_get(&self->speed) * 0.125f;
        void *channels = EntityModel_getValues((Model *)self->wheel);
        s128 v = m2c_ee_vec4_bits(lowLane(ValueInterfaceMap_get(channels, D_00718A58)->value) * rate, 0.0f, 0.0f, 0.0f);
        ValueInterface_reqImm(ValueInterfaceMap_get(channels, D_00718A58), v);
        if (Timer_get(&self->speed) < 0.0f) {
            self->step = 0;
        } else if (Timer_get(&self->speed) >= 8.0f) {
            self->step = 2;
            ValueInterface_reqDstX((Effect *)self->spin, 0.0f, 0.3f);
            self->onTime = 0.0f;
            self->onFrames = 0;
            ((const TriggerMethods *)self->trigger.vtable)->set(&self->trigger, 1);
            Name name;
            Octaword_fromText(&name, D_00718A68);
            EntityModel_playMotion((Model *)self->wheel, &name, 0.0f);
            ValueInterface_reqImm(ValueInterfaceMap_get(EntityModel_getValues((Model *)self->wheel), D_00718A58),
                          m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f));
            EntityModel_applyMotionTime((Model *)self->wheel);
        }
        break;
    }
    case 2: {
        ++self->onFrames;
        Timer_advance(&self->onTime, 1.0f);
        if (self->onFrames == 30)
            ValueInterface_reqDstX((Effect *)self->spin, -0.031415924f, 2.0f);
        TriggerPart *trigger = &self->trigger;
        self->trigger.value = clamp(1.0f - self->onTime * 0.0666666627f, 0.0f, 1.0f);
        void *channels = EntityModel_getValues((Model *)self->wheel);
        s128 v = m2c_ee_vec4_bits(lowLane(ValueInterfaceMap_get(channels, D_00718A58)->value) * (1.0f - self->trigger.value),
                                  0.0f, 0.0f, 0.0f);
        ValueInterface_reqImm(ValueInterfaceMap_get(channels, D_00718A58), v);
        if (self->onTime >= 15.0f) {
            Name name;
            Octaword_fromText(&name, D_007189F8);
            EntityModel_playMotion((Model *)self->wheel, &name, 0.0f);
            self->step = 0;
            ((const TriggerMethods *)trigger->vtable)->set(trigger, 0);
        }
        break;
    }
    }
    MessagePipe_clear(self->messages);
    Iterator lastModel = ((Range &)self->models).last;
    EntityModels_update(((Range &)self->models).first, lastModel, Fn());
    Iterator lastValue = ((Range &)self->values).last;
    TrackList_update(((Range &)self->values).first, lastValue, Fn());
    self->angle += lowLane(((Effect *)self->spin)->value);
    Timer_advance(&self->touchTime, 1.0f);
    if (Timer_get(&self->touchTime) > 1.0f) {
        Entity *player = getPlayer();
        HeroSwitchPart *part = (HeroSwitchPart *)player->query((u128)D_00718A40);
        if (self == part->touched)
            part->touched = 0;
    }
}
