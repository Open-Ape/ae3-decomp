#ifndef GAME_GAME_STATUS_MARSHALER_H
#define GAME_GAME_STATUS_MARSHALER_H

/*
 * The state of the player: a packed copy of it that can be handed over and applied, the state for a stage, the way back to the
 * place where a game was saved, and the recorded demos of the game (PlayDemo). C++ only.
 */

#include "game/types.h"

/* ---- A packed state -------------------------------------------------------------------------------------------------- */

/*
 * The state of the game as a saved game has it: gzip of the state of the player (PlayerStatus_write) and, right behind it, of the
 * table of named values getGameValues(). The menu of the memory card makes one when a game was loaded, and leaves it in
 * memoryCard_loadedGame; savedGame_continue applies and deletes it. The name is from the text "void StatusMarshaler::apply()".
 */
struct StatusMarshaler {
    u8 *data;                       /* 0x00: a copy of its own */
    s32 size;                       /* 0x04 */

    StatusMarshaler(const void *from, s32 size);
    ~StatusMarshaler();
    void apply();                   /* replaces the running state and all named values */
};

/* ---- A sound that is not repeated too fast --------------------------------------------------------------------------- */

/*
 * Plays a sound of the menu at once if no other was played here in the last 8 frames. A sound that comes too early waits until
 * they are over; if several come, only the first of them is kept.
 */
struct SoundLimiter {
    enum { PAUSE = 8 };             /* frames */

    simd::Octaword waiting;         /* 0x00: the name of the sound that waits, or empty */
    s32 frames;                     /* 0x20: until the next one may be played */

    SoundLimiter();
};

/* ---- Recorded demos -------------------------------------------------------------------------------------------------- */

/*
 * What the makers used to record six short demos of the player on a personal computer: capture/playdemo/demo1.rec to demo6.rec,
 * and a picture of each frame while one is played. Nothing in the finished game starts one. The Japanese version does not have
 * it.
 *
 *   demo   stage          who       form
 *   1      ciscocity_d    the boy   knight
 *   2      western_e      the boy   cowboy
 *   3      plane_a        the boy   ninja
 *   4      heaven_a       the girl  knight
 *   5      castle_d       the girl  knight
 *   6      arabian_e      the girl  magician
 */
struct PlayDemo {
    enum Mode {
        RECORD,                     /* writes what the player presses */
        PLAY,
        PLAY_UNSEEN,                /* the same without drawing the models */
        PLAY_AND_CAPTURE            /* the same with a picture of each frame, for at most two minutes */
    };

    enum { DEMOS = 6, CAPTURED_FRAMES = 2 * 60 * 60 };

    s32 mode;                       /* 0x00 */
    s32 demo;                       /* 0x04: 0 to 5, or -1 if none runs */
    char path[0x40];                /* 0x08 */
    s32 frame;                      /* 0x48: number of the next picture */
};

extern "C" {
/* Gives the player the gadgets and forms of a stage ("castle") and notes it as the progress. */
void status_prepareForStage(const simd::Octaword &stage);
/* A new game that begins at the last stage, "specter1". Nobody calls it. */
void status_prepareForLastStage();
/* Counts monkeys of the present stage as caught until one is left to catch. Nobody calls it. */
void status_catchAllButOne();

void SoundLimiter_play(SoundLimiter *self, const simd::Octaword *sound);
void SoundLimiter_update(SoundLimiter *self);   /* every frame */

/*
 * Plays what a ground sounds like at a place: the sound "COM2_<who>_<event>_<ground>", as "COM2_PC_Landing_..." for the player
 * and "COM2_Saru_FootStep_..." for a monkey; without `who` it is "COM2_<event>_<ground>".
 */
struct Surface;
void surface_playSound(s128 place, const Surface *surface, const char *who, const char *event);

/*
 * The scene that goes on where the state of the game says: after "continue" in the title, and as the next scene after a game was
 * loaded. Takes the loaded game over first, if there is one.
 */
void *savedGame_continue();

#ifndef VERSION_SCPS_15096
s32 playDemo_isRunning();
simd::Octaword playDemo_stage();                /* its stage; only while one is running */
void playDemo_record(s32 demo);
void playDemo_play(s32 demo);
void playDemo_playUnseen(s32 demo);
void playDemo_playAndCapture(s32 demo);
void playDemo_captureFrame();                   /* every frame */
void playDemo_end();
#endif
}

#endif
