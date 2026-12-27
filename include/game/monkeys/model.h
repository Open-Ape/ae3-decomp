#ifndef GAME_MONKEYS_MODEL_H
#define GAME_MONKEYS_MODEL_H

#include "game/monkeys/profile.h"

namespace monkey {

/* The model of an object, as far as the monkeys use it (its class belongs to the area models; 0x180 bytes). */
struct Model {
    u8 pad00[0x40];
    simd::Vector position;          /* 0x40: between the feet */
    simd::Vector direction;         /* 0x50: where it looks, of length 1 */
    u8 pad60[0x80 - 0x60];
    simd::Vector scale;             /* 0x80 */
    u8 pad90[0x9C - 0x90];
    f32 unknown_9C;
    u8 unknown_A0;
    bool unknown_A1;                /* set for a monkey that the player holds up */
    bool unknown_A2;
    u8 unknown_A3;
    s32 unknown_A4;                 /* a mask */
    u8 padA8[0xAC - 0xA8];
    bool unknown_AC;                /* cleared for a monkey that the player holds up */
    bool unknown_AD;
    u8 padAE[0xB0 - 0xAE];
    f32 unknown_B0;                 /* 0xB0: probably the radius of its shadow */
    u8 padB4[0xF8 - 0xB4];
    f32 rate;                       /* 0xF8: speed of the motion that plays, 1 = as it was made */
    s32 motion;                     /* 0xFC: its number, -1 for none */
    f32 time;                       /* 0x100: how much of it has been played, in seconds at rate 1 */
    u8 pad104[0x11D - 0x104];
    bool unknown_11D;               /* 0x11D: set while a monkey lies on the ground: its motion waits */
    u8 pad11E[0x180 - 0x11E];
};

struct BodyParts;
struct Turn;
struct FootSteps;
struct Senses;
struct EventList;
struct Event;
struct Gadget;

/* The letters in the column options of monkeyprofile.exdb, in the order of D_00706248. */
enum BodyOption {
    OPTION_PICKS_UP = 0x01,     /* "hirou" (pick up): takes a gadget that the player has lost */
    OPTION_THROWS_NEAR = 0x02,  /* "chikai" (near): throws it 50 far instead of 100 */
    OPTION_THROWS_FAR = 0x04,   /* "tooi" (far): 160 */
    OPTION_CHARMED = 0x08,      /* "miryoku" (charm): falls for the girl among the two players */
    OPTION_HARD = 0x10,         /* "katai" (hard): hits have no effect */
    OPTION_LOW = 0x20,          /* "hikui" (low) */
    OPTION_ESCAPES = 0x40       /* "nigeru" (run away) */
};

/* How a monkey feels. The lamp on its helmet shows it. */
enum Mood {
    MOOD_CALM = 0,      /* blue: it has not noticed anything */
    MOOD_ALERT = 1,     /* yellow: it is suspicious and looks round */
    MOOD_AFRAID = 2     /* red: it runs from the player, or is mad at them */
};

/* Where it is. */
enum Place {
    PLACE_LAND = 0,
    PLACE_WATER = 1
};

/*
 * The body of a monkey: its model, what it sees and how much it still bears. The processes that decide what it does work with
 * this; the entity only keeps both. A hit lowers stamina and mentality by its power. Both come back with time.
 */
struct Body {
    BodyParts *parts;           /* 0x00: what only model.cpp uses: turned joints, the lamp, effects */
    Entity *entity;             /* 0x04 */
    const Profile *profile;     /* 0x08 */
    s32 options;                /* 0x0C: BodyOption */
    const MotionConfig *motions; /* 0x10 */
    Model *model;               /* 0x14 */
    Turn *turn;                 /* 0x18: turns head and chest to what it looks at */
    FootSteps *steps;           /* 0x1C */
    Senses *senses;             /* 0x20 */
    EventList *events;          /* 0x24: what it can do from time to time */
    void *mesh;                 /* 0x28: the surface that monkeys can walk on */
    s32 unknown_2C;             /* 0x2C: what navRanges holds for its name; the search for a way gets it */
    u16 **triangle;             /* 0x30: the triangle of the mesh on which it stands, 0 beside the mesh */
    Gadget *gadget;             /* 0x34: the net or the club of the player, if it has picked it up */
    s32 mood;                   /* 0x38: Mood */
    bool gone;                  /* 0x3C: the entity is removed in the next preDraw */
    s32 place;                  /* 0x40: Place */
    f32 stamina;                /* 0x44: at 0 it is stunned */
    f32 mentality;              /* 0x48: at 0 it goes mad */
    f32 madness;                /* 0x4C: more than 0 while it is mad */
    bool threatened;            /* 0x50: the player strikes at it in this frame */
    bool unknown_51;            /* 0x51: cleared in each preDraw */
    bool attacks;               /* 0x52: it uses its weapon */
    simd::Vector velocity;      /* 0x60: units per second */
    f32 unknown_70;

    Body(Entity *entity, simd::Vector position, simd::Vector direction, const Profile *profile, const MotionConfig *motions,
         void *mesh);
    ~Body();
};                              /* 0x80 */

extern "C" {
void monkeyBody_construct(Body *self, Entity *entity, simd::Vector position, simd::Vector direction, const Profile *profile,
                          const MotionConfig *motions, void *mesh);
void monkeyBody_destruct(Body *self);
/* For Entity::preDraw, interact and update; update is done in two parts, the processes run between them. */
void monkeyBody_preDraw(Body *self);
void monkeyBody_interact(Body *self);
void monkeyBody_beginUpdate(Body *self);
void monkeyBody_update(Body *self);
/* Another object holds the monkey: from now on processes find this matrix under this name (16 bytes, "getyou"). */
void monkeyBody_setHold(Body *self, u128 name, const Matrix *matrix);
bool monkeyBody_getHold(Body *self, u128 name, Matrix *out);
/* Makes it stay mad for longer: by the power of the hit, up to three times the column madness. */
f32 monkeyBody_addMadness(Body *self, f32 power);
void monkeyBody_endMadness(Body *self);
/* Mentality as at the start. */
void monkeyBody_resetMentality(Body *self);
void monkeyBody_setMood(Body *self, s32 mood);
/* Something from the list of its table that it can do now, or 0 (attack.cpp). */
Event *monkeyBody_getEvent(Body *self);
/* The lamp on the helmet goes out: its effect ends. */
void monkeyBody_endLamp(Body *self);
/* It carries a gadget and stands where it can throw it: on the mesh and not in water. */
s32 monkeyBody_canThrowGadget(Body *self);
/* Throws the gadget that it carries, forwards or in a direction; it lands near another object that can take it, if one is there. */
void monkeyBody_throwGadget(Body *self);
void monkeyBody_throwGadgetTo(Body *self, u128 direction);
/* On land and faster than nine tenths of run_vel. */
s32 monkeyBody_runsFast(Body *body);
/* On land, and it sees the genie dancer dance, or a monkey that is the player. */
s32 monkeyBody_seesDance(Body *body);
s32 monkeyBody_seesFriend(Body *body);
/* How fast it moves next, in units per second, and the motion for that. */
f32 monkeyBody_getSpeed(Body *body, bool runs);
const simd::Octaword *monkeyBody_getMoveMotion(Body *body, bool runs);
bool monkeyBody_isMoving(Body *body);
void monkeyBody_noticeHit(Body *body, const Hit *hit);
/* An exclamation mark or a question mark at the lamp, with a sound. */
void monkeyBody_showExclamation(Body *body);
void monkeyBody_showQuestion(Body *body);
s32 monkeyBody_canShoot(Body *body);
s32 monkeyWeapon_isInHand(const simd::Octaword &mark);
s32 monkey_isWater(u128 place);
f32 monkey_getWaterHeight(u128 place);
u128 monkey_scatter(u128 direction, f32 angle);
void monkey_playHurtSounds(u128 position);
void monkey_createGenerator(const simd::Octaword &first, const simd::Octaword &second, const simd::Octaword &third);
/* Looks up the triangle on which it stands. A triangle that is known already is taken if the monkey is really on it. */
u16 **monkeyBody_findTriangle(Body *self, u16 **known);
}

}

#endif
