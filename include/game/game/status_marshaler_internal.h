#ifndef GAME_GAME_STATUS_MARSHALER_INTERNAL_H
#define GAME_GAME_STATUS_MARSHALER_INTERNAL_H

/*
 * What src/game/game/status_marshaler.cpp and the small file in src/game/game/status_marshaler/ share: the state of the player
 * and the functions of other original files.
 */
#include "game/game/status_marshaler.h"
#include "game/menus/player_status.h"
#include "name_compare.h"

/* A name that is known when the game is compiled. */
union Name32 {
    char text[32];
    simd::Octaword name;
};

/* A monkey in the list of a stage. */
struct StageMonkey {
    s32 number;                     /* in PlayerStatus::caught */
    s32 unknown_04;
};

struct StageMonkeys {
    StageMonkey *monkeys;
    s32 count;

    ~StageMonkeys() { delete[] monkeys; }
};

struct AreaInfo {
    u8 pad00[0x68];
    s32 monkeys;                    /* 0x68: what StageMonkeyList_construct makes the list from */
};

struct StageInfo {
    u8 pad00[0x20];
    simd::Octaword *scene;          /* 0x20: the name of the scene before the stage */
};

/* A kind of ground. */
struct Surface {
    u8 pad00[0xE0];
    simd::Octaword sound;           /* 0xE0: the last part of the names of its sounds; empty: it has none */
};

struct NamedValues;                 /* game/menus/parts.h */

/* What a player owns when a stage begins: everything up to these two. */
struct StageStatus {
    const char *stage;              /* null at the end; that line counts for every other stage */
    s32 lastGadget, lastForm;
};

extern "C" {
extern const StageStatus status_stages[];
extern PlayerStatus playerStatus;
extern char surface_soundName[];        /* "COM2_", and room for the rest */

s32 strcmp(const char *, const char *);
void *memcpy(void *, const void *, u32);
int snprintf(char *, u32, const char *, ...);
void _ZdlPv(void *);

/* the state of the game and its named values */
void PlayerStatus_reset(PlayerStatus *);                     /* clears it */
s32 PlayerStatus_read(PlayerStatus *, const u8 *from);      /* reads it; returns the number of bytes */
NamedValues *getGameValues();                           /* the table that is saved */
NamedValues *getGlobalValues();                           /* the table that lasts until the console is switched off */
void Variables_clear(NamedValues *);                      /* clears the table */
s32 Variables_read(NamedValues *, const u8 *from);
s32 Variables_getNumber(NamedValues *, const simd::Octaword &);
void Variables_setNumber(NamedValues *, const simd::Octaword &, s32);
void Variables_getText(simd::Octaword *result, NamedValues *, const simd::Octaword &);
void Variables_setText(NamedValues *, const simd::Octaword &, const simd::Octaword &);
void Octaword_fromText(simd::Octaword *, const char *);
void playStatus_resetGame();                                   /* a new game; the settings of the player stay */
void player_giveAllGear();                                   /* all gadgets and forms */
void gameProgress_beginSurvival();                                   /* the state for a new game in survival mode */
void passwords_applyToGame();                                   /* gives the game what the entered passwords stand for */
void screen_readShape();                                   /* wide screen as it is set */
void genieSongs_select(s32);
void playerVoice_useBoy();                                   /* loads the sounds of the boy */
void playerVoice_useGirl();                                   /* and of the girl */
void fontFiles_onPlayModeChosen(s32 character);

/* memory with a name and the function that wants it; gzip */
void *MemoryManager_allocate(s32 size, const char *name, const char *function);
void MemoryManager_free(void *);
void gzinf_unpack(const void *packed, s32 size, u8 *to, s32 room);

/* stages, scenes, monkeys */
s32 stage_getAreaName() throw();                            /* the name of the present stage */
AreaInfo *findArea(s32 stage) throw();
void StageMonkeyList_construct(StageMonkeys *result, s32) throw();
s32 presentStage_countMonkeysToCatch() throw();                            /* how many monkeys are left to catch */
StatusMarshaler *memoryCard_takeLoadedGame();           /* null if none was loaded */
StageInfo *findStage(const simd::Octaword *stage);
s32 stage_countCaughtMonkeys(const simd::Octaword &stage, s32);    /* how many monkeys were caught there */
void *MpegDemoScene_create(const simd::Octaword &name, s32, s32);  /* the scene that plays a film */
void *createStageStartScene(simd::Octaword *name, s32);         /* the scene of a stage of the survival mode */
void *createStageScene(simd::Octaword *name, s32);         /* the scene of a stage */

/* time and sounds */
s64 GetTimerSystemTime();
void TimerBusClock2USec(s64, s32 *seconds, s32 *micros);
void sound_play(const simd::Octaword *sound);
s32 sound_playAt(const simd::Octaword *sound, s128 place, s32, s32, u8, s32, u8, f32 volume);
}

static inline bool same(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline bool empty(const simd::Octaword &name)
{
    return emptyName(name.lo) && emptyName(name.hi);
}

#endif
