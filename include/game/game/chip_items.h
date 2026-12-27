#ifndef GAME_GAME_CHIP_ITEMS_H
#define GAME_GAME_CHIP_ITEMS_H

/*
 * The small items that lie in a stage and are taken by touching them: chips, biscuits, one more life, energy for a change of
 * clothes. One object looks after all of them, ChipItemManagerEntity; there is one in each area, with room for 64 items.
 *
 * Items come from the placeholders of the stage (ChipPlacer) and stay until somebody takes them, or they are dropped by enemies
 * and boxes (chipItems_drop): those fly a little, and vanish after 7 seconds.
 *
 * Combos: who takes five chips with less than two seconds between them turns all chips of the area into better ones (1 becomes 5,
 * 5 becomes 10), and with ten chips once more. The same goes for small energy with five.
 */

#include "game/entity.h"
#include "game/game/chip_helpers.h"

#ifdef __cplusplus

/* Turns the material of a model bright for some frames (class in the area models, 0x002464B0 to 0x00246604). */
struct ModelShine {
    u8 unknown_00[0x20];
    const struct ShineKey *keys;    /* 0x20: 0 while nothing shines */
    u8 unknown_24[0x38 - 0x24];
    struct ItemModel *model;        /* 0x38 */
};                                  /* 0x3C */

/* What the genie of the magician does with an item. */
enum ChipShaking {
    SHAKING_NONE = 0,
    SHAKING_JUMPS = 1,
    SHAKING_DONE = 2                /* it has become a better kind already */
};

struct ChipItem {
    simd::Octaword takenKey;        /* 0x00: a value of the area that becomes 1 when the item is taken; or empty */
    bool used;                      /* 0x20 */
    void *group;                    /* 0x24: the models of the area, where its model is entered */
    s32 dropper;                    /* 0x28: who has dropped it; nobody reads it here */
    s32 kind;                       /* 0x2C: ChipKind */
    s32 firstKind;                  /* 0x30: the one that it had before the combo */
    ItemModel *model;               /* 0x34: 0 for pellets, which have none */
    s32 cell;                       /* 0x38: the part of the area in which it is; 0: nobody is near, and it sleeps */
    u8 cellSearch[0x14];            /* 0x3C */
    ModelShine shine;               /* 0x50 */
    s32 unknown_8C;
    s32 delay;                      /* 0x90: frames until it begins to do something: 0 to 8 by chance */
    s32 life;                       /* 0x94: counts down from 12, nobody reads it */
    s32 vanishFrames;               /* 0x98: more than 0: it was taken, flies up and becomes smaller for so many frames */
    s32 unknown_9C;
    simd::Vector position;          /* 0xA0 */
    simd::Vector velocity;          /* 0xB0: units in each frame */
    simd::Vector up;                /* 0xC0: the axis around which it turns */
    f32 turn;                       /* 0xD0: how far it has turned: 0 to 1 */
    f32 turnSpeed;                  /* 0xD4: turns in a second */
    f32 height;                     /* 0xD8: of its middle above the ground */
    bool hasShadowPlace;            /* 0xDC: there is ground under it */
    bool shadowSearched;            /* 0xDD */
    u128 shadowPlace[4];            /* 0xE0: a matrix */
    f32 shadowSize;                 /* 0x120 */
    f32 shadowOpacity;              /* 0x124 */
    u8 unknown_128;
    bool flies;                     /* 0x129 */
    u8 unknown_12A;                 /* only set to 0 */
    bool dropped;                   /* 0x12B: it vanishes after a time */
    bool visible;                   /* 0x12C: in the picture and not too far away */
    bool animates;                  /* 0x12D: it jumps or turns faster because another one was taken */
    s32 animationFrame;             /* 0x130: of the jump of a chip */
    f32 animationTime;              /* 0x134: seconds of the faster turning of energy */
    u8 unknown_138[8];
    simd::Vector scale;             /* 0x140 */
    f32 extraTurnSpeed;             /* 0x150 */
    f32 untouchable;                /* 0x154: seconds until it can be taken */
    f32 timeLeft;                   /* 0x158: seconds until a dropped one vanishes; 7 at first */
    f32 radius;                     /* 0x15C: 5 units: how near somebody has to come */
    f32 opacity;                    /* 0x160: less in the distance; it is used as a size */
    f32 shade;                      /* 0x164 */
    s32 ticks;                      /* 0x168: frames, with a start by chance, for blinking and shining */
    f32 comboTime;                  /* 0x16C: seconds until it becomes its first kind again */
    ChipShaking shaking;            /* 0x170 */
    f32 jump;                       /* 0x174: how high it is at the moment */
    f32 jumpSpeed, gravity;         /* 0x178: units in a second, and the change of it */
};                                  /* 0x180 */

/* Plays one sound at most every 8 frames; one more can wait. The class is in the area menus (0x00237D48). */
struct SoundQueue {
    simd::Octaword waiting;
    s32 frames;

    SoundQueue();
};

/* What a sign shows. */
enum ChipSignKind {
    SIGN_NONE = 0,
    SIGN_CHIP_5 = CHIP_5,           /* a mark and the number 5 */
    SIGN_CHIP_10 = CHIP_10,
    SIGN_ENERGY_FULL = 4,           /* the lower word of the picture ui_cs_header: small energy while there is more than the limit */
    SIGN_ENERGY = 5                 /* the upper word */
};

/* A number or a word that floats up and away where an item was taken. */
struct ChipSign {
    simd::Vector position;          /* 0x00: in the world */
    s32 framesLeft;                 /* 0x10: of 64 */
    s32 kind;                       /* 0x14: ChipSignKind; SIGN_NONE: free */
    f32 moveX, moveY;               /* 0x18: pixels, towards the corner of the screen */
    f32 opacity;                    /* 0x20 */

    ChipSign() : kind(SIGN_NONE) {}
};                                  /* 0x30 */

enum { CHIP_SIGN_COUNT = 16 };

/* The signs lie behind the items in the same object; the part in front of them is not used. */
struct ChipSigns {
    u8 unknown_000[0x1C4];
    s32 last;                       /* 0x1C4: number of the newest one, counted on without end */
    u8 unknown_1C8[8];
    ChipSign signs[CHIP_SIGN_COUNT];    /* 0x1D0 */

    ChipSigns() throw();
};

struct ChipItemManagerEntity : Entity {
    enum { CHIPS = 64 };

    s32 chipCombo;                  /* 0x58: 0, 1 after five chips, 2 after ten */
    f32 chipComboTime;              /* 0x5C: seconds until it ends: 2 after each chip */
    s32 chipCount;                  /* 0x60: chips since it began */
    s32 energyCombo;                /* 0x64: the same for energy: 0 or 1 */
    f32 energyComboTime;            /* 0x68 */
    s32 energyCount;                /* 0x6C */
    void *group;                    /* 0x70: the models of the area */
    ChipItem *chips;                /* 0x74: room for CHIPS items */
    s16 *used;                      /* 0x78: numbers of those that are there */
    s32 usedCount;                  /* 0x7C */
    SoundQueue sounds;              /* 0x80 */
    ChipSigns signs;                /* 0xB0 */

    ChipItemManagerEntity();
    virtual ~ChipItemManagerEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                                  /* 0x580 */

/* How dropped items fly. */
enum ChipDrop {
    DROP_AROUND = 0,                /* up and to some side, more or less in the direction */
    DROP_STRAIGHT = 1               /* exactly with the direction as velocity */
};

extern "C" {
extern ChipItemManagerEntity *chipItemManager;

void createChipItemManager();                           /* by the area, before its objects */
void chipItems_placeItems(void *placeholders);          /* the items of the stage */
void chipItems_placeGenerated(void *placeholders);      /* those that come later, after a boss fight */
void chipItems_removeAll();

/* "chip1" to "energy_full" */
s32 chipKind_fromText(const simd::Octaword *text);
/* Drops count items of one kind (ChipKind). untouchable: seconds until they can be taken. Nothing more comes when 32 lie there already. */
void chipItems_drop(s32 how, u128 position, u128 direction, s32 kind, s32 count, s32 dropper, f32 untouchable);
void chipItems_put(u128 position, s32 kind);            /* one that stays; nobody calls it */
/* An item by its number, as the shape of a touch gives it. */
s32 chipItems_getKind(Entity *manager, u32 number);
u128 chipItems_getPosition(u32 number);
void chipItems_playSound(const char *sound);            /* one at most every 8 frames */
/* The time of the dropped items stands still, for example while the script of a boss runs. */
void chipItems_setTimeRuns(s32 runs);
}

#endif

#endif
