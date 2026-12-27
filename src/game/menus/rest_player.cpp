/*
 * Everything that is on the screen of a stage: makes it, runs it, removes it, and brings it the changes of the lives, the chips
 * and the energy. The displays themselves are in status_display, status_energy and gadget_buttons.
 *
 * At the end are two functions for the films in a stage. They have nothing to do with the displays.
 */
#include "game/menus/gadget_buttons.h"
#include "game/menus/player_status.h"
#include "game/menus/rest_player.h"

typedef long Halves __attribute__((mode(V2DI)));

/* matching device: read directly, the compiler would load only the bytes that are stored. */
static inline s32 livesOf(const PlayerStatus *player) { return player->lives; }
static inline s32 chipsOf(const PlayerStatus *player) { return player->chips; }

struct Vibration;
struct TextureManager;
struct DisplayWindows;
struct StageMarks;
struct ProfileMark;

extern "C" {
extern StatusValues *statusValues;
extern PlayerStatus playerStatus;

/* What stageDisplays_create makes. */
extern GadgetButtons *stageDisplays_buttons;
extern StatusEnergy *stageDisplays_energy;
extern ChipCounter *stageDisplays_chips;
extern ShellDisplay *stageDisplays_shells;
extern LifeCounter *stageDisplays_lives;
extern MonkeyCounter *stageDisplays_monkeys;
extern Pointer *stageDisplays_pointer;
extern f32 stageDisplays_seconds;

/* The same objects once more, for everybody else. They keep their last value when the stage ends. */
extern GadgetButtons *gadgetButtons_instance;
extern StatusEnergy *D_006A3318;
extern ChipCounter *chipCounter;
extern ShellDisplay *shellDisplay;
extern LifeCounter *lifeCounter;
extern MonkeyCounter *monkeyCounter;

/* The displays that are made when they are first needed. */
extern SlingSight *slingSight __attribute__((weak));
extern RadarDisplay *radarDisplay __attribute__((weak));
extern RadarPicture *radarPicture __attribute__((weak));
extern SwimGauge *swimGauge __attribute__((weak));
extern RobotDisplay *robotDisplay __attribute__((weak));
extern CaughtNames *caughtNames __attribute__((weak));
extern CookieCrumbs *cookieCrumbs __attribute__((weak));
extern FreePlaySign *freePlaySign __attribute__((weak));
extern StageClock *stageClock;

extern s8 stageDisplaysTask_isMade;
extern StageDisplaysTask stageDisplaysTask;
extern const void *StageDisplaysTask_vtable[];
extern const void *SceneProcess_vtable[];    /* the table of its base class */
extern const void *MarkVisitor_vtable[], *MarkCounter_vtable[], *MarkCollector_vtable[];
extern const void *boss_PlaceVisitor_vtable[];    /* the table of the base class of MarkVisitor */

extern StageMarks *stagePlaceholders;
extern DisplayWindows *windowManager;
extern f32 game_pictureTime;              /* seconds for each frame */
extern b8 D_00635548;               /* the game stands still: the displays are drawn, but do not move */
extern u8 preference_hide_cockpit;               /* the displays are not drawn (probably for tests) */
extern const ProfileMark D_006EF958;    /* "UI" */

void *_Znwj(u32);
void _ZdlPv(void *);
s32 printf(const char *, ...);

s32 presentStage_countMonkeysToCatch();    /* how many the player still has to catch in this stage */
s32 player_hasAnyCostume();
bool gameProgress_isAt(const char *stage);  /* is the story at this stage? */
bool presentStage_isTravelStation();        /* the station has no counter for the monkeys */
s32 pauseMenu_isOpen();

void spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
TextureManager **getTexDb();
void TexDb_visitNames(TextureManager **);  /* only compares names, without an effect */
void WindowManager_construct(DisplayWindows *);   /* constructor: a list of 128 windows (probably) */
void WindowManager_closeAll(DisplayWindows *);   /* removes all of them */
void profiler_beginSection(const ProfileMark *, u32 color);     /* do nothing; once they probably measured the time */
void profiler_endSection(const ProfileMark *);

void StatusEnergy_construct(StatusEnergy *);
void StatusEnergy_destruct(StatusEnergy *);
void ChipCounter_construct(ChipCounter *);
void ChipCounter_destruct(ChipCounter *);
void ShellDisplay_construct(ShellDisplay *);
void ShellDisplay_destruct(ShellDisplay *);
void LifeCounter_construct(LifeCounter *);
void LifeCounter_destruct(LifeCounter *);
void MonkeyCounter_construct(MonkeyCounter *);
void MonkeyCounter_destruct(MonkeyCounter *);
void SlingSight_construct(SlingSight *);
void SlingSight_destruct(SlingSight *);
void RadarDisplay_construct(RadarDisplay *);
void RadarDisplay_destruct(RadarDisplay *);
void RadarPicture_construct(RadarPicture *);
void RadarPicture_destruct(RadarPicture *);
void SwimGauge_construct(SwimGauge *);
void SwimGauge_destruct(SwimGauge *);
void RobotDisplay_construct(RobotDisplay *);
void RobotDisplay_destruct(RobotDisplay *);
void CaughtNames_construct(CaughtNames *);
void CaughtNames_destruct(CaughtNames *);
void CookieCrumbs_construct(CookieCrumbs *);
void CookieCrumbs_destruct(CookieCrumbs *);
void FreePlaySign_construct(FreePlaySign *);
void FreePlaySign_destruct(FreePlaySign *);
void StageClock_construct(StageClock *);
void StageClock_destruct(StageClock *);

/* the pointer, see parts.h */
void MenuPointer_construct(Pointer *);
void MenuPointer_destruct(Pointer *);
#ifdef VERSION_SCPS_15096
void MenuPointer_load(Pointer *, s32 layer);
#else
void MenuPointer_load(Pointer *, s32 layer, const char *file, const char *node);
#endif
void MenuPointer_update(Pointer *);
void MenuPointer_draw(Pointer *);

/* made when first needed, as those above: the help while the player looks around, and the vibration of the controllers */
FirstPersonHelp *FirstPersonHelp_get(s32 remove);
Vibration *filmEffect_getInstance(s32 remove);
void FilmEffect_update(Vibration *);
void FilmEffect_draw(Vibration *);

void atexit(void (*atEnd)());    /* atexit */
void PlaceholderTable_visit(StageMarks *, MarkVisitor *);    /* shows all marks of the stage to it */
void boss_PlaceVisitor_destruct_base(MarkVisitor *);      /* the same as MarkVisitor_destruct */

void stageDisplays_destructTask();
void StageDisplaysTask_destruct(StageDisplaysTask *self);

/* ---- The numbers that the displays show --------------------------------------------------------------------------------- */

void StatusValues_construct_base(StatusValues *self)
{
    self->energyPerStock = 100;
    StatusValues_readPlayer(self);
}

void StatusValues_construct(StatusValues *self)
{
    self->energyPerStock = 100;
    StatusValues_readPlayer(self);
}

StatusValues *statusValues_get()
{
    return statusValues;
}

/* Called when a stage begins, before the displays are made. */
void statusValues_create()
{
    StatusValues *self = (StatusValues *)_Znwj(sizeof(StatusValues));
    StatusValues_construct(self);
    statusValues = self;
}

void statusValues_delete()
{
    _ZdlPv(statusValues);
    statusValues = 0;
}

void StatusValues_setChips(StatusValues *, s32 chips)
{
    if (chipCounter)
        ChipCounter_set(chipCounter, chips);
}

void StatusValues_addChips(StatusValues *, s32 chips)
{
    if (chipCounter)
        ChipCounter_add(chipCounter, chips);
}

/* The player won or lost a life. The message on the debug output expects a number, but does not get it. */
void StatusValues_setRestPlayer(StatusValues *, s32 lives)
{
    printf("-->setRestPlayer %d\n");
    if (lifeCounter)
        LifeCounter_add(lifeCounter, lives);
}

void StatusValues_setMonkeys(StatusValues *, s32 left)
{
    MonkeyCounter_set(monkeyCounter, left);
}

void StatusValues_setMonkeysUnused(StatusValues *, s32 left)
{
    MonkeyCounter_set(monkeyCounter, left);
}

/* The energy is shown in whole numbers. */
void StatusValues_setEnergy(StatusValues *, f32 energy)
{
    StatusEnergy_setEnergy(D_006A3318, (s32)energy);
}

/* The player takes a form: how long it lasts. */
void StatusValues_setFormTime(StatusValues *self, f32 seconds)
{
    self->formTime = seconds;
}

void StatusValues_setFormEnergy(StatusValues *, u8 atOnce, f32 energy)
{
    StatusEnergy_setFormEnergy(D_006A3318, atOnce, (s32)energy);
}

/* Also called when the player got a new stock, and once when the scene of a stage sets up the player anew (FieldScene_restart). */
void StatusValues_readPlayer(StatusValues *self)
{
    const PlayerStatus *player = &playerStatus;
    b8 *canTransform = (b8 *)&self->canTransform;
    self->lives = livesOf(player);
    self->energy = (s32)player->energy;
    self->formTimeLeft = player->items.costumeTimeLeft;
    self->chips = chipsOf(player);
    self->formEnergy = (s32)player->items.costumeEnergy;
    self->stocks = (s32)(player->items.costumeEnergyLimit * 0.01f);
    self->monkeysLeft = presentStage_countMonkeysToCatch();
    *canTransform = player_hasAnyCostume() || gameProgress_isAt("castle");
}

void StatusValues_setFormTimeLeft(StatusValues *self, f32 seconds)
{
    self->formTimeLeft = seconds;
    if (seconds < 0.0f)
        self->formTimeLeft = 0.0f;
}

/* Called in every frame in which the player draws the slingshot. */
void StatusValues_setSlingPower(StatusValues *, f32 power, f32 unused)
{
    SlingSight_setPower(SlingSight_get(0), power, unused);
}

void StatusValues_onSlingShot(StatusValues *, s32 shell)
{
    SlingSight_onShot(SlingSight_get(0), shell);
}

void StatusValues_setRadar(StatusValues *, s32 target, f32 opacity, f32 unused)
{
    RadarDisplay_set(RadarDisplay_get(0), target, opacity, unused);
}

void StatusValues_setRadarPicture(StatusValues *, s32 mode)
{
    RadarPicture_setMode(RadarPicture_get(0), mode, 1.0f);
}

/* ---- Making and deleting the displays ----------------------------------------------------------------------------------- */

/* Makes a display with its constructor and puts it into `slot`. */
#define MAKE(Type, slot)                                    \
    do {                                                    \
        Type *made = (Type *)_Znwj(sizeof(Type));           \
        Type##_construct(made);                             \
        slot = made;                                        \
    } while (0)

/* The same for a display that everybody else finds under another name. */
#define MAKE_SHARED(Type, slot, shared)                     \
    do {                                                    \
        Type *made = (Type *)_Znwj(sizeof(Type));           \
        Type##_construct(made);                             \
        slot = made;                                        \
        if (made)                                           \
            shared = made;                                  \
    } while (0)

#define DELETE(Type, slot)                                  \
    do {                                                    \
        Type *old = slot;                                   \
        if (old) {                                          \
            Type##_destruct(old);                           \
            _ZdlPv(old);                                    \
        }                                                   \
    } while (0)

static inline StageClock *getStageClock()
{
    if (!stageClock)
        MAKE(StageClock, stageClock);
    return stageClock;
}

/* The help begins closed and may be shown. */
static inline void resetHelp(FirstPersonHelp *help)
{
    help->isShown = false;
    help->blink = 0;
    help->isLocked = false;
}

/* Called when a stage begins. The displays are visible at once or fade in within 13 frames. */
void stageDisplays_create()
{
    spriteLayers_create(1, 0x20, 0);
    spriteLayers_create(3, 0x40, 0);
    spriteLayers_create(4, 0x40, 0);
    spriteLayers_create(5, 0x40, 0);
    spriteLayers_create(6, 0x20, 0);
    spriteLayers_create(7, 0x20, 0);
    TexDb_visitNames(getTexDb());

    MAKE_SHARED(StatusEnergy, stageDisplays_energy, D_006A3318);
    StatusEnergy_fadeTo(stageDisplays_energy, 1.0f, 0.08f);

    GadgetButtons *buttons = (GadgetButtons *)_Znwj(sizeof(GadgetButtons));
    GadgetButtons_construct(buttons);
    stageDisplays_buttons = buttons;
    if (buttons)
        gadgetButtons_instance = buttons;
    GadgetButtons_fadeTo(stageDisplays_buttons, 1.0f, 0.08f);

    MAKE_SHARED(ChipCounter, stageDisplays_chips, chipCounter);
    MAKE_SHARED(ShellDisplay, stageDisplays_shells, shellDisplay);
#ifdef VERSION_SCPS_15096
    /* matching device: s2 stays free until the clock is made. */
    register s32 scratch asm("s2");
    asm volatile("" : "=r"(scratch));
#endif
    MAKE_SHARED(LifeCounter, stageDisplays_lives, lifeCounter);
    MAKE_SHARED(MonkeyCounter, stageDisplays_monkeys, monkeyCounter);

    Pointer *pointer = (Pointer *)_Znwj(sizeof(Pointer));
    MenuPointer_construct(pointer);
    stageDisplays_pointer = pointer;
#ifdef VERSION_SCPS_15096
    MenuPointer_load(pointer, 1);
#else
    MenuPointer_load(pointer, 1, "/static", "ui_static");
#endif

    resetHelp(FirstPersonHelp_get(0));
    SlingSight_setPower(SlingSight_get(0), 0.0f, 0.0f);
    RadarDisplay_set(RadarDisplay_get(0), RADAR_OFF, 0.0f, 0.0f);
    SwimGauge_show(SwimGauge_get(0), 0.0f);
    RobotDisplay *robot = RobotDisplay_get(0);
    RobotDisplay_showTarget(robot, 0.0f, 0.0f, 0.0f);
    RobotDisplay_showBoost(robot, 0.0f);
    RadarPicture_reset(RadarPicture_get(0));
    CaughtNames_get(0);
    CookieCrumbs_get(0);
    FreePlaySign_get(0);
    getStageClock();
    filmEffect_getInstance(0);
    StatusEnergy_reset(stageDisplays_energy);
    GadgetButtons_readCostume(stageDisplays_buttons);
}

/* Called when a stage ends. */
void stageDisplays_delete()
{
    GadgetButtons_closeReel(stageDisplays_buttons, 1);
    GadgetButtons *buttons = stageDisplays_buttons;
    if (buttons) {
        GadgetButtons_destruct(buttons);
        _ZdlPv(buttons);
    }
    DELETE(StatusEnergy, stageDisplays_energy);
    DELETE(ChipCounter, stageDisplays_chips);
    DELETE(ShellDisplay, stageDisplays_shells);
    DELETE(LifeCounter, stageDisplays_lives);
    DELETE(MonkeyCounter, stageDisplays_monkeys);
    Pointer *pointer = stageDisplays_pointer;
    if (pointer) {
        MenuPointer_destruct(pointer);
        _ZdlPv(pointer);
    }

    SlingSight_get(1);
    RadarDisplay_get(1);
    SwimGauge_get(1);
    FirstPersonHelp_get(1);
    RobotDisplay_get(1);
    RadarPicture_get(1);
    CaughtNames_get(1);
    CookieCrumbs_get(1);
    FreePlaySign_get(1);
    StageClock *clock = stageClock;
    if (clock) {
        StageClock_destruct(clock);
        _ZdlPv(clock);
        stageClock = 0;
    }
    if (!windowManager) {
        DisplayWindows *windows = (DisplayWindows *)_Znwj(0x1000);
        WindowManager_construct(windows);
        windowManager = windows;
    }
    WindowManager_closeAll(windowManager);
    filmEffect_getInstance(1);

    spriteLayers_delete(1);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(5);
    spriteLayers_delete(6);
    spriteLayers_delete(7);
}

/* The object that runs the displays; area_addProcesses puts it into the list of tasks of the stage. */
StageDisplaysTask *stageDisplays_getTask()
{
    if (!stageDisplaysTask_isMade) {
        stageDisplaysTask.vtable = StageDisplaysTask_vtable;
        stageDisplaysTask_isMade = true;
        atexit(stageDisplays_destructTask);
    }
    return &stageDisplaysTask;
}

/* At the end of the program. */
void stageDisplays_destructTask()
{
    StageDisplaysTask_destruct(&stageDisplaysTask);
}

/* ---- Marks for the films ------------------------------------------------------------------------------------------------ */

s32 filmLauncher_countMarks(const u128 *type)
{
    MarkCounter counter;
    counter.vtable = MarkCounter_vtable;
    counter.type = *type;
    counter.count = 0;
    PlaceholderTable_visit(stagePlaceholders, &counter);
    s32 count = counter.count;
    counter.vtable = MarkVisitor_vtable;
    boss_PlaceVisitor_destruct_base(&counter);
    return count;
}

s32 filmLauncher_collectMarks(const u128 *type, StageMark **marks)
{
    MarkCollector collector;
    collector.marks = marks;
    collector.vtable = MarkCollector_vtable;
    collector.type = *type;
    collector.count = 0;
    PlaceholderTable_visit(stagePlaceholders, &collector);
    s32 count = collector.count;
    collector.vtable = MarkVisitor_vtable;
    boss_PlaceVisitor_destruct_base(&collector);
    return count;
}

/* ---- Displays that are made when they are first asked for ---------------------------------------------------------------- */

/* With `remove` the display is deleted, and the result is 0. If there is none, `remove` makes one, too. */
#define GET_DISPLAY(Type, slot)                             \
    Type *Type##_get(s32 remove)                            \
    {                                                       \
        Type *display = slot;                               \
        if (display && (u8)remove) {                        \
            Type##_destruct(display);                       \
            _ZdlPv(display);                                \
            slot = 0;                                       \
        } else if (!slot) {                                 \
            display = (Type *)_Znwj(sizeof(Type));          \
            Type##_construct(display);                      \
            slot = display;                                 \
        }                                                   \
        return slot;                                        \
    }

GET_DISPLAY(SlingSight, slingSight)
GET_DISPLAY(RadarDisplay, radarDisplay)
GET_DISPLAY(RadarPicture, radarPicture)
GET_DISPLAY(SwimGauge, swimGauge)
GET_DISPLAY(RobotDisplay, robotDisplay)
GET_DISPLAY(CaughtNames, caughtNames)
GET_DISPLAY(CookieCrumbs, cookieCrumbs)
GET_DISPLAY(FreePlaySign, freePlaySign)

/* ---- The task ----------------------------------------------------------------------------------------------------------- */

void StageDisplaysTask_delete(StageDisplaysTask *self)
{
    self->vtable = SceneProcess_vtable;
    _ZdlPv(self);
}

void StageDisplaysTask_destruct(StageDisplaysTask *self)
{
    self->vtable = SceneProcess_vtable;
}

/* Called every frame before StageDisplaysTask_run. The answer is not used. */
void StageDisplaysTask_askPauseMenu(StageDisplaysTask *)
{
    pauseMenu_isOpen();
}

/* The second half of the drawing, in the order from the back to the front (probably). */
static inline void drawFrontDisplays()
{
    MenuPointer_draw(stageDisplays_pointer);
    SwimGauge_draw(SwimGauge_get(0));
    /* The gauge makes room for the counter of the monkeys while that is in the picture. */
    SwimGauge *gauge = SwimGauge_get(0);
    gauge->y = MonkeyCounter_offsetY(stageDisplays_monkeys) - stageDisplays_monkeys->restY;
    RobotDisplay_draw(RobotDisplay_get(0));
    RadarPicture_draw(RadarPicture_get(0));
    CaughtNames_draw(CaughtNames_get(0));
    CookieCrumbs_draw(CookieCrumbs_get(0));
    FreePlaySign_draw(FreePlaySign_get(0));
    StageClock_draw(getStageClock());
    FirstPersonHelp_draw(FirstPersonHelp_get(0));
    RadarDisplay_draw(RadarDisplay_get(0));
    SlingSight_draw(SlingSight_get(0));
}

/* Every frame of a stage: moves all displays, then draws them. While the game stands still it only draws. */
void StageDisplaysTask_run(StageDisplaysTask *)
{
    profiler_beginSection(&D_006EF958, 0x80000080);
    if (D_00635548) {
        if (!preference_hide_cockpit) {
            GadgetButtons_draw(stageDisplays_buttons);
            ChipCounter_draw(stageDisplays_chips);
            ShellDisplay_draw(stageDisplays_shells);
            LifeCounter_draw(stageDisplays_lives);
            if (!presentStage_isTravelStation())
                MonkeyCounter_draw(stageDisplays_monkeys);
            StatusEnergy_draw(stageDisplays_energy);
            drawFrontDisplays();
        }
    } else {
        GadgetButtons_update(stageDisplays_buttons);
        ChipCounter_update(stageDisplays_chips);
        ShellDisplay_update(stageDisplays_shells);
        LifeCounter_update(stageDisplays_lives);
        StatusEnergy_update(stageDisplays_energy, 0.0f);
        SwimGauge_update(SwimGauge_get(0));
        RobotDisplay_update(RobotDisplay_get(0));
        RadarPicture_update(RadarPicture_get(0));
        if (!presentStage_isTravelStation())
            MonkeyCounter_update(stageDisplays_monkeys);
        MenuPointer_update(stageDisplays_pointer);
        FilmEffect_update(filmEffect_getInstance(0));
        FilmEffect_draw(filmEffect_getInstance(0));
        CaughtNames_update(CaughtNames_get(0));
        CookieCrumbs_update(CookieCrumbs_get(0));
        FreePlaySign_update(FreePlaySign_get(0));
        StageClock_update(getStageClock());
        FirstPersonHelp_update(FirstPersonHelp_get(0));
        RadarDisplay_update(RadarDisplay_get(0));
        SlingSight_update(SlingSight_get(0));
        if (!preference_hide_cockpit) {
            GadgetButtons_draw(stageDisplays_buttons);
            ChipCounter_draw(stageDisplays_chips);
            ShellDisplay_draw(stageDisplays_shells);
            LifeCounter_draw(stageDisplays_lives);
            StatusEnergy_draw(stageDisplays_energy);
            if (!presentStage_isTravelStation())
                MonkeyCounter_draw(stageDisplays_monkeys);
            drawFrontDisplays();
        }
        stageDisplays_seconds += game_pictureTime;
    }
    profiler_endSection(&D_006EF958);
}

/* ---- The search for marks ------------------------------------------------------------------------------------------------ */

/* A mask with ones for all bytes of the type that are not empty. Empty bytes of the wanted type do not count in the search. */
static inline Halves filledBytes(u128 type)
{
    Halves filled;
    /* matching device: the builtin would first load the zero into a register. */
    asm("pceqb %0,%1,$0" : "=r"(filled) : "r"(type));
    asm("pceqb %0,%1,$0" : "=r"(filled) : "r"(filled));
    return filled;
}

/* 1 if all four words of the comparison are equal. */
static inline s32 allEqual(u128 equal)
{
    s32 all;
    /* matching device: the three instructions in one piece. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(all) : "r"(equal));
    return all;
}

void MarkVisitor_delete(MarkVisitor *self)
{
    self->vtable = boss_PlaceVisitor_vtable;
    _ZdlPv(self);
}

void MarkVisitor_destruct(MarkVisitor *self)
{
    self->vtable = boss_PlaceVisitor_vtable;
}

/* Called for every mark of the stage. */
void MarkVisitor_visit(MarkVisitor *self, StageMark *mark)
{
    typedef void (*Take)(MarkVisitor *, StageMark *);
    if (!mark->isUnused)
        ((Take)self->vtable[3])(self, mark);
}

void MarkCounter_delete(MarkCounter *self)
{
    self->vtable = boss_PlaceVisitor_vtable;
    _ZdlPv(self);
}

void MarkCounter_destruct(MarkCounter *self)
{
    self->vtable = boss_PlaceVisitor_vtable;
}

void MarkCounter_take(MarkCounter *self, StageMark *mark)
{
    /* matching device: the fixed registers, and the empty asm that keeps this load the first. */
    register u128 wanted asm("$15") = self->type;
    asm volatile("" : "+r"(wanted));
    Halves type = (Halves)mark->type;
    type = __builtin_mips5900_pand(type, filledBytes(wanted));
    register u128 equal asm("$15");
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(type), "r"(wanted));
    if (allEqual(equal))
        self->count++;
}

void MarkCollector_delete(MarkCollector *self)
{
    self->vtable = boss_PlaceVisitor_vtable;
    _ZdlPv(self);
}

void MarkCollector_destruct(MarkCollector *self)
{
    self->vtable = boss_PlaceVisitor_vtable;
}

void MarkCollector_take(MarkCollector *self, StageMark *mark)
{
    /* matching device: the fixed registers, and the empty asm that keeps this load the first. */
    register u128 wanted asm("$14") = self->type;
    asm volatile("" : "+r"(wanted));
    Halves type = (Halves)mark->type;
    type = __builtin_mips5900_pand(type, filledBytes(wanted));
    register u128 equal asm("$14");
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(type), "r"(wanted));
    if (allEqual(equal)) {
        self->marks[self->count] = mark;
        self->count++;
    }
}

}
