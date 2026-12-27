#ifndef GAME_SCRIPTS_STAGE_COMMANDS_H
#define GAME_SCRIPTS_STAGE_COMMANDS_H

#include "game/types.h"

/*
 * Commands for the stage that runs: "the player is dead", "go to another area", "pause for a demo". Any object of the stage
 * may give one. There is only one place for a command, so the last one of a frame counts. The states of the stage
 * (stage_commands.cpp) read it in the next update and clear it.
 *
 * The names of the commands are the original ones: they are texts in the executable.
 */

/* Something that takes the stage over for a time: a demo, a screen, a talk. The stage calls start once and then update in each
 * frame as long as that returns true. */
struct StageEvent {
    virtual ~StageEvent() {}
    virtual void start() = 0;
    virtual s32 update() = 0;

    /* matching device: only the lowest byte of the answer is used, although it comes as a number. */
    u8 goesOn() { return update(); }
};

/* How the player died. */
enum PlayerDeath {
    DEATH_NO_ENERGY = 0,
    DEATH_LOST = 1,         /* he fell out of the stage: it costs one biscuit and the picture turns black at once */
    DEATH_IN_LIGHT = 2      /* the picture turns white within 15 seconds; only Snake's game gives it */
};

/* What came of throwing the net over a monkey. */
enum CatchResult {
    CATCH_FAILED = 0,
    CATCH_MONKEY = 1,
    CATCH_LAST = 2          /* the stage ends without the player's pose */
};

struct StageCommand {
    simd::Octaword name;        /* "changeArea"; empty: no command */
    simd::Octaword area;        /* 0x20: changeArea: where to */
    simd::Octaword place;       /* 0x40: changeArea: the point where the player appears */
    simd::Octaword monkey;      /* 0x60: openMonkeyCamera */
    simd::Octaword stage;       /* 0x80: enterNorma, enterTutorial */
    s32 mode;                   /* 0xA0: enterNorma, enterTutorial: "game_mode" of the new stage */
    StageEvent *event;          /* 0xA4: beginModelEvent */
    s32 result;                 /* 0xA8: endGetyou: CatchResult */
    s32 death;                  /* 0xAC: killPlayer: PlayerDeath */
    simd::Octaword screen;      /* 0xB0: breakGame: what comes instead of the stage: "fortune", "cinema", "restart" */

    /* matching device: without the attribute the compiler would expand it in every function that makes the command. */
    StageCommand() __attribute__((noinline));
    static StageCommand &current();
};

struct StageState;
struct StageStates;
struct FieldLink;

extern "C" {
/* Starts the states of a stage. start: 0: the player goes on in another area, 1: the stage begins, 2: it begins with a talk
 * and without the demo of the stage. */
void stage_begin(FieldLink *field, const simd::Octaword &area, s32 start);
void stage_end();
StageStates *stage_getStates();
/* The name of the present area: "s01a", "travel_a". */
const simd::Octaword *stage_getAreaName();
/* Whether it is an area of Snake's game (its name begins with "mgs" or "test_mgs_"). */
u8 stage_isSnakeGame();

/* The event takes over until it is done. */
void stageCommand_beginModelEvent(StageEvent *event);
void stageCommand_openMonkeyCamera(const simd::Octaword &monkey);
void stageCommand_closeMonkeyCamera();
/* The player puts a costume on. */
void stageCommand_beginDress();
void stageCommand_cancelDress();
/* The net is over a monkey ("Getyou" is the original word for the catch). */
void stageCommand_beginGetyou();
void stageCommand_endGetyou(s32 result);
void stageCommand_killPlayer(s32 death);
void stageCommand_changeArea(const simd::Octaword &area, const simd::Octaword &place);
void stageCommand_enterNorma(const simd::Octaword &stage, s32 mode);
void stageCommand_enterTutorial(const simd::Octaword &stage, s32 mode);
/* The stage is won: with the player's pose, or "clearStageDirect" without it. */
void stageCommand_clearStage(bool withPose);
void stageCommand_quitStage();
void stageCommand_restartStage();
/* Leaves the stage for a screen: "gallery_...", "fortune", "cinema", "title", "mpegdemo_...", "strdemo_...". */
void stageCommand_breakGame(const simd::Octaword &screen);
void stageCommand_restartGame();
/* For tests: goes through all areas of all stages, 120 frames each. Nothing calls it. */
void stageTour_begin();
}

#endif
