#ifndef GAME_PLAYER_COSTUME_BASE_H
#define GAME_PLAYER_COSTUME_BASE_H

/*
 * What all costumes (morphs) of the player have in common.
 *
 * Two objects belong to each costume. The Costume is what is worn: the model, the weapon, the time that is left. The
 * CostumeAction is what the player does while wearing it: the root of the player's tree of actions, which looks once per frame
 * whether the player attacks, falls, takes off the costume and so on. The normal clothes are a costume like the others.
 *
 * docs/game/costumes.md tells the whole story. The name Costume is the original one, all others are ours.
 */

#include "game/gadgets/gadget.h"
#include "game/player/config.h"
/* name_compare.h and vectors.h both have a function sameName, with different results for the compiler. The costumes need the one
 * of name_compare.h: here it is sameNameAsWord. */
#define sameName sameNameAsWord
#include "name_compare.h"
#undef sameName

/* matching device: the last call stays a call, the compiler does not end the function with a jump to it. In the original the
 * vectors were objects of a class, and a function that had one of them on its stack could not end that way. */
#define KEEP_LAST_CALL() asm("")

/* More bits of PlayerBody::stageFlags. */
enum CostumeStageTrait {
    STAGE_HAS_COSTUMES = 0x02,      /* costumes can be used here, probably; without it their time does not run */
    STAGE_CHANGE_BACK = 0x04,       /* the player can take the costume off with a button */
    STAGE_NO_CLOCK = 0x100          /* the time of the costume does not run */
};

/* The gadgets of the clothes, by GadgetKind. A costume has one: its weapon. */
struct CostumeGadgets;
extern "C" void GadgetList_construct(CostumeGadgets *list, u32 length);
/* These choose one of the constructors of Costume (costume_change.cpp). */
struct ListIsInside {};
struct ListIsCalled {};             /* the one that calls GadgetList_construct */

struct CostumeGadgets {
    u32 count;
    Gadget **items;

    explicit CostumeGadgets(u32 length);
    CostumeGadgets() {}
    CostumeGadgets(u32 length, ListIsCalled) { GadgetList_construct(this, length); }
    void clear();                   /* deletes them all */
};

/* What is worn. */
struct Costume {
    PlayerBody *player;             /* 0x04 */
    CostumeGadgets gadgets;             /* 0x08 */
    u32 current;                    /* 0x10: index of the one in the hand, GADGET_NONE: nothing */
    s32 replaced;                   /* 0x14: gadget that a button gets when its own one went to another button (applyMenu) */
    f32 timeLeft;                   /* 0x18: seconds until the costume goes away */
    f32 timeHeld;                   /* 0x1C: seconds before timeLeft begins to fall */
    f32 changeWait;                 /* 0x20: seconds until the player can put on a costume again */
    f32 backWait;                   /* 0x24: seconds until the player may take the costume off with a button */
    f32 voiceWait;                  /* 0x28: seconds until the voice speaks its next line (PlayerEffects_sayCostumeLine); 0: not running */
    s32 refillUpdates;              /* 0x2C: updates until the next step of refillEnergy */

    Costume(PlayerBody *owner, u32 gadgetCount);
    Costume(PlayerBody *owner, u32 gadgetCount, ListIsInside) __attribute__((always_inline));
    Costume(PlayerBody *owner, u32 gadgetCount, ListIsCalled);
    virtual ~Costume();
    virtual void preDraw() {}       /* 0x08: before the player is drawn */
    virtual void interact() {}      /* 0x0C */
    virtual void update() {}        /* 0x10: once per frame */

    /* The four buttons for gadgets. What is on them is kept in the saved state of the player, not here. */
    void assignGadget(s32 button, s32 kind);
    s32 getAssignedGadget(s32 button);
    void setCurrentButton(s32 button);
    s32 getCurrentButton();

    void showWeapon(bool visible);
    s32 isWeaponVisible();
    void selectGadget(u32 index);

    /* The menu in which the player puts gadgets on buttons. */
    s32 isMenuOpen();
    void closeMenu();
    void applyMenu();

    /* These three are called for every costume; they call the virtual functions above and the weapon. */
    void preDrawAll();
    void interactAll();
    void updateAll();

    s32 mayChangeBack();
    s32 isQuickChange();

    /* Energy: 100 is the price of one change. It belongs to the player and stays when the clothes change. */
    s32 hasEnergy();
    void setEnergy(u8 atOnce, f32 amount);
    void addEnergy(f32 amount);
    void takeEnergy(s32 changes);
    void refillEnergy(s32 frames);

    void setTime(f32 seconds);
    static f32 getMaxTime();
    void showTime();
    void addTime(f32 seconds);

    void pickUpEnergy(s32 big);
    ModelHolder *loadModel(const simd::Octaword *name);
};                                  /* 0x30 */

/*
 * The root of the player's actions while a costume is worn (its name in the game: "Costume"). Every costume derives its own
 * one, which adds the attacks. The child is what the player does now: standing, jumping, one of the attacks, ...
 */
struct CostumeAction : PlayerState {
    Costume *costume;                               /* 0x2C: deleted together with this action */
    PlayerState *(CostumeAction::*step)();          /* 0x30: begin, then run */

    CostumeAction(PlayerBody *owner, Costume *worn);
    virtual ~CostumeAction();
    virtual void interact();
    virtual PlayerState *update() { return (this->*step)(); }
    virtual void onPutOn() {}                               /* 0x14: once at the start: takes the weapon into the hand */
    virtual PlayerState *chooseAttack() { return 0; }       /* 0x18: every frame: the attack that the player asks for, or 0 */
    /* 0x1C: another object hits the player. True: the costume has dealt with it, and `answer` is what Entity::onHit returns. */
    virtual s32 takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer) { return 0; }

    PlayerState *begin();
    PlayerState *run();
    void restoreLostGadgets();
    PlayerState *changeBackIfOver();
    PlayerState *react();
    PlayerState *checkFall();
    PlayerState *grabRope();
    void runOnRope();

    /* What others make the player do (they call PlayerInterface_setControlled to MainPlayerInterface_getCaught). */
    void stopForScene();
    s32 setHolding(u8 on, s32 x, s32 y);
    s32 setRiding(u8 on, s32 vehicle);
    void warpIn(f32 value);
    void clearStage();
    void slowDown(u8 on);
    void beginCatch(s32 entity, s32 how);
};                                                  /* 0x38 */

/* What the player wears. The player's own headers know only the part that the player needs of it (PlayerCostume). */
static inline Costume *costumeOf(PlayerBody *body) { return (Costume *)body->costume; }

extern "C" {
/* The state of the player that is saved (docs: life, energy, gadgets). */
extern f32 D_00649918;                      /* life: 20 for each biscuit */
extern f32 D_00649920;                      /* time of the costume that is left, for the display */
extern f32 D_00649924;                      /* energy */
extern f32 D_00649928;                      /* how much energy the player can carry */


/* Puts a costume on or, with COSTUME_NORMAL, takes it off, and returns the new root action. `effects`: with light and sound.
 * `seconds`: how long it lasts, 0: as long as the table says. */
CostumeAction *startCostume(PlayerBody *player, s32 kind, u8 effects, f32 seconds);

PlayerState *Dress_create(PlayerBody *player);       /* puts on the costume that is chosen */
PlayerState *DressFall_create(PlayerBody *player);   /* the end of that: the player comes down in the new costume */
PlayerState *Undress_create(PlayerBody *player);
s32 mayPutCostumeOn(PlayerBody *player);
/* The costume throws something that catches a monkey ("MonkeyBuster"). `motion`: of the throw, `after`: motion that follows, or 0. */
PlayerState *MonkeyBuster_create(Costume *costume, const char *motion, const char *after, s32 kind, f32 size);
s32 Costume_wantsToCatch(Costume *costume);

/* Each makes a costume with its root action. */
CostumeAction *ApeCostume_create(PlayerBody *player);
CostumeAction *KnightCostume_create(PlayerBody *player);
CostumeAction *KungfuCostume_create(PlayerBody *player);

/* From other files. */
void EffectHandle_remove(EffectNumber *);             /* ends an effect */
/* Starts an effect at a place and with a direction; size 1 is normal. Without a direction: effects_playScaled. */
EffectNumber *effects_playAlong(EffectNumber *result, const simd::Octaword *effect, Vector position, Vector size, u128 direction);
Gadget *Hands_create(PlayerBody *);            /* "hands": the gadget for costumes without a weapon */
/* The name of the player's model: which character in which costume. */
s32 playerFile_makePlayer(simd::Octaword *name, s32 costume, s32);
extern s64 D_006A2F28;                          /* number of the next hit */

void turnPlayerAside(PlayerBody *player, u128 direction, f32 part, f32 from, f32 to);
void turnPlayerByHeight(PlayerBody *player, u128 direction, f32 scale, f32 range, f32 from, f32 to);
}

#endif
