#ifndef GAME_GADGETS_RC_CAR_H
#define GAME_GADGETS_RC_CAR_H

/*
 * The RC Car: the remote control in the player's hand (RCCarRemote). The car itself is an object of the game world,
 * RCCarEntity (include/game/gadgets/rc_car_entity.h).
 *
 * To take the remote control into the hand is enough to start a car, and the right stick steers it. There is one car at a time:
 * R3 replaces it by a new one in front of the player. docs/game/gadgets/rc_car.md has the details.
 */

#include "game/gadgets/camera.h"
#include "game/gadgets/rc_car_entity.h"

/* The remote control in the player's hand. */
struct RCCarRemote : Gadget {
    RCCarEntity *car;               /* 0x80: the one that is in the world, or 0 */
    s32 updatesToStart;             /* 0x84: until another car can start; counts only while the gadget is in the hand */
    EffectHandle antennaEffect;     /* 0x88: "fx_pl_com_rcc_propo", at the antenna */
    EffectHandle waveEffect;        /* 0x8C: "fx_pl_com_rcc_wave", from the antenna to the car */
    u128 antenna;                   /* 0x90: its tip in the world */
    u128 toCar;                     /* 0xA0: the direction from there to the car */
    u128 waveSize;                  /* 0xB0: the farther the car the longer the wave, up to 4 */

    inline RCCarRemote(PlayerBody *owner) NOT_INLINED;
    inline virtual ~RCCarRemote();
    virtual void onSelect();
    virtual void onDeselect();
    virtual void attach();
    virtual void onUpdate();
    inline virtual void setModelVisible(bool visible);

    inline s32 startCar() NOT_INLINED;
};                                  /* 0xC0 */

/* What the car hits while it is driven. */
struct RCCarHit : SphereHit {
    RCCarEntity *car;               /* 0x30 */

    RCCarHit(RCCarEntity *owner, s64 serial, f32 damage, f32 seconds, const HitSphere *sphere)
        : SphereHit(owner, serial, damage, seconds, sphere), car(owner)
    {
    }
    virtual void onHit(s32 result);
};                                  /* 0x38 */

/* The normal state of the player, which asks the gadget in the hand for the next one. The class belongs to the area player. */
struct GadgetUser : PlayerState {
    u8 unknown_2C[0x0C];
    PlayerCostume *costume;         /* 0x38 */

    GadgetUser(PlayerBody *player);
};

/* An object with ground on it: an Entity, by the place of the function. matching device: a class of its own, because the caller
 * looks at the low byte of the answer and Entity::getMatrix returns a bool. */
struct MovingGround {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual s32 getMatrix(u128 name, Matrix *out);      /* 0x0C: for "drag" how it moves in this frame; 0 if it does not */
};

/* Shapes that a query has found. */
struct FoundShape {
    Entity *entity;
    s32 shape;
};

struct FoundShapes {
    FoundShape *items;
    s32 count;
} __attribute__((aligned(16)));

struct Random;
struct FileSlot;

extern "C" {
/* The remote control, or 0. */
extern RCCarRemote *theRCCarRemote;

RCCarRemote *RCCarRemote_create(PlayerBody *player);
PlayerState *rcCar_use(const PlayerState *state);
RCCarEntity *rcCar_getCar();
s32 rcCar_isCar(const Entity *entity);
void rcCar_setKind(s32 kind);

/* The player and the menus */
s32 pauseMenu_isOpen();                                    /* the pause menu is open, probably (pauseMenu_open opens it) */
extern FileSlot *rcCarDataBuffer;                            /* holds the files of the model of the car */
void StaticDataBuffer_load(FileSlot *, const simd::Octaword *name, u8 atOnce);

/* The world */
/* As LineHit_construct for a sphere: from, to, two filters, unused, radius. */
void LineHit_constructThick(LineHit *hit, u128 from, u128 to, s32, s32, u8, f32 radius);
void playerDebug_addLine(s32 color, u128 from, u128 to, u8); /* draws the line, for tests */
const Surface *getWallAttribute(s32 index);                /* what the ground is made of */
/* The shapes of other objects within a sphere, and the end of that list. */
void FoundObjects_constructInSphere(FoundShapes *found, u128 center, f32 radius, const Entity *ignored, s32 kinds);
void EntityHitList_destruct(FoundShapes *found);
/* Enters a sphere into the shapes that such queries find, for this frame. */
void collision_addSphere(s32 kinds, u128 center, f32 radius, Entity *owner, s32 shape);
void HitList_deleteOfAttacker(HitList *, Entity *source);          /* deletes the hits of an object */
void Entity_kill(Entity *);

/* Sounds and effects */
extern Random gameRandom;
f32 Random_nextFloat(Random *);                            /* 0 to 1 */
/* A sound at a place; all callers have the same numbers in the middle. */
s32 sound_playAt(const simd::Octaword &sound, u128 position, s32, s32, u8, s32, u8, f32 pitch);
}

/* The rest of this file is the functions that the original had inside the classes. */

inline RCCarRemote::RCCarRemote(PlayerBody *owner)
    : Gadget(gadget_getModelName("rcc_prop"), owner, GADGET_RC_CAR)
{
    /* matching device: the order of these three. */
    theRCCarRemote = this;
    updatesToStart = 0;
    car = 0;
}

/* The car goes with its remote control. */
inline RCCarRemote::~RCCarRemote()
{
    if (car) {
        car->destroy(false);
        car = 0;
    }
    EffectHandle_remove(&waveEffect);
    EffectHandle_remove(&antennaEffect);
    EffectHandle_remove(&waveEffect);
    theRCCarRemote = 0;
}

/* Puts a new car in front of the player, 4 units ahead and 8 up, or 5 units before the wall if there is one. The car that is
 * there is taken away. Returns false if the last start is less than 50 frames (of 60 per second) ago. */
inline s32 RCCarRemote::startCar()
{
    if (updatesToStart > 0)
        return false;
    if (car) {
        car->destroy(false);
        car = 0;
        EffectHandle_remove(&waveEffect);
    }

    PlayerBody *owner = player;
    Vector base = (Vector)placeOf(owner);
    u128 facing = (u128)owner->mover.facing;
    Vector from = add(base, (Vector)makeVecHighFirst(0.0f, 8.0f, 0.0f, 0.0f));
    Vector place = add(from, scale((Vector)facing, 4.0f));
    LineHit wall;
    LineHit_construct(&wall, (u128)from, (u128)place, 0, 0, 0);
    if (wall.found)
        place = subtract((Vector)wall.point, scale((Vector)facing, 5.0f));

    /* BreakableEntity_onTouch looks for this name. */
    static const Name32 CAR = {"rccar"};
    RCCarEntity *next = new RCCarEntity(this, NameCopy(CAR), (u128)place, facing);
    car = next;

    simd::Octaword effect = Octaword_fromText("fx_pl_com_rcc_appear");
    EffectNumber started;
    EffectNumber *result = &started;
    const simd::Octaword *effectName = &effect;
    Vector there = place;
    /* matching device: the three arguments are set in their order. */
    __asm__("" : "+r"(result), "+r"(effectName), "+r"(there));
    effects_playAt(result, effectName, (u128)there);
    PlayerEffects_playSound(&player->effects, "Mech_RadiYonku_Appear");
    updatesToStart = updatesOf(50.499996f);
    return true;
}

/* Shows or hides the model; called through the table when the gadget appears or disappears. */
inline void RCCarRemote::setModelVisible(bool visible)
{
    ModelNode_setShown(model, visible);
}

#endif
