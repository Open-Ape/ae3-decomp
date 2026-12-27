/*
 * The state of the player as one piece: applying a saved game, the state for a stage, and what comes after loading. In the same
 * original file are a limit for repeated sounds, the sound of the ground, and the recorded demos. The classes are in
 * include/game/game/status_marshaler.h.
 */
#include "game/game/status_marshaler_internal.h"

/* ---- Names ----------------------------------------------------------------------------------------------------------- */

/* Each use has a copy of its own. */
extern const Name32 LAST_STAGE = {"specter1"};

namespace after_loading {
extern const Name32 START_TIME = {"game_start_time"};       /* seconds since the console was switched on */
extern const Name32 INITIALIZED = {"game_initialized"};
extern const Name32 STAGE_PROGRESS = {"stage_progress"};
extern const Name32 LAST_BOSS = {"specter2"};
extern const Name32 SHOW_SURVIVAL = {"show_survival"};
extern const Name32 SECOND_ROUND = {"round2"};
extern const Name32 HAS_SEEN_SCENE = {"demo_scene9"};
extern const Name32 HAS_SEEN_SCENE_NOW = {"demo_scene9"};
extern const Name32 SCENE = {"scene09"};
extern const Name32 SURVIVAL = {"survival"};
extern const Name32 SURVIVAL_PROGRESS = {"survival_progress"};
extern const Name32 SURVIVAL_ROUND = {"survival_round"};
extern const Name32 SHOW_SURVIVAL_TOO = {"show_survival"};
extern const Name32 SURVIVAL_CLEARED = {"survival_cleared"};
extern const Name32 PLAYER_NAME = {"play_name"};
extern const Name32 PLAYER_NAME_BACK = {"play_name"};
extern const Name32 SURVIVAL_ROUND_NEXT = {"survival_round"};
extern const Name32 TRAVEL_STATION = {"travel_a"};
}

/* ---- The state for a stage ------------------------------------------------------------------------------------------- */

extern "C" {

void status_prepareForLastStage()
{
    playStatus_resetGame();
    player_giveAllGear();
    simd::Octaword stage = LAST_STAGE.name;
    status_prepareForStage(stage);
}

void status_catchAllButOne()
{
    s32 i = 1;
    StageMonkeys list;
    StageMonkeyList_construct(&list, findArea(stage_getAreaName())->monkeys);
    for (; i < list.count; i++) {
        ((PlayerStatus *)((u8 *)&playerStatus + list.monkeys[i].number))->caught[0] = true;
        if (presentStage_countMonkeysToCatch() < 2)
            break;
    }
}

}

/* ---- A packed state -------------------------------------------------------------------------------------------------- */

StatusMarshaler::StatusMarshaler(const void *from, s32 size)
{
    data = new u8[size];
    this->size = size;
    memcpy(data, from, size);
}

StatusMarshaler::~StatusMarshaler()
{
    delete[] data;
}

/* Unpacks a loaded saved game and puts its contents into the status of the player and the named values of the game. */
void StatusMarshaler::apply()
{
    enum { ROOM = 0x10000 };        /* for the largest state */
    PlayerStatus *player = &playerStatus;
    NamedValues *values = getGameValues();
    u8 *state = (u8 *)MemoryManager_allocate(ROOM, "StatusMarshaler", "void StatusMarshaler::apply()");
    gzinf_unpack(data, size, state, ROOM);
    PlayerStatus_reset(player);
    Variables_clear(values);
    s32 used = PlayerStatus_read(player, state);
    Variables_read(values, state + used);
    MemoryManager_free(state);
}

/* ---- Sounds ---------------------------------------------------------------------------------------------------------- */

static inline void clear(simd::Octaword &name)
{
    name.hi = 0;
    name.lo = 0;
}

SoundLimiter::SoundLimiter()
{
    frames = 0;
    clear(waiting);
}

extern "C" {

void SoundLimiter_update(SoundLimiter *self)
{
    if (self->frames != 0) {
        if (--self->frames == 0) {
            if (empty(self->waiting))
                return;
            SoundLimiter_play(self, &self->waiting);
            simd::Octaword none;
            none.lo = 0;
            none.hi = 0;
            self->waiting = none;
        }
    }
}

void SoundLimiter_play(SoundLimiter *self, const simd::Octaword *sound)
{
    if (self->frames == 0) {
        sound_play(sound);
        self->frames = SoundLimiter::PAUSE;
    } else if (empty(self->waiting)) {
        self->waiting = *sound;
    }
}

/*
 * Adds a text to the text that ends at `to`.
 * matching device: a macro. The letters are read as bytes without a sign, and one ahead.
 */
#define APPEND(to, text)                            \
    {                                               \
        u32 letter = *(const u8 *)text;             \
        if (letter) {                               \
            do {                                    \
                *to++ = letter;                     \
                letter = *(const u8 *)++text;       \
            } while (letter);                       \
        }                                           \
    }

void surface_playSound(s128 place, const Surface *surface, const char *who, const char *event)
{
    if (!surface)
        return;
    /* matching device: the answer is cut to one byte before it is tested. */
    s32 isSilent = emptyName(surface->sound.lo) && emptyName(surface->sound.hi);
    if ((u8)isSilent)
        return;
    char *end = surface_soundName + 5;
    if (who) {
        APPEND(end, who)
        *end++ = '_';
    }
    APPEND(end, event)
    *end++ = '_';
    const char *ground = (const char *)&surface->sound;
    while (*ground)
        *end++ = *ground++;
    *end = 0;
    simd::Octaword name;
    Octaword_fromText(&name, surface_soundName);
    sound_playAt(&name, place, 64, 64, 0, 0, 0, 1.0f);
}

/* ---- After loading --------------------------------------------------------------------------------------------------- */

/* matching device: the low byte of the value is inverted before it is tested. */
static inline bool isUnset(NamedValues *values, const simd::Octaword &name)
{
    return (u8)Variables_getNumber(values, name) ^ 1;
}

static inline void switchOn(NamedValues *values, const simd::Octaword &name)
{
    /* matching device: the value is there before the name is copied. */
    register s32 on asm("a2") = 1;
    Variables_setNumber(values, name, on);
}

void *savedGame_continue()
{
    using namespace after_loading;
    simd::Octaword progress, key, next, value, last;
    s32 seconds, micros;
    PlayerStatus *player = &playerStatus;
    NamedValues *saved = getGameValues();
    NamedValues *flags = getGlobalValues();
    StatusMarshaler *game = memoryCard_takeLoadedGame();
    if (game) {
        game->apply();
        delete game;
    }

    passwords_applyToGame();
    screen_readShape();
    if (!player->character) {
        playerVoice_useBoy();
        fontFiles_onPlayModeChosen(0);
    } else {
        playerVoice_useGirl();
        fontFiles_onPlayModeChosen(1);
    }
    genieSongs_select(player->unknown_B0);

    TimerBusClock2USec(GetTimerSystemTime(), &seconds, &micros);
    NamedValues *values = getGlobalValues();
    Variables_setNumber(values, progress = START_TIME.name, seconds);
    values = getGlobalValues();
    switchOn(values, progress = INITIALIZED.name);

    Variables_getText(&progress, saved, key = STAGE_PROGRESS.name);
    if (stage_countCaughtMonkeys(key = LAST_BOSS.name, 0))
        switchOn(flags, next = SHOW_SURVIVAL.name);

    if (same(progress, next = SECOND_ROUND.name) && isUnset(saved, key = HAS_SEEN_SCENE.name)) {
        /* the last boss was beaten for the first time: a film comes before the second round */
        Variables_setNumber(saved, value = HAS_SEEN_SCENE_NOW.name, 1);
        return MpegDemoScene_create(value = SCENE.name, 0, 0);
    }
    if (same(progress, value = SURVIVAL.name)) {
        Variables_getText(&next, saved, key = SURVIVAL_PROGRESS.name);
        s32 round = Variables_getNumber(saved, key = SURVIVAL_ROUND.name);
        switchOn(flags, key = SHOW_SURVIVAL_TOO.name);
        if (empty(next) || round > 0)
            switchOn(flags, key = SURVIVAL_CLEARED.name);
        if (empty(next)) {
            /* all stages are done: a new game of this mode, which keeps the name and counts the rounds */
            Variables_getText(&key, saved, last = PLAYER_NAME.name);
            playStatus_resetGame();
            gameProgress_beginSurvival();
            Variables_setText(saved, last = PLAYER_NAME_BACK.name, key);
            Variables_setNumber(saved, last = SURVIVAL_ROUND_NEXT.name, round + 1);
            return savedGame_continue();
        }
        return createStageStartScene(findStage(&next)->scene, 0);
    }
    last = TRAVEL_STATION.name;
    return createStageScene(&last, 0);
}

#ifndef VERSION_SCPS_15096

/* ---- Recorded demos -------------------------------------------------------------------------------------------------- */

extern PlayDemo playDemo;
extern s8 playDemo_isMade;
extern const char *playDemo_stages[PlayDemo::DEMOS];
extern const char *playDemo_forms[PlayDemo::DEMOS];     /* the files with the models of the forms */
extern bool playDemo_hidesModels;
extern void *costumeDataBuffer;                /* the file of the next form */
extern bool preference_hideAll, preference_showAll;     /* no display for the makers; a small one */
extern bool preference_hide_cockpit;                 /* my:hide_cockpit: no display for the player */

void StaticDataBuffer_load(void *slot, const simd::Octaword &file, u8 now);
void music_loadCostume(s32 form);           /* loads the sounds and the music of a form */
void Random_resetGame();                   /* the random numbers begin anew, */
void vu0Random_reset();                   /* also those of the vector unit */

/* recording and playing what the player presses */
void pads_startRecording(const char *path);   /* begins a recording */
void pads_startPlayback(const char *path);   /* begins to play one */
void pads_stopRecording();                   /* end of the recording */
void pads_stopPlayback();                   /* end of playing */
void screenShot_save(const char *path);   /* writes a picture of the screen */
int sprintf(char *, const char *, ...);

void PlayDemo_start(PlayDemo *self, s32 mode, s32 demo);

static inline PlayDemo *thePlayDemo()
{
    if (!playDemo_isMade) {
        playDemo.demo = -1;
        playDemo_isMade = 1;
    }
    return &playDemo;
}

s32 playDemo_isRunning()
{
    return thePlayDemo()->demo >= 0;
}

simd::Octaword playDemo_stage()
{
    simd::Octaword name;
    Octaword_fromText(&name, playDemo_stages[thePlayDemo()->demo]);
    return name;
}

void playDemo_record(s32 demo)
{
    PlayDemo *self = thePlayDemo();
    PlayDemo_start(self, PlayDemo::RECORD, demo);
    pads_startRecording(self->path);
}

void playDemo_play(s32 demo)
{
    PlayDemo *self = thePlayDemo();
    PlayDemo_start(self, PlayDemo::PLAY, demo);
    pads_startPlayback(self->path);
}

void playDemo_playUnseen(s32 demo)
{
    PlayDemo *self = thePlayDemo();
    PlayDemo_start(self, PlayDemo::PLAY_UNSEEN, demo);
    playDemo_hidesModels = true;
    pads_startPlayback(self->path);
}

void playDemo_playAndCapture(s32 demo)
{
    PlayDemo *self = thePlayDemo();
    PlayDemo_start(self, PlayDemo::PLAY_AND_CAPTURE, demo);
    pads_startPlayback(self->path);
}

void playDemo_captureFrame()
{
    char path[0x40];
    PlayDemo *self = thePlayDemo();
    if (self->mode == PlayDemo::PLAY_AND_CAPTURE) {
        if (self->frame < PlayDemo::CAPTURED_FRAMES) {
            sprintf(path, "capture/playdemo/%04d", self->frame);
            screenShot_save(path);
        }
        self->frame++;
    }
}

void playDemo_end()
{
    PlayDemo *self = thePlayDemo();
    if (self->demo < 0)
        return;
    if (self->mode == PlayDemo::RECORD) {
        pads_stopRecording();
    } else if (self->mode == PlayDemo::PLAY) {
        pads_stopPlayback();
    } else if (self->mode == PlayDemo::PLAY_UNSEEN) {
        pads_stopPlayback();
        playDemo_hidesModels = false;
    }
    self->demo = -1;
}

struct TextName : simd::Octaword {
    TextName(const char *text) { Octaword_fromText(this, text); }
};

static inline void setValue(NamedValues *values, const simd::Octaword &name, s32 value)
{
    /* matching device: the table and the value are there before the name is passed. */
    register NamedValues *to asm("a0") = values;
    register s32 number asm("a2") = value;
    asm("" : "+r"(to), "+r"(number) : : "a1");
    Variables_setNumber(to, name, number);
}

/*
 * Begins a demo with a new game: all gadgets and forms, full energy, the form of the demo on the button for a quick change, no
 * display, and always the same random numbers.
 */
void PlayDemo_start(PlayDemo *self, s32 mode, s32 demo)
{
    self->mode = mode;
    self->demo = demo;
    self->frame = 0;
    snprintf(self->path, sizeof(self->path), "capture/playdemo/demo%d.rec", demo + 1);
    playStatus_resetGame();
    player_giveAllGear();
    playerStatus.items.costumeEnergy = 100.0f;
    if (demo < 3) {
        playerStatus.character = 0;
        playerVoice_useBoy();
    } else {
        playerStatus.character = 1;
        playerVoice_useGirl();
    }
    NamedValues *values = getGameValues();
    setValue(values, TextName("quick_costume_flag"), 1);
    {
        TextName name("quick_costume_type");
        s32 forms[PlayDemo::DEMOS] = {1, 2, 3, 1, 1, 4};
        Variables_setNumber(values, name, forms[self->demo]);
    }
    StaticDataBuffer_load(costumeDataBuffer, TextName(playDemo_forms[self->demo]), 0);
    {
        s32 forms[PlayDemo::DEMOS] = {1, 2, 3, 1, 1, 4};
        music_loadCostume(forms[self->demo]);
    }
    preference_hide_cockpit = true;
    preference_hideAll = true;
    preference_showAll = false;
    Random_resetGame();
    vu0Random_reset();
}

#else

/* matching device: marks where the last constant of this file ends; what follows it is only padding. */
extern const char END_OF_CONSTANTS[] = "";

#endif

}
