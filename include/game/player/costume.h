#ifndef GAME_PLAYER_COSTUME_H
#define GAME_PLAYER_COSTUME_H

/*
 * What the player wears. Two objects belong to each costume: PlayerCostume has its model, its gadgets and its time, and
 * PlayerCostumeState (the state "Costume", which lies inside TopState) decides in each frame what the buttons do. The normal
 * clothes are a costume like the others; their classes are at the end. The other costumes are in files of their own.
 */

#include "game/player/gadget_kind.h"
#include "game/player/states.h"

struct Gadget;              /* gadget.h; the whole class is in include/game/gadgets/gadget.h */

/* An array on the heap: the gadgets by GadgetKind, 0 where there is none. */
struct GadgetList {
    u32 count;              /* 0x00 */
    Gadget **items;         /* 0x04 */

    Gadget *&operator[](u32 kind) { return items[kind]; }
};

struct PlayerCostume {
    PlayerBody *body;       /* 0x04 */
    GadgetList gadgets;     /* 0x08 */
    s32 gadget;             /* 0x10: GadgetKind of the one in his hand */
    s32 gadgetBefore;       /* 0x14: the quick select puts this one back on the button that had it */
    f32 timeLeft;           /* 0x18: seconds until he takes the costume off */
    f32 timeDelay;          /* 0x1C: before the time begins to run */
    f32 unknown_20;
    f32 changeWait;         /* 0x24: seconds until the costume can be changed again */
    f32 energyDelay;        /* 0x28 */
    s32 energyFrames;       /* 0x2C: until the energy for costumes grows by a step again (Costume_refillEnergy) */

    PlayerCostume(PlayerBody *body, u32 gadgetCount);
    virtual ~PlayerCostume();                                   /* 0x00, 0x04 */
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void virtual_10();
};                          /* 0x30 */

/* The state "Costume". Its first step waits for begin; from then on act is called in each frame. */
struct PlayerCostumeState : PlayerState {
    PlayerCostume *costume;                                     /* 0x2C: deleted with the state */
    PlayerState *(PlayerCostumeState::*step)();                 /* 0x30 */

    PlayerCostumeState(PlayerBody *body, PlayerCostume *costume);
    virtual ~PlayerCostumeState();                              /* 0x00, 0x04 */
    virtual void interact();                                    /* 0x0C: hurts him where the ground does */
    virtual PlayerState *update();                              /* 0x10: runs step */
    virtual void begin() = 0;                                   /* 0x14: once, when he has it on */
    virtual PlayerState *act() = 0;                             /* 0x18: in each frame; the next action, or 0 */
    /* 0x1C: another answer to a hit than 1; true if there is one. No costume has one. */
    virtual s32 answerHit(Entity *source, s32 shape, const Hit *hit, s32 *answer);
};

/* The one model of the normal clothes. An array, because other costumes have more of them. */
struct CostumeModels {
    PlayerModel *items[1];

    CostumeModels()
    {
        for (u32 i = 0; i < 1; ++i)
            items[i] = 0;
    }
    ~CostumeModels() throw();
};

/* The normal clothes ("nrm") with all gadgets, also those that he does not have yet. */
struct NormalCostume : PlayerCostume {
    CostumeModels models;                                       /* 0x30 */
    s32 lastButton;                                             /* 0x34: 0 to 3: the button that chose the gadget, -1: none yet */
    s32 unknown_38;

    NormalCostume(PlayerBody *body);
    virtual ~NormalCostume();
};

/* The state "Costume" for the normal clothes. */
struct NormalCostumeState : PlayerCostumeState {
    typedef PlayerState *(NormalCostumeState::*Act)();

    NormalCostume *clothes;                                     /* 0x38: the same as costume */
    Act *acts;                                                  /* 0x3C: by GadgetKind: what the right stick and the buttons do */

    NormalCostumeState(PlayerBody *body);
    virtual ~NormalCostumeState();
    virtual void begin();
    virtual PlayerState *act();

    /* matching device: through this, the address of the object for the call is calculated only once. */
    NormalCostumeState *self() { return this; }

    /* In the files of the gadgets. */
    PlayerState *actWithHands() asm("hands_createSwing");
    PlayerState *actWithClub() asm("club_createSwing");
    PlayerState *actWithNet() asm("net_createSwing");
    PlayerState *actWithRadar() asm("radar_createAction");
    PlayerState *actWithHoop() asm("hoop_createAction");
    PlayerState *actWithFlyer() asm("flyer_createAction");
    PlayerState *actWithSlingshot() asm("slingshot_createAction");
    PlayerState *actWithCar() asm("rcCar_use");
    PlayerState *actInWater() asm("waterNet_createAction");
};

extern "C" {
/* PlayerCostume (original file player/costume_change). A button is 0 to 3: circle, cross, square, triangle. */
s32 Costume_getAssignedGadget(PlayerCostume *costume, s32 button);                  /* the gadget on a button */
void Costume_assignGadget(PlayerCostume *costume, s32 button, s32 gadget);     /* puts one there */
s32 Costume_getCurrentButton(PlayerCostume *costume);                              /* the button that was pressed last */
void Costume_setCurrentButton(PlayerCostume *costume, s32 button);
void Costume_selectGadget(PlayerCostume *costume, u32 gadget);                 /* takes the gadget into the hand */
void Costume_refillEnergy(PlayerCostume *costume, s32 frames);                 /* the energy for the next costume grows with time */
bool Costume_isMenuOpen(PlayerCostume *costume);                             /* the quick select is open */
void Costume_closeMenu(PlayerCostume *costume);                             /* closes it */
void Costume_applyMenu(PlayerCostume *costume);                             /* closes it after another button was pressed */

void Costume_showWeapon(PlayerCostume *costume, bool on);                    /* shows or hides the gadget in his hand */
s32 mayPutCostumeOn(PlayerBody *body);            /* the button of the costumes was pressed and he may put one on */
PlayerState *Dress_create(PlayerBody *body);   /* he does that: "Dress" */

/* NormalCostume (normal.cpp) */
bool NormalCostume_chooseGadget(NormalCostume *self, bool mayOpen);
void NormalCostume_takeLastGadget(NormalCostume *self);
void NormalCostume_takeGadget(NormalCostume *self, u32 gadget);
void NormalCostume_takeChosenGadget(NormalCostume *self);
bool NormalCostume_loseGadget(NormalCostume *self, s32 gadget);
PlayerState *NormalCostumeState_create(PlayerBody *body);
}

#endif
