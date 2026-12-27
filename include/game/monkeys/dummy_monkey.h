#ifndef GAME_MONKEYS_DUMMY_MONKEY_H
#define GAME_MONKEYS_DUMMY_MONKEY_H

#include "game/monkeys/monkey.h"
#include "game/monkeys/world.h"

/* The part "Trigger", as every switch of a stage has it (TriggerPart in game/entity/parts.h). */
struct TriggerBase {
    u8 on;                      /* 0x04 */
    s32 unknown_08, unknown_0C;
    f32 value;                  /* 0x10 */

    TriggerBase() : on(0), unknown_08(9), unknown_0C(9), value(0.0f) {}
    virtual void set(s32 on) = 0;
    virtual ~TriggerBase() {}
};

struct DummyMonkeyTrigger : TriggerBase {
    virtual void set(s32 on);
};

/* The part "monkey": the same functions in the same order as monkey::MonkeyPart. */
struct DummyMonkeyPart {
    const monkey::Profile *profile; /* 0x04 */
    bool caught;                /* 0x08: the net has it */
    Matrix place;               /* 0x10: where the net or the player holds it */
    bool moved;                 /* 0x50: place is new */

    DummyMonkeyPart(const monkey::Profile *profile) : profile(profile), caught(false), moved(false) {}
    virtual const monkey::Profile *getProfile() { return profile; }
    virtual s32 getMood() { return monkey::MOOD_CALM; }
    virtual f32 getSightDistance() { return 0.0f; }
    virtual f32 getSightAngle() { return 0.0f; }
    virtual void setHold(u128 name, const Matrix *matrix);
    virtual void threaten() {}
    virtual monkey::Parry *startParry(s32 gadget) { return 0; }
    virtual void hold() { caught = true; }
    virtual void capture(s32 way, const Matrix *place);
};

/* A model that belongs to its object: made and removed with it. */
struct OwnModel : monkey::Model {
    OwnModel(Entity *owner, u128 position, u128 direction, const simd::Octaword &model, const simd::Octaword &motion);
    ~OwnModel();
};

/* A handle that points to nothing at first. */
struct OwnHandle : EntityHandle {
    OwnHandle() { entity = 0; }
    ~OwnHandle() { EntityHandle_destruct(this); }
};

/*
 * A plush monkey (its models are called itm_sarunui). It sits there, jumps up when it is hit or when a Super Monkey calms monkeys
 * near it, and dances when the genie of the dancer is near: then its trigger is set, so a stage can wait for that. It floats on
 * water, or sits on another object. When the net catches it, it vanishes like a real one.
 */
struct DummyMonkeyEntity : Entity {
    u8 pad58[8];
    DummyMonkeyPart part;       /* 0x60: "monkey" */
    DummyMonkeyTrigger trigger; /* 0xC0: "Trigger": it dances */
    simd::Octaword carrier;     /* 0xE0: the name of the object on which it sits; empty for none */
    OwnHandle carrierHandle;    /* 0x100 */
    OwnModel model;             /* 0x110 */
    monkey::Hits hits;          /* 0x290 */
    bool hurt;                  /* 0x520: it was hit since the last update */
    f32 remaining;              /* 0x524: seconds left of the motion for that */
    f32 time;                   /* 0x528: seconds since it was caught */
    f32 floating;               /* 0x52C: seconds on the water */

    DummyMonkeyEntity(const simd::Octaword &name, u128 position, u128 direction, const simd::Octaword *carrier);
    virtual ~DummyMonkeyEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();

    s32 seesGenie();
    s32 followCarrier();
    void floatOnWater();
};                              /* 0x530 */

extern "C" DummyMonkeyEntity *DummyMonkeyEntity_create(const simd::Octaword &name, u128 position, u128 direction,
                                                       const simd::Octaword *carrier);

#endif
