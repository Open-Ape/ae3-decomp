#ifndef GAME_MENUS_TRAVEL_H
#define GAME_MENUS_TRAVEL_H

/*
 * Questions that the whole game asks about its progress: which stage and which mode is this, how many monkeys are left to catch,
 * is it the second round. Beside them the few functions that change the progress: a password, the start of the second round or
 * of survival mode, the gift of all gadgets. The travel station and the menus are the main users. C++ only.
 *
 * The first part has nothing to do with that: where to aim at an object, and what an enemy can see. It may be an original file
 * of its own.
 *
 * The progress is kept in three tables of named values (parts.h) and in the state of the player:
 *   getGameValues()   saved with the game: "stage_progress", "secret_monkey_0"
 *   getGlobalValues()   until the console is switched off: "passwd_ape0", set by the title menu for an entered password
 *   getStageValues()   the present stage only: "game_mode"
 */

#include "game/menus/player_status.h"
#include "game/types.h"

struct Entity;
struct StageInfo;                   /* world_info.h */

/* ---- What an enemy sees ---------------------------------------------------------------------------------------------- */

/* A field of view: a piece of an upright cylinder in front of the eye, like a slice of cake. */
struct SightCone {
    f32 angle;                      /* 0x00: how wide it is open, radians; from 2 pi on it is the full circle */
    f32 cosine;                     /* 0x04: of half the angle; -1: all directions */
    f32 radius;                     /* 0x08: how far it reaches, measured without the height */
    f32 height;                     /* 0x0C: how far up and down from its middle */
    f32 middle;                     /* 0x10: height of the middle above the eye */
    u8 moreBlocks;                  /* 0x14: more kinds of things block the view (3 in place of 1 for LineHit_construct) */
    bool needsClearLine;            /* 0x15: nothing may stand between the eye and the target; the constructor sets it */
};

/* The same for all directions, with the eye in the middle. */
struct SightCylinder {
    f32 radius;                     /* 0x00 */
    f32 height;                     /* 0x04: up and down from the eye */
    bool needsClearLine;            /* 0x08 */
};

/* ---- The state of the player ----------------------------------------------------------------------------------------- */

enum { MGS_MONKEY_1 = 525, MGS_MONKEY_2 = 526 };    /* caught as well with the password for "mgs_theater" */

/* ---- The mode of the present stage ----------------------------------------------------------------------------------- */

/* The value "game_mode". It is set when a stage begins (playStatus_beginStage). */
enum GameMode {
    GAME_STORY = 0,
    GAME_TUTORIAL_BEFORE_STAGE = 1, /* for a new gadget or costume; the chosen stage follows */
    GAME_TUTORIAL = 2,              /* the travel station follows */
    GAME_TIME_ATTACK = 3,
    GAME_FREE_PLAY = 4              /* a stage for which the state of the game is put aside and restored afterwards */
};

extern "C" {

/*
 * The place to aim at: of the points "target0", "target1", ... of an object (up to "target5") the one nearest to `from`. An object
 * without such points is aimed at 10 above its position.
 */
u128 entity_getNearestTargetPoint(Entity *self, u128 from);

/* moreBlocks is stored as a byte. Two identical functions, as GCC makes them for a constructor. */
void SightCone_construct_base(SightCone *self, s32 moreBlocks, f32 angle, f32 radius, f32 height, f32 middle);
void SightCone_construct(SightCone *self, s32 moreBlocks, f32 angle, f32 radius, f32 height, f32 middle);
bool SightCone_canSee(const SightCone *self, u128 eye, u128 view, u128 target, bool *isInside);
s32 SightCone_canSeeAndDraw(const SightCone *self, u128 eye, u128 view, u128 target, u8 draw, u8 drawMode);
void SightCylinder_construct_base(SightCylinder *self, f32 radius, f32 height);
void SightCylinder_construct(SightCylinder *self, f32 radius, f32 height);
bool SightCylinder_canSee(const SightCylinder *self, u128 eye, u128 view, u128 target, bool *isInside);
s32 SightCylinder_canSeeAndDraw(const SightCylinder *self, u128 eye, u128 view, u128 target, u8 draw, u8 drawMode);

/* How many monkeys are left to catch in a stage: up to its norma while the story is there, otherwise all. */
s32 stage_countMonkeysToCatch(const StageInfo *stage);
s32 stage_countMonkeysToCatchByName(const simd::Octaword *stage);
s32 presentStage_countMonkeysToCatch();

s32 gameProgress_hasEmptyStage();
s32 gameMode_get();                     /* GameMode */
bool presentStage_isTravelStation();
s32 gameMode_isTutorial();
s32 gameMode_isTutorialBeforeStage();
bool gameMode_isKnightTutorialStart();
s32 gameMode_isTimeAttack();
s32 gameMode_isFreePlay();
s32 gameProgress_isSecondRound();
bool gameProgress_isSurvival();
s32 player_isGirlInStory();
s32 player_hasAnyCostume();
bool presentStage_isTomoOrSpaceInStory();
s32 presentStage_isCleared();

void passwords_applyToGame();
void player_giveClub();
void gameProgress_beginSecondRound();
void gameProgress_beginSurvival();
bool gameProgress_isAt(const char *stage);
s32 gameProgress_hasCaughtAllMonkeys();
s32 shop_hasVisitedAllParts();
void player_giveAllGear();
void gameProgress_catchAllMonkeys();
void gameProgress_unlockSecretMonkeys();

}

#endif
