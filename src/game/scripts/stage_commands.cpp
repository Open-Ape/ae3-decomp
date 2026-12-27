/*
 * What happens in a stage: it begins, it runs, the player catches a monkey, puts a costume on, dies, wins, leaves. Each of
 * these is a state, an object of its own; there is always one. Its update returns the next state or 0 to stay.
 *
 * Objects of the stage cause a change with a command (stage_commands.h).
 */
#include "game/scripts/stage_commands.h"
#include "game/entity.h"
#include "game/entity/parts.h"
#include "game/player/settings.h"
#include "game/scripts/names.h"
#include "name_compare.h"

/* The part of the program that comes next: a stage, the title, a menu. */
struct Field;

struct FieldLink;
extern "C" void FieldHandle_setNextScene(FieldLink *link, Field *next);

/* A pointer to the field that runs. */
struct FieldLink {
    Field *field;

    void setNext(Field *next) { FieldHandle_setNextScene(this, next); }
};

/* What a field has to do in each frame. All functions of this base class are empty. */
struct FieldTask {
    virtual void update();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual void virtual_14();
    virtual ~FieldTask() {}
};

struct StageInfo;

/* The row of an area and of a stage in the tables of the world. */
struct AreaInfo {
    simd::Octaword name;
    u8 pad20[0x68 - 0x20];
    StageInfo *stage;
};                              /* 0x70 */

struct StageInfo {
    simd::Octaword name;
    AreaInfo *areas;            /* 0x20: the first one is where the stage begins */
    s32 areaCount;
    u8 pad28[0x40 - 0x28];
};                              /* 0x40 */

struct Camera {
    u8 pad00[0x84];
    f32 f84;
};

struct PadButtons {
    s32 held, pressed;
};

/* A bit for each EntityKind. */
struct KindMask {
    s32 bits;
};

/* The areas that the test goes through. */
struct StageTour {
    s32 delay, stage, area;
    StageTour() { delay = 0; }
    static StageTour &current();
};

extern "C" {
extern f32 game_pictureTime;                  /* seconds of this field */
extern s32 game_buildKind;                  /* not 0: the player has the second controller */
extern PadButtons pads_states;
extern s32 D_006981D8;
extern s32 D_006A3318, gadgetButtons_instance;      /* displays: energy and lives; gadgets */
extern StageInfo *worldInfo_stages;
extern s32 worldInfo_stageCount;                  /* the number of stages */
extern StageStates *stage_states;
extern simd::Octaword stage_areaName;
extern bool stage_isSnake;

Entity *getPlayer();

/* --- fields: a state chooses one and leaves the rest to the program --- */
Field *createStageScene(const simd::Octaword &area, s32 mode);                             /* a stage from its beginning */
Field *createStageSceneAt(const simd::Octaword &area, const simd::Octaword &place);
Field *createAreaScene(const simd::Octaword &area, const simd::Octaword &place);          /* another area of the stage */
Field *createGameOverScene();                                                                 /* no life is left */
Field *createStageStartScene(const simd::Octaword &stage, s32 mode);
Field *StrDemoScene_create(const simd::Octaword &demo, s32 arg1);
Field *MpegDemoScene_create(const simd::Octaword &demo, s32 arg1, s32 arg2);
Field *StageClearScene_create(const simd::Octaword &stage);
Field *gallery_createScene(const simd::Octaword &item, s32 arg1);
Field *MGSGameoverScene_create();
Field *MGSCodecScene_create();
Field *MGSMCCheckScene_create();
Field *MGSTitleScene_create();
Field *titleField_create();
Field *savedGame_continue();
Field *startScene_create();
#ifdef VERSION_SCPS_15096
Field *FortuneScene_create();                                                                 /* fortune teller */
Field *CinemaScene_create();                                                                 /* cinema */
Field *ApeThrowField_create();                                                                 /* "apethrow" */
Field *ApeFistField_create();                                                                 /* "apefist" */
#else
Field *LoadScreen_create(s32 arg0);
s32 FortuneScene_create();
s32 CinemaScene_create();
s32 ApeThrowField_create();
s32 ApeFistField_create();
#endif

/* --- objects --- */
void EntityKinds_constructFromFour(KindMask *out, s32 a, s32 b, s32 c, s32 d);                          /* up to four EntityKind */
void entities_setRunningKinds(s32 mask);                                                /* -1: all */
void entities_killKinds(s32 mask);
void entities_clearRunsAlways();
void sceneUpdate_setRunning(s32 on);                                                             /* 1 while the stage runs */
void effects_setPaused(s32 on);                                                             /* 1: the effects stand still */
Camera *cameras_getCurrent();

/* --- the picture; the times are seconds --- */
s32 screenFade_isBusy();                    /* whether it is still changing */
void screenFade_toBlack(f32 time);           /* to black */
void screenFade_toWhite(f32 time);           /* to white */
void screenFade_fromBlack(f32 time);           /* back from black */
void screenFade_fromLast(f32 time);           /* back from black or white */
void screenFade_startWipe();                   /* the warp effect closes */
void screenFade_toSpiral(f32 time);           /* and opens */
void StatusEnergy_fadeTo(s32 display, f32 level, f32 time);
void GadgetButtons_fadeTo(s32 display, f32 level, f32 time);

/* --- music and sounds --- */
s32 sound_play(const simd::Octaword &sound);
void music_fadeTo(f32 volume, f32 time);
void music_endAll();                   /* ends the music */
void music_startInCostume();
void music_start();
void music_loadCostume(s32 music);
s32 music_changesInArea(const simd::Octaword &area);                                          /* whether it has another music */
void SoundBdLoader_requestClearMusic(s32 arg0);
void stageFiles_preloadDirectory(const char *file);

/* --- the state of the game --- */
s32 gameMode_get();                    /* "game_mode": 0 the story, 3 and 4 without a story */
s32 gameMode_isTutorial();                    /* it is 1 or 2 */
s32 gameMode_isTutorialBeforeStage();                    /* it is 1 */
s32 gameMode_isTimeAttack();                    /* it is 3 */
s32 gameMode_isFreePlay();                    /* it is 4 */
s32 gameProgress_isSurvival();                    /* survival mode */
s32 presentStage_countMonkeysToCatch();                    /* the number of monkeys that are left */
s32 presentStage_isCleared();                    /* the player has all that he needs to win */
void PlayerStatus_setChips(PlayerStatus *status, s32 chips);
s32 PlayerStatus_addLives(PlayerStatus *status, s32 lives);
f32 PlayerStatus_addEnergy(PlayerStatus *status, f32 energy);
void playStatus_endStage();
void playStatus_restoreStageStart();
void demo_resetSettings();
void *getGameValues();                  /* the table of the whole game, of the stage, of the area */
void *getStageValues();
void *getAreaValues();
s32 Variables_getNumber(void *table, const simd::Octaword &name);
simd::Octaword Variables_getText(void *table, const simd::Octaword &name);
AreaInfo *findArea(const simd::Octaword *area);
AreaInfo *findFirstAreaOfStage(const simd::Octaword *area);                                     /* the first area of its stage */
StageInfo *findStage(const simd::Octaword *stage);
s32 findStageNumber(const StageInfo *stage);
s32 AreaInfo_getTutorialCostume(const AreaInfo *area);                                                /* the music of a tutorial */
s32 isBossStage(const StageInfo *stage);                                              /* the stage of a boss */
s32 mgsCodec_isNextArea(const simd::Octaword &area);
void mgsPlayer_setDead(s32 arg0);
void playTime_countFrame();                   /* counts the time that the player has played */
void guide_hide();

/* --- displays and menus --- */
void *statusValues_get();
void StatusValues_setMonkeys(void *display, s32 monkeys);
void StatusValues_setEnergy(void *display, f32 energy);
void monkeyCamera_open(const simd::Octaword &monkey);                                       /* the monkey camera: opens, */
void monkeyCamera_close();                                                                   /* closes, */
s32 monkeyCamera_isOpen();                                                                    /* is open */
void costumeMenu_open();                                                                   /* the costume: begins, */
void costumeMenu_cancel();                                                                   /* stops, */
s32 costumeMenu_isOpen();                                                                    /* goes on */
void pauseMenu_open(s32 menu);                                                           /* the pause: opens, */
s32 pauseMenu_isOpen();                                                                    /* is open */

/* --- what a stage begins and ends with --- */
StageEvent *createTimeAttackEnd();
simd::Octaword strDemo_getForStageStart(const StageInfo *stage);
StageEvent *strDemo_createEvent(const simd::Octaword &demo);
StageEvent *StageIntroEvent_create();
StageEvent *boss_createAntenna();
StageEvent *stationTalk_choose();

/* --- in this file --- */
/* StageCommand::current under its plain name.
 * matching device: in the constructors of three states retail calls it; under its own name it would be expanded there. */
StageCommand *StageCommand_current();
Field *stageTour_update(StageTour *tour);
void stageTour_loadTravel();

void Octaword_fromText(simd::Octaword *result, const char *text);
void stageFiles_preload(const simd::Octaword *area);
s32 simd_matchesPattern(u128 value, u128 pattern);
}

inline void *operator new(unsigned int, void *place) { return place; }

static inline simd::Octaword noName()
{
    simd::Octaword none;
    none.lo = 0;
    none.hi = 0;
    return none;
}

static inline bool isSame(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

/* sameName that ends only after "ready" is loaded. */
static inline s32 sameNameAfter(u128 a, u128 b, u128 ready)
{
    u128 equal = m2c_ee_pceqw(a, b);
    /* matching device: waits for the other value. */
    asm("" : "+r"(equal) : "r"(ready));
    u64 words = m2c_ee_ppach(0, equal);
    s32 same;
    /* matching device: as in sameName. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(~words));
    return same;
}

/* The same with a copy of the text, for the first comparison of three functions. */
static inline bool isSameCopied(const simd::Octaword &name, simd::Octaword &copy, const simd::Octaword &text)
{
    u128 lo = text.lo, hi = text.hi;
    copy.lo = lo;
    s32 same = sameNameAfter(name.lo, lo, hi);
    /* matching device: the second half of the copy is stored after the first comparison and after the address of the name is
     * complete. */
    asm("" : "+r"(same) : "m"(copy.hi), "r"(&name));
    copy.hi = hi;
    return same && sameName(name.hi, hi);
}

/* The same for a comparison that comes first or follows another kind of test. */
static inline bool isSameLate(const simd::Octaword &name, const simd::Octaword &text)
{
    s32 first;
    /* matching device: volatile, so that the answer is set to 0 only after the first comparison. */
    asm volatile("sltiu %0,%1,1" : "=r"(first) : "r"(nameDifference(name.lo, text.lo)));
    bool same = false;
    if (first)
        same = sameName(name.hi, text.hi);
    return same;
}

/* The same for the first of four comparisons with a name that is a copy itself. */
static inline bool isSameOfFour(const simd::Octaword &name, const simd::Octaword &text)
{
    u128 a = name.lo, b = text.lo, c = name.hi, d = text.hi;
    u64 difference;
    /* matching device: the inverted mask, apart from the test that follows. */
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(equalWords(a, b)));
    s64 first = difference == 0;
    bool same = false;
    if (first) {
        /* matching device: keeps the flag, so that its test stays apart from the branch. */
        asm("" : : "r"(first));
        same = sameName(c, d);
    }
    return same;
}

static inline bool isEmpty(const simd::Octaword &a)
{
    return sameName(a.lo, 0) && sameName(a.hi, 0);
}

typedef long DoubleWords __attribute__((mode(V2DI)));

/* All ones in each byte that is 0. */
static inline u128 emptyBytes(u128 value)
{
    u128 mask;
    /* matching device: one of the packed instructions without a function of the compiler. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(value));
    return mask;
}

/* Whether the first 16 letters begin with this text: only the letters that the text has are compared. */
static inline s32 startsWithLow(u128 name, u128 text)
{
    u128 letters = (u128)__builtin_mips5900_pand((DoubleWords)name, (DoubleWords)emptyBytes(emptyBytes(text)));
    u128 same;
    s32 result;
    /* matching device: two pieces, between which the compiler can put the stores of the copy of the text. */
    asm("pceqw %0,%1,%2" : "=r"(same) : "r"(letters), "r"(text));
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(same));
    return result;
}

/* The same for the first of two tests. */
static inline s32 startsWithLowFirst(u128 name, u128 text)
{
    u128 letters, same;
    s32 result;
    /* matching device: three pieces, between which the compiler can put the stores of the copy of the text. */
    asm("pand %0,%1,%2" : "=r"(letters) : "r"(name), "r"(emptyBytes(emptyBytes(text))));
    asm("pceqw %0,%1,%2" : "=r"(same) : "r"(letters), "r"(text));
    asm("not %0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(m2c_ee_ppach(0, same)));
    return result;
}

static inline bool startsWithFirst(const simd::Octaword &name, const simd::Octaword &text)
{
    return startsWithLowFirst(name.lo, text.lo) && simd_matchesPattern(name.hi, text.hi);
}

/* Whether the name begins with this text. For the second half there is a function that does the same. */
static inline bool startsWith(const simd::Octaword &name, const simd::Octaword &text)
{
    return startsWithLow(name.lo, text.lo) && simd_matchesPattern(name.hi, text.hi);
}

static inline PlayerPart *playerPart() { return (PlayerPart *)getPlayer()->query(NAME16("player")); }
static inline MainPlayerPart *mainPlayerPart() { return (MainPlayerPart *)getPlayer()->query(NAME16("main_player")); }

/* ---- The states ---- */

struct StageState {
    FieldLink *const field;

    StageState(FieldLink *field) : field(field) {}
    virtual ~StageState() {}
    virtual StageState *update() = 0;
};

/* The stage runs. Commands lead to all other states, the start button to the pause. */
struct StagePlaying : StageState {
    bool fadeIn;                /* the picture is black and comes back in the first update */

    StagePlaying(FieldLink *field, bool fadeIn) : StageState(field), fadeIn(fadeIn) {}
    virtual StageState *update();
    s32 wantsPause();
    StageState *obeyCommand();
};

/* The player puts a costume on; everything else stands still. */
struct StageDressing : StageState {
    bool started;

    StageDressing(FieldLink *field) : StageState(field), started(false) {}
    virtual StageState *update();
};

/* The player has a monkey in the net. */
struct StageCatching : StageState {
    bool started;
    f32 time;                   /* since the last monkey of the stage was caught; before that -1 */
    bool warping;

    StageCatching(FieldLink *field) : StageState(field), started(false), time(-1.0f), warping(false) {}
    virtual StageState *update();
    Field *nextField();
};

/* A demo, a screen or a talk: whoever gave the command decides how long. */
struct StageModelEvent : StageState {
    StageEvent *event;
    bool started;

    StageModelEvent(FieldLink *field) : StageState(field), started(false) { event = StageCommand_current()->event; }
    virtual StageState *update();
};

/* The camera of a monkey fills the screen. */
struct StageMonkeyCamera : StageState {
    simd::Octaword monkey;
    bool started;

    StageMonkeyCamera(FieldLink *field) : StageState(field), monkey(StageCommand_current()->monkey), started(false) {}
    virtual StageState *update();
};

struct StagePaused : StageState {
    bool started;

    StagePaused(FieldLink *field) : StageState(field), started(false) {}
    virtual StageState *update();
};

/* The player is dead: a biscuit or a life less, then the area begins again. */
struct StageDeath : StageState {
    s32 death;                  /* PlayerDeath */
    f32 time;
    bool fading;

    StageDeath(FieldLink *field) : StageState(field), time(0.0f), fading(false) { death = StageCommand_current()->death; }
    virtual StageState *update();
    static void loseBiscuit();
    static s32 isLastDeath();
    void chooseField();
};

/* The stage is won. Each step is a function; it names the next one. */
struct StageClearing : StageState {
    typedef StageState *(StageClearing::*Step)();
    Step step;
    u8 withPose;
    StageEvent *event;
    f32 time;                   /* of this step; -1 before its first update */

    StageClearing(FieldLink *field, s32 withPose);
    virtual ~StageClearing() { delete event; }
    virtual StageState *update();

    StageState *hideDisplays();
    StageState *waitForSnake();
    StageState *fadeOut();
    StageState *cheer();
    StageState *pose();
    StageState *startEvent();
    StageState *runEvent();
    Field *nextField();
};

/* A stage begins: its demo, a talk, then it runs. */
struct StageStarting : StageState {
    typedef StageState *(StageStarting::*Step)();
    Step step;
    bool withDemo;
    bool talkFollows;
    StageEvent *event;
    f32 time;

    StageStarting(FieldLink *field, bool withDemo)
        : StageState(field), step(&StageStarting::begin), withDemo(withDemo), talkFollows(false), event(0), time(-1.0f)
    {
    }
    virtual ~StageStarting() { delete event; }
    virtual StageState *update();

    StageState *begin();
    StageState *runEvent();
    StageState *talk();
    StageState *start(StageEvent *first)
    {
        event = first;
        first->start();
        return go(&StageStarting::runEvent);
    }
    StageState *go(Step next) { step = next; return (this->*step)(); }
};

/* The stage is left: for another area, the travel station, a screen. */
struct StageLeaving : StageState {
    struct Command {            /* a copy of the StageCommand */
        simd::Octaword name;
        simd::Octaword area, place;
        simd::Octaword stage;
        s32 mode;
        simd::Octaword screen;
    } command;                  /* 0x10 */
    bool first;                 /* 0xC0 */
    f32 f84;                    /* 0xC4: what the camera had there; goes to 0 */

    StageLeaving(FieldLink *field);
    bool isCommand(const simd::Octaword &name) const
    {
        return sameName(command.name.lo, name.lo) && sameName(command.name.hi, name.hi);
    }
    bool isScreen(const simd::Octaword &name) const
    {
        return sameName(command.screen.lo, name.lo) && sameName(command.screen.hi, name.hi);
    }
    bool isScreenLate(const simd::Octaword &name) const     /* see isSameLate */
    {
        s32 first;
        /* matching device: volatile, so that the answer is set to 0 only after the first comparison. */
        asm volatile("sltiu %0,%1,1" : "=r"(first) : "r"(nameDifference(command.screen.lo, name.lo)));
        bool same = false;
        if (first)
            same = sameName(command.screen.hi, name.hi);
        return same;
    }
    bool isScreenOf(const simd::Octaword &group) const      /* the name begins with this text; see startsWith */
    {
        return startsWithLow(command.screen.lo, group.lo) && simd_matchesPattern(command.screen.hi, group.hi);
    }
    bool isCommandCopied(simd::Octaword &copy, const simd::Octaword &name) const    /* see isSameCopied */
    {
        u128 lo = name.lo, hi = name.hi;
        copy.lo = lo;
        s32 same = sameNameAfter(command.name.lo, lo, hi);
        /* matching device: the second half of the copy is stored after the first comparison. */
        asm("" : "+r"(hi) : "r"(same));
        copy.hi = hi;
        return same && sameName(command.name.hi, hi);
    }
    bool isCommandCopiedLate(simd::Octaword &copy, const simd::Octaword &name) const
    {
        u128 lo = name.lo, hi = name.hi;
        u128 first = command.name.lo;
        /* matching device: both halves of the text are loaded before the comparison. */
        asm("" : "+r"(first) : "r"(hi));
        u128 equal = m2c_ee_pceqw(first, lo);
        u128 packed = m2c_ee_ppach(0, equal);
        /* matching device: the first half of the copy is stored after the first comparison, */
        asm("" : "=m"(copy.lo), "+r"(hi) : "r"(packed));
        copy.lo = lo;
        /* matching device: keeps the order of the store and the next instruction. */
        asm("" : "+r"(packed) : "m"(copy.lo));
        u64 words = packed;
        s32 same;
        /* matching device: as in sameName. */
        asm("sltiu %0,%1,1" : "=r"(same) : "r"(~words));
        /* matching device: the second half after its result. */
        asm("" : "+r"(hi) : "r"(same));
        copy.hi = hi;
        return same && sameName(command.name.hi, hi);
    }
    bool isOtherCommand(simd::Octaword &copy, const simd::Octaword &name) const
    {
        return !isCommandCopiedLate(copy, name);
    }
    /* Whether the music ends: always, but the gallery keeps the music of the station. */
    bool endsMusic(simd::Octaword &text, simd::Octaword &gallery) const
    {
        bool result = false;
        if (isOtherCommand(text, NAME32("breakGame")) || !isScreenOf(gallery = NAME32("gallery_")))
            result = true;
        return result;
    }
    virtual StageState *update();
    void fadeOut();
    Field *nextField();
    Field *screenField();
};

struct StageStates : FieldTask {
    StageState *state;

    StageStates(StageState *first) : state(first) {}
    virtual ~StageStates() { delete state; }
    virtual void update();
};

/* ---- The command ---- */

inline StageCommand::StageCommand() { name = noName(); }

inline StageCommand &StageCommand::current()
{
    static StageCommand command;
    return command;
}

static inline simd::Octaword copyOf(const simd::Octaword &name) { return name; }

inline StageTour &StageTour::current()
{
    static StageTour tour;
    return tour;
}

/* What the compiler writes for __PRETTY_FUNCTION__ outside of a function. Nothing uses it.
 * matching device: the retail file has this text in front of its constants; without it they do not get their places. */
extern "C" const char D_006DED90[] = "top level";

/* ---- Each state is made by a function of its own ---- */

extern "C" {

StageState *StageLeaving_create(FieldLink *field) { return new StageLeaving(field); }
StageState *StageDressing_create(FieldLink *field) { return new StageDressing(field); }
StageState *StagePlaying_create(FieldLink *field, bool fadeIn) { return new StagePlaying(field, fadeIn); }
StageState *StageCatching_create(FieldLink *field) { return new StageCatching(field); }
StageState *StageModelEvent_create(FieldLink *field) { return new StageModelEvent(field); }
StageState *StageMonkeyCamera_create(FieldLink *field) { return new StageMonkeyCamera(field); }
StageState *StagePaused_create(FieldLink *field) { return new StagePaused(field); }
StageState *StageDeath_create(FieldLink *field) { return new StageDeath(field); }
StageState *StageClearing_create(FieldLink *field, bool withPose) { return new StageClearing(field, withPose); }
StageState *StageStarting_create(FieldLink *field, bool withDemo) { return new StageStarting(field, withDemo); }

void stage_begin(FieldLink *field, const simd::Octaword &area, s32 start)
{
    stage_areaName = area;
    stage_isSnake = startsWithFirst(stage_areaName, copyOf(NAME32("mgs"))) ||
                    startsWith(stage_areaName, copyOf(NAME32("test_mgs_")));
    StageCommand::current().name = noName();
    StageState *first = start == 0 ? StagePlaying_create(field, true) : StageStarting_create(field, start == 1);
    stage_states = new StageStates(first);
}

void stage_end()
{
    delete stage_states;
    stage_states = 0;
    stage_areaName = noName();
}

StageStates *stage_getStates() { return stage_states; }
const simd::Octaword *stage_getAreaName() { return &stage_areaName; }
u8 stage_isSnakeGame() { return stage_isSnake; }

/* ---- Commands from the objects of the stage ---- */

void stageCommand_beginModelEvent(StageEvent *event)
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("beginModelEvent"));
    command.event = event;
}

void stageCommand_openMonkeyCamera(const simd::Octaword &monkey)
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("openMonkeyCamera"));
    command.monkey = monkey;
}

void stageCommand_closeMonkeyCamera() { StageCommand::current().name = copyOf(NAME32("closeMonkeyCamera")); }
void stageCommand_beginDress() { StageCommand::current().name = copyOf(NAME32("beginDress")); }
void stageCommand_beginGetyou() { StageCommand::current().name = copyOf(NAME32("beginGetyou")); }
void stageCommand_cancelDress() { StageCommand::current().name = copyOf(NAME32("cancelDress")); }

void stageCommand_endGetyou(s32 result)
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("endGetyou"));
    command.result = result;
}

void stageCommand_killPlayer(s32 death)
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("killPlayer"));
    command.death = death;
}

void stageCommand_changeArea(const simd::Octaword &area, const simd::Octaword &place)
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("changeArea"));
    command.area = area;
    command.place = place;
}

void stageCommand_enterNorma(const simd::Octaword &stage, s32 mode)
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("enterNorma"));
    command.stage = stage;
    command.mode = mode;
}

void stageCommand_enterTutorial(const simd::Octaword &stage, s32 mode)
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("enterTutorial"));
    command.stage = stage;
    command.mode = mode;
}

void stageCommand_clearStage(bool withPose)
{
    StageCommand &command = StageCommand::current();
    if (withPose)
        command.name = copyOf(NAME32("clearStage"));
    else
        command.name = copyOf(NAME32("clearStageDirect"));
}

void stageCommand_quitStage() { StageCommand::current().name = copyOf(NAME32("quitStage")); }
void stageCommand_restartStage() { StageCommand::current().name = copyOf(NAME32("restartStage")); }

void stageCommand_breakGame(const simd::Octaword &screen)
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("breakGame"));
    command.screen = screen;
}

void stageCommand_restartGame()
{
    StageCommand &command = StageCommand::current();
    command.name = copyOf(NAME32("breakGame"));
    command.screen = copyOf(NAME32("restart"));
}

void stageTour_begin()
{
    StageTour &tour = StageTour::current();
    tour.delay = 1;
    tour.stage = findStageNumber(findArea(stage_getAreaName())->stage);
    tour.area = -1;
}

/* Empty place for setting up the static objects of the stage commands at program start; none of them needs any work. */
void stageCommands_initStatics(s32 arg0, s32 arg1) {}
/* Entry of the start-up list for the file of the stage commands; has no effect, because the function it calls is empty. */
void stageCommands_runInitStatics() { stageCommands_initStatics(1, 0xFFFF); }

}

/* ---- Leaving ---- */

inline StageLeaving::StageLeaving(FieldLink *field) : StageState(field), first(true), f84(0.0f)
{
    const StageCommand &from = StageCommand::current();
    command.name = from.name;
    command.mode = from.mode;
    command.area = from.area;
    command.place = from.place;
    command.stage = from.stage;
    command.screen = from.screen;
}

/* ---- The costume ---- */

inline StageState *StageDressing::update()
{
    if (!started) {
        KindMask kinds;
        EntityKinds_constructFromFour(&kinds, ENTITY_PLAYER, 0, 0, 0);
        entities_setRunningKinds(kinds.bits);
        sceneUpdate_setRunning(0);
        costumeMenu_open();
        started = true;
    }
    simd::Octaword copy;
    if (isSameCopied(StageCommand::current().name, copy, NAME32("cancelDress"))) {
        if (costumeMenu_isOpen())
            costumeMenu_cancel();
    }
    if (costumeMenu_isOpen())
        return 0;
    return StagePlaying_create(field, false);
}

/* ---- The stage runs ---- */

inline StageState *StagePlaying::update()
{
    if (fadeIn) {
        fadeIn = false;
        if (stage_isSnakeGame()) {
            screenFade_fromLast(0.2f);
        } else {
            screenFade_fromBlack(1e-7f);
            screenFade_toSpiral(0.6f);
            sound_play(copyOf(NAME32("COM2_SYS_Warp_in3")));
            music_fadeTo(1.0f, 0.2f);
        }
        music_startInCostume();
    }
    Field *next = stageTour_update(&StageTour::current());
    if (next)
        field->setNext(next);
    StageState *state = obeyCommand();
    if (state)
        return state;
    if (wantsPause())
        return StagePaused_create(field);
    entities_setRunningKinds(-1);
    effects_setPaused(0);
    sceneUpdate_setRunning(1);
    playTime_countFrame();
    return 0;
}

/* ---- The player has a monkey ---- */

inline StageState *StageCatching::update()
{
    StageCommand &command = StageCommand::current();
    if (!started) {
        KindMask kinds;
        EntityKinds_constructFromFour(&kinds, ENTITY_PLAYER, 0, 0, 0);
        entities_setRunningKinds(kinds.bits);
        sceneUpdate_setRunning(0);
        started = true;
        return 0;
    }
    /* The next monkey is already in the net. */
    if (isSame(command.name, copyOf(NAME32("beginGetyou"))))
        return StageCatching_create(field);
    if (isSame(command.name, copyOf(NAME32("endGetyou")))) {
        if (command.result == CATCH_LAST) {
            time = 0.0f;
            entities_setRunningKinds(-1);
            entities_clearRunsAlways();
            return 0;
        }
        if (command.result == CATCH_MONKEY) {
            if (presentStage_isCleared())
                return StageClearing_create(field, true);
            StatusValues_setMonkeys(statusValues_get(), presentStage_countMonkeysToCatch());
        }
        entities_clearRunsAlways();
        return StagePlaying_create(field, false);
    }
    if (time >= 0.0f) {
        time += game_pictureTime;
        if (!warping) {
            if (time > 4.5f) {
                screenFade_startWipe();
                sound_play(copyOf(NAME32("COM2_SYS_Warp_in3")));
                warping = true;
            }
        } else if (!screenFade_isBusy()) {
            field->setNext(nextField());
        }
    }
    return 0;
}

inline Field *StageCatching::nextField()
{
    if (gameMode_isTimeAttack())
        PlayerStatus_setChips(&playerStatus, 0);
    playStatus_endStage();
    music_endAll();
    if (gameProgress_isSurvival())
        playStatus_restoreStageStart();
    /* Without a story the stage begins again. */
    if (gameMode_isTimeAttack() || gameProgress_isSurvival())
        return createStageScene(findFirstAreaOfStage(stage_getAreaName())->name, gameMode_get());
    return createStageScene(copyOf(NAME32("travel_a")), 0);
}

/* ---- A demo, a screen, a talk ---- */

inline StageState *StageModelEvent::update()
{
    const StageCommand &command = StageCommand::current();
    if (isSameLate(command.name, copyOf(NAME32("changeArea"))) || isSame(command.name, copyOf(NAME32("enterNorma"))) ||
        isSame(command.name, copyOf(NAME32("enterTutorial"))) || isSame(command.name, copyOf(NAME32("quitStage"))) ||
        isSame(command.name, copyOf(NAME32("restartStage"))) || isSame(command.name, copyOf(NAME32("breakGame"))))
        return StageLeaving_create(field);
    if (!started) {
        event->start();
        started = true;
    }
    StageState *next;
    if (event->goesOn())
        next = 0;
    else
        next = StagePlaying_create(field, false);
    return next;
}

/* ---- The camera of a monkey ---- */

inline StageState *StageMonkeyCamera::update()
{
    simd::Octaword name = StageCommand::current().name;
    if (isSameOfFour(name, copyOf(NAME32("closeMonkeyCamera"))) ||
        isSame(name, copyOf(NAME32("beginModelEvent"))) || isSame(name, copyOf(NAME32("killPlayer"))) ||
        isSame(name, copyOf(NAME32("beginGetyou")))) {
        if (monkeyCamera_isOpen())
            monkeyCamera_close();
    } else if (!started) {
        monkeyCamera_open(monkey);
        started = true;
    }
    if (monkeyCamera_isOpen()) {
        playTime_countFrame();
        return 0;
    }
    return StagePlaying_create(field, false);
}

/* ---- The pause ---- */

inline StageState *StagePaused::update()
{
    if (!started) {
        entities_setRunningKinds(0);
        effects_setPaused(1);
        sceneUpdate_setRunning(0);
        if (pads_states.pressed & 2)
            pauseMenu_open(1);
        else
            pauseMenu_open(2);
        started = true;
    }
    StageState *next;
    if (pauseMenu_isOpen()) {
        guide_hide();
        next = 0;
    } else {
        next = StagePlaying_create(field, false);
    }
    return next;
}

/* ---- The player is dead ---- */

inline StageState *StageDeath::update()
{
    if (time == 0.0f) {
        if (death == DEATH_LOST)
            loseBiscuit();
        if (isLastDeath())
            music_fadeTo(0.0f, 1.0f);
    }
    time += game_pictureTime;
    if (fading) {
        if (!screenFade_isBusy())
            chooseField();
    } else {
        if (death == DEATH_IN_LIGHT) {
            screenFade_toWhite(15.0f);
            fading = true;
        } else if (death == DEATH_LOST || time > 2.0f) {
            screenFade_toBlack(1.0f);
            fading = true;
        }
    }
    return 0;
}

/* Without its fraction. */
static inline f32 wholePart(f32 value)
{
    /* matching device: as a conversion to int and back the compiler takes the number through an integer register. */
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(value) : "f"(value));
    return value;
}

void StageDeath::loseBiscuit()
{
    if (stage_isSnakeGame())
        return;
    s32 other = gameMode_isTutorial();
    f32 biscuit = 20.0f;
    PlayerStatus *status = &playerStatus;
    f32 change = -20.0f;
    if (!other) {
        f32 energy = status->energy;
        f32 rest = energy - wholePart(energy / biscuit) * biscuit;
        if (rest > 0.0f)
            change = -rest;
        energy = PlayerStatus_addEnergy(status, change);
        StatusValues_setEnergy(statusValues_get(), energy);
    }
}

s32 StageDeath::isLastDeath()
{
    PlayerStatus *status = &playerStatus;
    if (stage_isSnakeGame())
        return 0;
    if (gameMode_get() == 0)
        return status->lives <= 0 && status->energy <= 0.0f;
    if (gameMode_get() == 3)
        return status->energy <= 0.0f;
    return 0;
}

void StageDeath::chooseField()
{
    PlayerStatus *status = &playerStatus;
    if (stage_isSnakeGame()) {
        mgsPlayer_setDead(1);
        playStatus_endStage();
        FieldLink *link = field;
        FieldHandle_setNextScene(link, MGSGameoverScene_create());
        return;
    }
    if (status->energy <= 0.0f) {
        status->energy = 100.0f;
        if (gameMode_isTimeAttack()) {
            PlayerStatus_setChips(status, 0);
            music_endAll();
            playStatus_endStage();
            Field *next = createStageScene(findFirstAreaOfStage(stage_getAreaName())->name, 3);
            FieldHandle_setNextScene(field, next);
            return;
        }
        if (!gameMode_isFreePlay()) {
            if (status->lives == 0) {
                music_endAll();
                playStatus_endStage();
                FieldLink *link = field;
                FieldHandle_setNextScene(link, createGameOverScene());
                return;
            }
            PlayerStatus_addLives(status, -1);
        }
    }
    simd::Octaword place = Variables_getText(getAreaValues(), copyOf(NAME32("player_spawn_tag")));
    FieldLink *link = field;
    FieldHandle_setNextScene(link, createAreaScene(*stage_getAreaName(), place));
}

/* ---- The stage is won ---- */

inline StageClearing::StageClearing(FieldLink *field, s32 withPose)
    : StageState(field), withPose(withPose), event(0), time(-1.0f)
{
    step = stage_isSnakeGame() ? &StageClearing::waitForSnake : &StageClearing::hideDisplays;
}

inline StageState *StageClearing::hideDisplays()
{
    f32 seconds = 0.083f;
    f32 level = 0.0f;
    StatusEnergy_fadeTo(D_006A3318, level, seconds);
    GadgetButtons_fadeTo(gadgetButtons_instance, level, seconds);
    if (withPose) {
        step = &StageClearing::cheer;
    } else {
        entities_setRunningKinds(0);
        step = &StageClearing::fadeOut;
    }
    return (this->*step)();
}

inline StageState *StageClearing::waitForSnake()
{
    if (time < 0.0f) {
        time = 0.0f;
        if (withPose) {
            playerPart()->hold(true, 0);
        } else {
            entities_setRunningKinds(0);
            step = &StageClearing::fadeOut;
            return (this->*step)();
        }
    }
    time += game_pictureTime;
    if (time > 3.0f) {
        step = &StageClearing::fadeOut;
        return (this->*step)();
    }
    return 0;
}

inline StageState *StageClearing::fadeOut()
{
    f32 seconds;
    if (gameMode_isTutorialBeforeStage()) {
        seconds = 0.5f;
        screenFade_toWhite(seconds);
    } else {
        seconds = 1.0f;
        screenFade_toBlack(seconds);
    }
    music_fadeTo(0.0f, seconds);
    step = &StageClearing::startEvent;
    return (this->*step)();
}

inline StageState *StageClearing::cheer()
{
    if (time < 0.0f) {
        time = 0.0f;
        music_endAll();
        SoundBdLoader_requestClearMusic(D_006981D8);
        mainPlayerPart()->virtual_34(true);
    }
    time += game_pictureTime;
    if (time > 1.0f) {
        time = -1.0f;
        step = &StageClearing::pose;
        return (this->*step)();
    }
    return 0;
}

inline StageState *StageClearing::pose()
{
    if (time < 0.0f) {
        time = 0.0f;
        KindMask enemies, others;
        EntityKinds_constructFromFour(&enemies, ENTITY_ENEMY, ENTITY_MONKEY, ENTITY_SHOT, ENTITY_ITEM);
        entities_killKinds(enemies.bits);
        EntityKinds_constructFromFour(&others, ENTITY_SYSTEM, ENTITY_PLAYER, 0, 0);
        entities_setRunningKinds(others.bits);
        mainPlayerPart()->virtual_3C();
        stageFiles_preloadDirectory("/etc/stageclear");
    }
    time += game_pictureTime;
    if (time > 6.5f) {
        screenFade_startWipe();
        step = &StageClearing::startEvent;
        return (this->*step)();
    }
    return 0;
}

inline StageState *StageClearing::startEvent()
{
    if (!screenFade_isBusy()) {
        music_endAll();
        event = boss_createAntenna();
        if (event) {
            event->start();
            step = &StageClearing::runEvent;
            return (this->*step)();
        }
        field->setNext(nextField());
    }
    return 0;
}

inline StageState *StageClearing::runEvent()
{
    if (!event->goesOn())
        field->setNext(nextField());
    return 0;
}

/* After a stage of the story comes the travel station. If it was the newest one, a film comes first: "stage_progress" is the
 * stage that the player has reached. */
inline Field *StageClearing::nextField()
{
    /* matching device: retail uses these places of the stack in turn. */
    simd::Octaword text, progress, second, third, fourth;
    void *game = getGameValues();
    if (stage_isSnakeGame()) {
        text = NAME32("s016a_c");
        return StrDemoScene_create(text, 0);
    }
    s32 mode = gameMode_get();
    if (mode == 2) {
        playStatus_endStage();
        text = NAME32("travel_a");
        return createStageScene(text, 0);
    }
    if (mode == 1) {
        playStatus_endStage();
        progress = NAME32("stage_last_chosen");
        new (&text) simd::Octaword(Variables_getText(game, progress));
        return createStageStartScene(findStage(&text)->areas->name, 0);
    }
    if (mode == 4) {
        playStatus_endStage();
        progress = NAME32("travel_a");
        return createStageScene(progress, 0);
    }
    const StageInfo *stage = findArea(stage_getAreaName())->stage;
    if (mode != 3) {
        text = NAME32("stage_progress");
        new (&progress) simd::Octaword(Variables_getText(game, text));
        if (isSame(progress, stage->name)) {
            if (isSame(progress, text = NAME32("tomo")))
                return MpegDemoScene_create(second = NAME32("scene04"), 0, 0);
            if (isSame(progress, second = NAME32("boss6")))
                return MpegDemoScene_create(third = NAME32("scene05"), 0, 0);
            if (isSame(progress, third = NAME32("space")))
                return MpegDemoScene_create(fourth = NAME32("scene06"), 0, 0);
            if (isSame(progress, fourth = NAME32("specter1")))
                return MpegDemoScene_create(copyOf(NAME32("scene07")), 0, 0);
        }
        if (isSame(progress, copyOf(NAME32("round2"))) && isSame(stage->name, fourth = NAME32("specter2")))
            return MpegDemoScene_create(third = NAME32("scene11"), 0, 0);
    }
    return StageClearScene_create(stage->name);
}

/* ---- The stage begins ---- */

inline StageState *StageStarting::begin()
{
    if (!withDemo) {
        talkFollows = true;
        screenFade_fromLast(0.5f);
        return go(&StageStarting::talk);
    }
    if (gameMode_isTimeAttack()) {
        music_start();
        return start(createTimeAttackEnd());
    } else {
        const StageInfo *stage = findArea(stage_getAreaName())->stage;
        if (gameProgress_isSurvival()) {
            if ((u8)isBossStage(stage)) {
                music_start();
                screenFade_fromLast(0.5f);
                return StagePlaying_create(field, false);
            }
            talkFollows = true;
            music_start();
            screenFade_fromLast(0.5f);
            return go(&StageStarting::talk);
        }
        simd::Octaword demo = strDemo_getForStageStart(stage);
        if (!isEmpty(demo))
            return start(strDemo_createEvent(demo));
        music_start();
        if ((u8)isBossStage(stage)) {
            screenFade_fromLast(0.5f);
            return StagePlaying_create(field, false);
        }
        talkFollows = true;
        StageEvent *first = event = StageIntroEvent_create();
        if (!first) {
            screenFade_fromLast(0.5f);
            return go(&StageStarting::talk);
        }
        first->start();
        return go(&StageStarting::runEvent);
    }
}

inline StageState *StageStarting::runEvent()
{
    if (event->goesOn())
        return 0;
    delete event;
    event = 0;
    if (talkFollows) {
        return go(&StageStarting::talk);
    }
    return StagePlaying_create(field, false);
}

inline StageState *StageStarting::talk()
{
    if (time < 0.0f) {
        playerPart()->hold(true, 0);
        MainPlayerPart *player = mainPlayerPart();
        if (player)
            player->virtual_38(2.0f);
        event = stationTalk_choose();
        time = 0.0f;
        return 0;
    }
    time += game_pictureTime;
    if (time < 2.0f)
        return 0;
    if (event) {
        talkFollows = false;
        event->start();
        return go(&StageStarting::runEvent);
    }
    playerPart()->hold(false, 0);
    return StagePlaying_create(field, false);
}

inline StageState *StageStarting::update()
{
    StageState *next = (this->*step)();
    if (next)
        music_startInCostume();
    return next;
}

/* ---- All states together ---- */

inline void StageStates::update()
{
    for (;;) {
        StageState *next = state->update();
        if (!next)
            break;
        delete state;
        state = next;
    }
    StageCommand::current().name = noName();
}

/* ---- The test that goes through all areas ---- */

extern "C" {

/* Returns the next area when its time has come, otherwise 0. */
Field *stageTour_update(StageTour *tour)
{
    if (tour->delay <= 0)
        return 0;
    if (--tour->delay > 0) {
        stageTour_loadTravel();
        return 0;
    }
    ++tour->area;
    StageInfo *stage = &worldInfo_stages[tour->stage];
    if (tour->area < stage->areaCount) {
        AreaInfo *area = &stage->areas[tour->area];
        tour->delay = 120;
        u128 zero;
        /* matching device: the name is made after the time is stored. */
        asm("por %0,$0,$0" : "=r"(zero) : "m"(tour->delay));
        simd::Octaword none;
        none.lo = none.hi = zero;
        return createAreaScene(area->name, none);
    }
    playStatus_endStage();
    if (++tour->stage < worldInfo_stageCount) {
        tour->delay = 120;
        tour->area = 0;
        AreaInfo *area = ((StageInfo *)((u8 *)worldInfo_stages + ((u32)tour->stage << 6)))->areas;
        music_endAll();
        return createStageSceneAt(area->name, noName());
    }
    music_endAll();
    return startScene_create();
}

/* Keeps the memory busy in each frame of the test. */
void stageTour_loadTravel()
{
    simd::Octaword area = NAME32("travel_a");
    char *blocks[8];
    stageFiles_preload(&area);
    for (s32 i = 0; i < 8; i++)
        blocks[i] = new char[0x3000];
    for (s32 i = 0; i < 8; i++)
        delete[] blocks[i];
}

}

/* ---- Leaving: how the picture goes and what comes ---- */

inline StageState *StageLeaving::update()
{
    if (first) {
        fadeOut();
        entities_setRunningKinds(0);
        effects_setPaused(1);
        sceneUpdate_setRunning(0);
        first = false;
    }
    if (!screenFade_isBusy())
        field->setNext(nextField());
    if (f84 > 0.0f) {
        f84 *= 0.985f;
        cameras_getCurrent()->f84 = f84;
    }
    return 0;
}

inline void StageLeaving::fadeOut()
{
    simd::Octaword area, norma, tutorial, text, gallery;    /* matching device: as in StageClearing::nextField */
    if (isCommandCopied(area, NAME32("changeArea"))) {
        if (stage_isSnakeGame()) {
            screenFade_toBlack(mgsCodec_isNextArea(command.area) ? 1.0f : 0.2f);
            return;
        }
        screenFade_toBlack(0.2f);
        f84 = cameras_getCurrent()->f84;
        if (music_changesInArea(command.area))
            music_fadeTo(0.0f, 0.2f);
        return;
    }
    if (stage_isSnakeGame())
        return;
    if (isCommand(norma = NAME32("enterNorma")))
        return;
    if (isCommand(tutorial = NAME32("enterTutorial")) && command.mode == 1)
        return;
    screenFade_startWipe();
    text = NAME32("COM2_SYS_Warp_in3");
    sound_play(text);
    if (endsMusic(text, gallery))
        music_fadeTo(0.0f, 1.0f);
}

inline Field *StageLeaving::nextField()
{
    simd::Octaword text, other; /* matching device: as in StageClearing::nextField */
    if (isCommandCopied(text, NAME32("changeArea"))) {
        if (stage_isSnakeGame() && mgsCodec_isNextArea(command.area))
            return MGSCodecScene_create();
        return createAreaScene(command.area, command.place);
    }
    playStatus_endStage();
    if (isCommand(text = NAME32("enterNorma"))) {
        music_endAll();
        return createStageStartScene(command.stage, command.mode);
    }
    if (isCommand(text = NAME32("enterTutorial"))) {
        music_endAll();
        s32 music = AreaInfo_getTutorialCostume(findArea(&command.stage));
        if (music)
            music_loadCostume(music);
        return createStageScene(command.stage, command.mode);
    }
    if (isCommand(text = NAME32("quitStage"))) {
        music_endAll();
        other = NAME32("travel_a");
        return createStageScene(other, 0);
    }
    if (isCommand(other = NAME32("restartStage"))) {
        music_endAll();
        const simd::Octaword &area = findArea(stage_getAreaName())->stage->areas->name;
        void *table = getStageValues();
        text = NAME32("game_mode");
        return createStageScene(area, Variables_getNumber(table, text));
    }
    return screenField();
}

#ifdef VERSION_SCPS_15096
#define SCREEN(field) (field)
#else
#define SCREEN(field) LoadScreen_create(field)
#endif

/* The command was "breakGame". */
inline Field *StageLeaving::screenField()
{
    const simd::Octaword *screen = &command.screen;
    simd::Octaword text, other; /* matching device: as in StageClearing::nextField */
    if (isScreenOf(text = NAME32("gallery_")))
        return gallery_createScene(*screen, 0);
    music_endAll();
    if (isScreenLate(text = NAME32("fortune")))
        return SCREEN(FortuneScene_create());
    if (isScreen(text = NAME32("cinema")))
        return SCREEN(CinemaScene_create());
    if (isScreen(text = NAME32("apethrow")))
        return SCREEN(ApeThrowField_create());
    if (isScreen(text = NAME32("apefist")))
        return SCREEN(ApeFistField_create());
    if (isScreen(text = NAME32("mgs")))
        return MGSMCCheckScene_create();
    if (isScreen(text = NAME32("mgs_title")))
        return MGSTitleScene_create();
    if (isScreen(text = NAME32("title"))) {
        demo_resetSettings();
        if (gameProgress_isSurvival())
            playStatus_restoreStageStart();
        return titleField_create();
    }
    if (isScreenOf(text = NAME32("mpegdemo_"))) {
        Octaword_fromText(&other, (const char *)&command.screen + sizeof("mpegdemo_") - 1);
        return MpegDemoScene_create(other, 1, 0);
    }
    if (isScreenOf(other = NAME32("strdemo_"))) {
        Octaword_fromText(&text, (const char *)&command.screen + sizeof("strdemo_") - 1);
        return StrDemoScene_create(text, 1);
    }
    return savedGame_continue();
}

/* ---- What the player and the objects want while the stage runs ---- */

/* True if start or select was pressed. */
inline s32 StagePlaying::wantsPause()
{
    PadButtons *pad = &pads_states;
    if (game_buildKind == 0 && !(pad->held & 0x400))
        return 0;
    if (playerStatus.costume == 0 && !gameMode_isTutorial()) {
        s32 result = 0;
        if (pad->pressed & 2)
            goto wanted;
        if ((pad->pressed & 1) == 0)
            return result;
    wanted:
        /* matching device: so that the 0 is there before the buttons are tested. */
        asm("li %0,1" : "+r"(result));
        return result;
    }
    if (pad->pressed & 2)
        return 1;
    s32 select = pad->pressed & 1;
    if (select)
        sound_play(copyOf(NAME32("COM2_SYS_Buzzer")));
    return 0;
}

inline StageState *StagePlaying::obeyCommand()
{
    simd::Octaword name = StageCommand::current().name;
    if (isEmpty(name))
        return 0;
    if (isSame(name, copyOf(NAME32("killPlayer"))))
        return StageDeath_create(field);
    if (isSame(name, copyOf(NAME32("clearStage"))))
        return StageClearing_create(field, true);
    if (isSame(name, copyOf(NAME32("clearStageDirect"))))
        return StageClearing_create(field, false);
    if (isSame(name, copyOf(NAME32("beginModelEvent"))))
        return StageModelEvent_create(field);
    if (isSameLate(name, copyOf(NAME32("beginGetyou"))))
        return StageCatching_create(field);
    if (isSame(name, copyOf(NAME32("beginDress"))))
        return StageDressing_create(field);
    if (isSame(name, copyOf(NAME32("openMonkeyCamera"))))
        return StageMonkeyCamera_create(field);
    if (isSame(name, copyOf(NAME32("changeArea"))) || isSame(name, copyOf(NAME32("enterNorma"))) ||
        isSame(name, copyOf(NAME32("enterTutorial"))) || isSame(name, copyOf(NAME32("quitStage"))) ||
        isSame(name, copyOf(NAME32("restartStage"))) || isSame(name, copyOf(NAME32("breakGame"))))
        return StageLeaving_create(field);
    return 0;
}

inline StageState *StageClearing::update() { return (this->*step)(); }
