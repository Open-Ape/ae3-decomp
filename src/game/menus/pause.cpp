/*
 * The pause menu: its steps, its pages and the rings of choices in them. include/game/menus/pause.h describes the parts and
 * the way through the menu.
 */
#include "game/menus/pause.h"
#include "game/menus/edition.h"
#include "demo_disc.h"
#include "mmi.h"
#include "m2c_ee_packed.h"

struct StatusEnergy;    /* the display of the energy, status_energy.h */
struct GadgetButtons;   /* the display of the gadgets on the four buttons, gadget_buttons.h */
struct NamedValues;     /* a table of named values, parts.h */
struct UiLoader {};     /* finds the data of layouts; it has no members */
struct TextWindows {    /* the 128 windows with texts */
    u8 pad00[0x1000];
};
struct ScenePicture;

/* The counters of the player and the stage, as far as the display shows them. */
struct StageCounters {
    u8 lives;
    u8 monkeysLeft;
    u8 pad02[4];
    u16 coins;                      /* 0x06 */
};

/* Bits of Layout_setFlags: 8 draws a layout in this frame, 4 always. */
enum { DRAW_ALWAYS = 4, DRAW_NOW = 8 };

extern "C" {
void *_Znwj(u32);
void _ZdlPv(void *);
s32 int_abs(s32) asm("abs");
s32 sprintf(char *, const char *, ...);
s32 strcmp(const char *, const char *) throw();
s32 strncmp(const char *, const char *, u32) throw();
s32 abs(s32);                             /* abs */
void atexit(void (*)());                     /* atexit */

/* The displays of the game, which come back in front of some pages: opacity, change for each frame. */
extern StatusEnergy *D_006A3318;
extern GadgetButtons *gadgetButtons_instance;
void StatusEnergy_fadeTo(StatusEnergy *, f32 opacity, f32 speed);
void GadgetButtons_fadeTo(GadgetButtons *, f32 opacity, f32 speed);
void StatusEnergy_enlargeQuickIcon(StatusEnergy *, s32);           /* its sign of the quick costume jumps */
s32 GadgetButtons_getReelState(GadgetButtons *);                 /* ReelState: is the choice of a gadget open? */
void GadgetButtons_closeReel(GadgetButtons *, s32);           /* closes that choice */

/* The scene behind the menu. */
void pauseMenu_filterPicture();                               /* takes a still picture of it (probably) */
void pauseMenu_drawGrey(s32 frames);                     /* draws the still picture, changed the more the longer the menu is open */
void Scene_setHidden(ScenePicture *, s32 on);
ScenePicture **getSceneManager();
ScenePicture *SceneManager_getFirst(ScenePicture **);

/* The stage. */
const simd::Octaword *stage_getAreaName();              /* the name of the present stage */
u8 stage_isSnakeGame();                                 /* the present stage is the one with the hero of another game, which has a
                                                       pause menu of its own: the next five functions */
void mgsPause_create();
void mgsPause_destroy();
void mgsPause_open();
s32 mgsPause_isOpen();
void mgsPause_update();
s32 presentStage_isTravelStation();                                /* the stage is of the kind "travel": where the player chooses stages */
s32 gameMode_isTutorial();                                /* game_mode is 1 or 2 */
s32 gameMode_isTimeAttack();                                /* game_mode is 3 */
s32 gameMode_isFreePlay();                                /* game_mode is 4 */
s32 gameProgress_isSurvival();                                /* the stage is "survival" */
void stageCommand_quitStage();                               /* asks for the end of the stage: "quitStage" */
void stageCommand_restartStage();                               /* "restartStage" */
void stageCommand_breakGame(const simd::Octaword &next);     /* "breakGame", then the scene `next` */
StageCounters *statusValues_get();
extern s32 language_current;                              /* Edition */
extern b8 language_isEuropean;                               /* it is one of the European languages */
extern b8 D_00635548;                               /* the menu does nothing at the moment */

/* Named values, parts.h. */
NamedValues *getGameValues() throw();
s32 Variables_getNumber(NamedValues *, const simd::Octaword &name);
void Variables_setNumber(NamedValues *, const simd::Octaword &name, s32 value);
simd::Octaword Variables_getText(NamedValues *, const simd::Octaword &name) throw();

/* The step. */
void StepRunner_construct(PauseStep *);                    /* constructor */
void StepRunner_destruct(PauseStep *);                    /* destructor */
void StepRunner_run(PauseStep *);
void StepRunner_start(PauseStep *, void (*first)());
void StepRunner_stop(PauseStep *);
s32 StepRunner_cycleUpInt(PauseStep *, s32 value, s32 change, s32 most, s32 wrapped);
s32 StepRunner_cycleDownInt(PauseStep *, s32 value, s32 change, s32 least, s32 wrapped);

/* Layouts and the pointer, parts.h. */
extern UiLoader *boss_cutinLoader;
UiLoader *getLayoutFinder();                          /* makes it when it is needed and returns it */
UiLayout::UiLayoutData *LayoutFinder_find(UiLoader *, const char *name, const char *file, const char *node);
void Layout_visitPictures(UiLayout *);
void Layout_setFile(UiLayout *, UiLayout::UiLayoutData *);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_setPictureFlags(UiLayout *, s32 part, u32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, u32 flags);
void Layout_setOpacity(UiLayout *, f32 opacity, u8);
void Layout_setColor(UiLayout *, f32 r, f32 g, f32 b);
void Layout_setTextureMode(UiLayout *, s32 mode);
void Layout_setPictureBlend(UiLayout *, s32 part, s32 blend);
void Layout_setGrowPoint(UiLayout *, f32 x, f32 y);       /* the center for scaling */
s32 Layout_findPictureOrFirst(UiLayout *, const char *name);
void Layout_setOffset(UiLayout *, f32 x, f32 y);
void Layout_setPictureOffset(UiLayout *, s32 part, f32 x, f32 y);
u128 Layout_getPicturePoint(UiLayout *, s32 part, s32 corner);
void Layout_setFrame(UiLayout *, f32 time);
void Layout_setPlaceFrame(UiLayout *, f32 time);           /* the three tracks of the animation: turn, */
void Layout_setTextureFrame(UiLayout *, f32 time);           /* picture, */
void Layout_setPictureTextureFrame(UiLayout *, s32 part, f32 time); /* (the picture of one part: digits) */
void Layout_setScaleFrame(UiLayout *, f32 time, f32 x, f32 y); /* and size */
void Layout_setPictureScale(UiLayout *, s32 part, f32 x, f32 y);
void Layout_stretchHeight(UiLayout *, f32 shown, f32 stretch); /* unfolds it from its middle line */
void MenuPointer_construct(Pointer *);
void MenuPointer_destruct(Pointer *);
#ifdef VERSION_SCPS_15096
void MenuPointer_load(Pointer *, s32 layer);
#else
void MenuPointer_load(Pointer *, s32 layer, const char *file, const char *node);
#endif
void MenuPointer_show(Pointer *, s32 on);
void MenuPointer_moveTo(Pointer *, f32 x, f32 y, f32 speed);
void MenuPointer_fadeTo(Pointer *, f32 opacity, f32 speed);
void MenuPointer_update(Pointer *);
void MenuPointer_draw(Pointer *);

/* The windows with texts. */
extern TextWindows *windowManager __attribute__((weak));
void WindowManager_construct(TextWindows *);                  /* constructor */
s32 WindowManager_open(TextWindows *, s32 kind, s32 layer);
void WindowManager_close(TextWindows *, s32 window);      /* frees one */
void WindowManager_showMessage(TextWindows *, s32 window, const char *file, const char *key, const simd::Octaword &style);
s32 WindowManager_getText(TextWindows *, s32 window);       /* its text, a handle */
void WindowManager_setTextPlace(TextWindows *, s32 window, s128 place);
void *SHandle_h2p(s32 text);
void TextLabel_setLetterDelay(void *text, s32 frames);         /* the time for each letter; 0 shows all at once */

/* Models. */
void Model_clear(MenuModel *);                    /* frees it */
void Matrix_construct(ModelMatrix *);                  /* constructor */
MenuModel *screenModels_create(const simd::Octaword &name, const ModelMatrix &place);     /* makes it */
void Animator_setMotionByName(void *animator, const simd::Octaword &animation);
const simd::Octaword *playerCar_getModelName();              /* the name of the car's model; there are several cars */
void *screenModels_getCamera();                              /* the camera */
u128 Model_getPosition(MenuModel *);                    /* its position */
u128 SceneCamera_toScreen(void *camera, u128 position);    /* the place on the screen, -1 to 1 */

/* What this file keeps between two frames; the pages have their own opacities. */
extern s32 D_006925D0;                              /* set to 0 with the options, not read here */
extern u8 D_006925D8[4];                            /* cleared at the start of the program, not used here */
extern f32 D_0073FE64;                              /* follows pauseGadgets_opacity, not read here */
extern f32 pauseQuit_opacity, pauseCostumes_opacity, pauseGadgets_opacity, pauseTitle_opacity;
extern f32 pauseGadgetsClose_speed;
extern u8 pauseGadgetsClose_isRising, pauseGadgetsClose_wasRising, pauseGadgetsClose_isGone;
extern f32 pauseGadgetsLeave_speed;
extern u8 pauseGadgetsLeave_isRising, pauseGadgetsLeave_wasRising;
extern f32 pauseGadgetsEnter_speed;
extern u8 pauseGadgetsEnter_isRising, pauseGadgetsEnter_wasRising;
extern s32 pauseOptions_captureStep;
extern s32 pauseGadgets_lastChoice, pauseCostumes_lastChoice;
extern u8 pauseQuit_restarts;
extern f32 pauseMainReturn_opacity, pauseMainReturn_timer;
extern f32 D_0073FEA4;                              /* moves like pauseMainReturn_opacity, not used */
extern f32 pauseMainLeave_opacity, pauseMainLeave_timer;
extern f32 D_0073FEB0;                              /* moves like pauseMainLeave_opacity, not used */
extern f32 pauseMainClose_frames, pauseMainClose_opacity;
extern s32 pauseMain_lastChoice;
extern s32 pauseMain_buzzerPause;
extern f32 pauseMainOpen_opacity;
extern f32 D_0073FECC;                              /* rises with pauseMainOpen_opacity, but by 0.05 in a frame; not used */
extern s8 pauseMenuTask_isMade;
extern PauseMenuTask pauseMenuTask;
extern const void *PauseMenuTask_vtable[];
extern const void *SceneProcess_vtable[];                    /* the table of its base class */

/* Tables. */
extern const char *pauseStatus_windowNames[STATUS_WINDOWS];     /* "apewin62", ..., "apewin00" */
/* A costume consists of up to three parts with a number at the end: "knight0", "knight1", ... */
extern s8 costumeRing_boyPieces[COSTUMES], costumeRing_girlPieces[COSTUMES];
extern const char *costumeRing_boyNames[COSTUMES], *costumeRing_girlNames[COSTUMES];

void pauseMenu_destructTask();
void pauseMenu_constructStatics(s32 construct, s32 priority);
}

/* The part "main_player" of the player and the player himself, as far as they are used here. */
struct MainPlayer {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual void virtual_14();
    virtual void virtual_18();
    virtual void takeGadget();      /* 0x1C: the gadget in the hand may be another one now (probably) */
};

struct PlayerObject {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual MainPlayer *query(u128 part);
};

extern "C" PlayerObject *getPlayer();
extern "C" simd::Octaword Octaword_fromText(const char *text) throw();

/* A text as a name of 16 bytes. */
#define NAME16(string) (*({ static const char constant[16] __attribute__((aligned(16))) = string; (const u128 *)constant; }))

/* One number of a vector. */
struct Point;

struct PointLane {
    Point *point;
    s32 lane;
    PointLane(Point *point_, s32 lane_) : point(point_), lane(lane_) {}
    operator f32() const;
};

struct Point {
    u128 quad;
    PointLane operator[](s32 lane) { return PointLane(this, lane); }
};

inline PointLane::operator f32() const
{
    u128 shifted;
    /* matching device: bring the lane into the low word with mtsab and qfsrv, as retail does for a lane with a number. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(lane * 4), "r"(point->quad));
    f32 value;
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

/* On: the scene stands still behind the menu as the picture that pauseMenu_filterPicture took (probably). */
static inline void holdScene(s32 on)
{
    Scene_setHidden(SceneManager_getFirst(getSceneManager()), on);
}

/* The menu is over: the displays of the game come back and the scene moves again. */
static inline void finishClosing()
{
    goTo(pauseMenu_waitForRequest);
    StatusEnergy *energy = D_006A3318;
    pauseMenu_request = PAUSE_CLOSED;
    StatusEnergy_fadeTo(energy, 1.0f, 0.08f);
    GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.08f);
    holdScene(0);
}

/* A bar has arrived where it should be. */
static inline b8 hasArrived(const SlidingBar *bar)
{
    s32 target = (s32)(bar->state.target * 100.0f);
    s32 level = (s32)(bar->level * 100.0f);
    return target == level;
}

/* The entry in front, or -1 while the ring turns: nothing can be chosen then. */
template <class Ring>
static inline s32 choiceOf(const Ring *ring)
{
    return ring->isTurning ? -1 : ring->chosen;
}

/* Sends the pointer to the middle of a part of a layout, with an offset. */
void pauseMenu_pointAt(UiLayout *layout, s32 part, s128 offset, f32 speed)
{
    Point away, middle;
    /* matching device: take the address of the result before the call. */
    Point &place = middle;

    away.quad = (u128)offset;
    place.quad = Layout_getPicturePoint(layout, part, 4);
    MenuPointer_moveTo(pauseMenu_pointer, place[0] + away[0], place[1] + away[1], speed);
}

/* How many costumes the player has. */
s32 pauseMenu_countCostumes()
{
    s32 count = 0;
    if (playerStatus.items.costumes.state[1] == ITEM_OWNED)
        count++;
    if (playerStatus.items.costumes.state[2] == ITEM_OWNED)
        count++;
    if (playerStatus.items.costumes.state[3] == ITEM_OWNED)
        count++;
    if (playerStatus.items.costumes.state[4] == ITEM_OWNED)
        count++;
    if (playerStatus.items.costumes.state[5] == ITEM_OWNED)
        count++;
    if (playerStatus.items.costumes.state[6] == ITEM_OWNED)
        count++;
    if (playerStatus.items.costumes.state[7] == ITEM_OWNED)
        count++;
    return count;
}

/* ---- The page of the gadgets ------------------------------------------------------------------------------------------ */

/* SELECT in the game: opens the menu with the page of the gadgets. */
void pauseMenu_openGadgets()
{
    sound_play(NAME("COM3_NSYS_PauseScreen_Open"));
    StatusEnergy_fadeTo(D_006A3318, 0.0f, 0.08f);
    pauseMenu_filterPicture();
    goTo(pauseMenu_enterGadgets);
}

/* Moves the opacity of the page to its target. The steps get shorter, by the factor `slower` in each frame and once more when
 * the opacity has passed the target. The headline of the page takes over the value. `step` is the first part of the names
 * of the three variables that each step has for this. */
#define SWING(step, target, slower)                     \
    do {                                                \
        if (pauseGadgets_opacity > target) {            \
            pauseGadgets_opacity -= step##_speed;       \
            step##_isRising = false;                    \
        } else if (pauseGadgets_opacity < target) {     \
            pauseGadgets_opacity += step##_speed;       \
            step##_isRising = true;                     \
        }                                               \
        step##_speed *= slower;                         \
        if (step##_wasRising != step##_isRising)        \
            step##_speed *= 0.56f;                      \
        pauseTitle_opacity = pauseGadgets_opacity;      \
        u8 rising = step##_isRising;                    \
        step##_wasRising = rising;                      \
        D_0073FE64 = pauseGadgets_opacity;              \
    } while (0)

static inline PlayerStatus *playerState()
{
    return &playerStatus;
}

/* Draws the page; `chooses` shows the window with the text and the help for the page. */
static inline void updateGadgetPage(b8 chooses, const f32 &rings)
{
    PauseHelp_update(pauseMenu_help, false);
    PauseMonitor_update(pauseMenu_monitor, chooses);
    PauseGadgetHelp_update(pauseMenu_gadgetHelp, chooses);
    GadgetName_update(pauseMenu_gadgetName, pauseGadgets_opacity);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    GadgetRing_update(pauseMenu_gadgetRing, pauseGadgets_opacity, pauseGadgets_opacity);
    BlueRings_update(pauseMenu_blueRings, rings);
}

/* SELECT on the page of the gadgets: the page fades out, then the menu ends. */
void pauseMenu_closeFromGadgets()
{
    if (!pauseMenu_step.isStarted) {
        pauseGadgets_opacity = 1.0f;
        pauseGadgetsClose_speed = 0.2f;
        pauseGadgetsClose_isRising = true;
        pauseGadgetsClose_wasRising = true;
        MenuPointer_moveTo(pauseMenu_pointer, -1.0f, 0.5f, 0.02f);
        pauseMenu_step.isStarted = true;
        pauseGadgetsClose_isGone = false;
    }
    screen_ignoreDelay();
    if ((s32)(pauseGadgets_opacity * 1000.0f) == 0) {
        pauseGadgetsClose_isGone = true;
        holdScene(0);
        StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.08f);
        GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.08f);
    } else if (pauseGadgetsClose_isGone) {
        goTo(pauseMenu_waitForRequest);
        pauseMenu_request = PAUSE_CLOSED;
    }
    PauseHelp_update(pauseMenu_help, false);
    PauseGadgetHelp_update(pauseMenu_gadgetHelp, false);
    PauseMonitor_update(pauseMenu_monitor, false);
    GadgetName_update(pauseMenu_gadgetName, pauseGadgets_opacity);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    GadgetRing_update(pauseMenu_gadgetRing, pauseGadgets_opacity, pauseGadgets_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseQuit_opacity);
    SWING(pauseGadgetsClose, 0.0f, 0.94f);
}

/* START on the page of the gadgets: the page fades out, then the first page comes back. */
void pauseMenu_leaveGadgets()
{
    if (!pauseMenu_step.isStarted) {
        pauseGadgets_opacity = 1.0f;
        pauseGadgetsLeave_speed = 0.2f;
        pauseGadgetsLeave_isRising = true;
        pauseGadgetsLeave_wasRising = true;
        MenuPointer_moveTo(pauseMenu_pointer, -1.0f, 0.5f, 0.02f);
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    if ((s32)(pauseGadgets_opacity * 1000.0f) == 0)
        goTo(pauseMenu_returnToMain);
    updateGadgetPage(false, pauseQuit_opacity);
    SWING(pauseGadgetsLeave, 0.0f, 0.94f);
}

/* The player has the gadget at this place of the ring. While the ring turns, `place` is -1 and the test reads the word in front
 * of the object; the callers do nothing then in any case. */
static inline b8 hasGadget(s32 place)
{
    return pauseMenu_gadgetRing->owned[place] == ITEM_OWNED;
}

/* matching device: reach the buttons from the start of the state, the index first. */
static inline s32 &gadgetOnButton(PlayerStatus *player, s32 button)
{
    return *(s32 *)((u8 *)player + (button << 2) + 0x6C);
}

/* matching device: keep the second address of the items in t5 for the last two exchanges. */
static inline PlayerItems *forLastButtons(PlayerItems *view, s32 button)
{
    register PlayerItems *items asm("t5") = view;
    asm("" : : "r"(items), "r"(button));
    return items;
}

/* Puts a gadget on the button that went down. If it was on another button, the two change places, so that every gadget is on
 * one button only. The gadget in the hand stays the same: its button is looked for again. */
static inline __attribute__((always_inline)) void assignGadget(const PadState *pad, s32 gadget)
{
    PlayerStatus *player = &playerStatus;
    s32 button = 2;
    if (pressed(pad, PAD_SQUARE))
        button = 2;
    else if (pressed(pad, PAD_TRIANGLE))
        button = 3;
    else if (pressed(pad, PAD_CIRCLE))
        button = 0;
    else if (pressed(pad, PAD_CROSS))
        button = 1;

    if (gadget >= 10)
        gadget -= 10;
    PlayerItems *items = &player->items;
    s32 inHand = items->buttons[player->selected];
    s32 old = items->buttons[button];
    PlayerItems *view;
    if (button != 0 && gadget == player->items.buttons[0]) {
        player->items.buttons[0] = old;
        items->buttons[button] = gadget;
    } else if (button != 1 && gadget == player->items.buttons[1]) {
        player->items.buttons[1] = old;
        items->buttons[button] = gadget;
    } else if (button != 3 && ({
        /* matching device: calculate the address of the items again for the last two buttons. */
        asm("" : "+r"(player) : "r"(button));
        view = &player->items;
        gadget == player->items.buttons[3];
    })) {
        view = forLastButtons(view, button);
        player->items.buttons[3] = old;
        view->buttons[button] = gadget;
    } else if (button != 2 && (view = &player->items, gadget == player->items.buttons[2])) {
        view = forLastButtons(view, button);
        player->items.buttons[2] = old;
        view->buttons[button] = gadget;
    } else {
        gadgetOnButton(player, button) = gadget;
    }
    /* matching device: the gadget in the hand stays in a3. */
    asm("" : : "r"(inHand));
    for (s32 i = 0; i < 4; ++i) {
        s32 offset = i << 2;
        /* matching device: retail calculates each address from the index; without this the compiler steps a pointer. */
        asm("" : "+r"(offset));
        if (inHand == *(s32 *)((u8 *)player + offset + 0x6C))
            player->selected = (Button)i;
    }
}

/* The player turns the ring of gadgets. The text and the name follow the gadget in front. One of the four buttons on the
 * right puts it there; START goes back to the first page, SELECT back to the game. */
void pauseMenu_chooseGadget()
{
    PauseStep *step = &pauseMenu_step;
    if (!step->isStarted) {
        pauseGadgets_lastChoice = -1;
        step->isStarted = true;
    }
    /* matching device: one more use of the address of the step, so that it gets s2 and the choice s3. */
    asm("" : : "r"(step));
    screen_ignoreDelay();
    updateGadgetPage(true, pauseGadgets_opacity);
    pauseGadgets_opacity = StepRunner_increase(step, pauseGadgets_opacity, 0.08f, 1.0f);
    GadgetRing_readInput(pauseMenu_gadgetRing);

    s32 choice = choiceOf(pauseMenu_gadgetRing);
    if (pauseGadgets_lastChoice != choice) {
        if (hasGadget(choice)) {
            switch (choice) {
            case PAUSE_NET: PauseMonitor_showText(pauseMenu_monitor, "GADGET_NET"); break;
            case PAUSE_RADAR: PauseMonitor_showText(pauseMenu_monitor, "GADGET_RADAR"); break;
            case PAUSE_HOOP: PauseMonitor_showText(pauseMenu_monitor, "GADGET_HOOP"); break;
            case PAUSE_SLINGSHOT: PauseMonitor_showText(pauseMenu_monitor, "GADGET_SHOOTER"); break;
            case PAUSE_CAR: PauseMonitor_showText(pauseMenu_monitor, "GADGET_CAR"); break;
            case PAUSE_FLYER: PauseMonitor_showText(pauseMenu_monitor, "GADGET_FLYER"); break;
            case PAUSE_CLUB:
            case 7:
            case 8:
            case 9: PauseMonitor_showText(pauseMenu_monitor, "GADGET_STUN"); break;
            }
        }
        if (hasGadget(choice))
            GadgetName_show(pauseMenu_gadgetName, choice, false);
    }
    pauseGadgets_lastChoice = choice;
    PadState *pad = &pads_states[0];
    if (choice == -1)
        return;

    if (pressed(pad, PAD_START)) {
        sound_play(NAME("COM3_NSYS_OK"));
        goTo(pauseMenu_leaveGadgets);
    } else if (pressed(pad, PAD_SELECT)) {
        sound_play(NAME("COM3_NSYS_OK"));
        sound_play(NAME("COM3_NSYS_PauseScreen_Close"));
        goTo(pauseMenu_closeFromGadgets);
    } else if ((pressed(pad, PAD_SQUARE) | pressed(pad, PAD_TRIANGLE) | pressed(pad, PAD_CIRCLE) | pressed(pad, PAD_CROSS)) &&
               hasGadget(choice)) {
        sound_play(NAME("COM2_SYS_GaChaMeka_Change"));
        assignGadget(pad, choice + 1);
        getPlayer()->query(NAME16("main_player"))->takeGadget();
    }
}

/* Puts the gadget in the player's hand in front and fades the page in. The buttons of the game are shown with it. */
void pauseMenu_enterGadgets()
{
    if (!pauseMenu_step.isStarted) {
        PlayerItems *items = &playerState()->items;
        pauseGadgetsEnter_speed = 0.16f;
        D_0073FE64 = 0.0f;
        pauseGadgets_opacity = 0.0f;
        pauseTitle_opacity = 0.0f;
        pauseGadgetsEnter_isRising = true;
        pauseGadgetsEnter_wasRising = true;
        GadgetRing_open(pauseMenu_gadgetRing, items->buttons[playerState()->selected] - 1);
        PauseTitle_setPage(pauseMenu_title, PAUSE_GADGETS);
        GadgetName_show(pauseMenu_gadgetName, items->buttons[playerState()->selected] - 1, true);
        GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.08f);
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    if ((s32)(pauseGadgets_opacity * 1000.0f) == 1000) {
        holdScene(1);
        goTo(pauseMenu_chooseGadget);
    }
    updateGadgetPage(true, pauseGadgets_opacity);
    SWING(pauseGadgetsEnter, 1.0f, 0.92f);
}

/* ---- The page of the options ------------------------------------------------------------------------------------------ */

static inline void updateOptions()
{
    OptionsMenu_draw(pauseMenu_options);
    OptionsMenu_update(pauseMenu_options);
}

/* START in the options: they fade out, then the menu ends. */
void pauseMenu_closeFromOptions()
{
    if (!pauseMenu_step.isStarted) {
        OptionsMenu_close(pauseMenu_options);
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    updateOptions();
    if (OptionsMenu_isClosed(pauseMenu_options))
        finishClosing();
}

/* The options fade out, then the first page comes back. */
void pauseMenu_leaveOptions()
{
    if (!pauseMenu_step.isStarted) {
        OptionsMenu_close(pauseMenu_options);
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    updateOptions();
    if (OptionsMenu_isClosed(pauseMenu_options))
        goTo(pauseMenu_returnToMain);
}

/* The shape of the screen, on the page OPTIONS_SCREEN, changes how the picture looks: the scene behind the menu has to be taken
 * again. */
static inline b8 changesPicture(const OptionsMenu *options)
{
    return (options->page == OPTIONS_SCREEN) & (options->row == SCREEN_SHAPE);
}

/* Hands the input to the options menu. After a setting that changes the picture, three frames pass without input: the scene
 * runs, a new still picture is taken, the scene is held again. */
void pauseMenu_runOptions()
{
    if (!pauseMenu_step.isStarted) {
        pauseOptions_captureStep = 0;
        pauseMenu_step.isStarted = true;
    }
    updateOptions();
    screen_ignoreDelay();
    switch (pauseOptions_captureStep) {
    case 0:
        break;
    case 1:
        holdScene(0);
        pauseOptions_captureStep++;
        break;
    case 2:
        pauseMenu_filterPicture();
        pauseOptions_captureStep++;
        break;
    case 3:
        holdScene(1);
        pauseOptions_captureStep = 0;
        break;
    }
    if (pauseOptions_captureStep != 0)
        return;

    PadState *pad = &pads_states[0];
    s32 four = 4;
    if (MenuKeys_get(menuKeys, 0) == MENU_ACCEPT) {
        if (OptionsMenu_accept(pauseMenu_options)) {
            sound_play(NAME("COM3_NSYS_OK"));
            goTo(pauseMenu_leaveOptions);
        }
        /* matching device: keep the address of the pad and the four in registers across the first call. */
        asm("" : "+r"(pad) : "r"(four));
        /* The last line of a page puts its settings back to what they were at first (probably). */
        switch (pauseMenu_options->page) {
        case 1:
            if (pauseMenu_options->row == 5)
                pauseOptions_captureStep = 1;
            break;
        case 2:
            if (pauseMenu_options->row == four)
                pauseOptions_captureStep = 1;
            break;
        case 3:
            if (pauseMenu_options->row == four)
                pauseOptions_captureStep = 1;
            break;
        }
        return;
    }

    s32 one = 1;
    if (pressed(pad, PAD_START)) {
        /* matching device: the one is made in front of the branch. */
        asm("" : : "r"(one));
        sound_play(NAME("COM3_NSYS_OK"));
        sound_play(NAME("COM3_NSYS_PauseScreen_Close"));
        if (OptionsMenu_cancel(pauseMenu_options))
            goTo(pauseMenu_closeFromOptions);
    } else if (pressed(pad, PAD_SELECT)) {
        OptionsMenu_centerPicture(pauseMenu_options);
    } else if (MenuKeys_get(menuKeys, 0) == MENU_CANCEL) {
        if (OptionsMenu_cancel(pauseMenu_options))
            goTo(pauseMenu_leaveOptions);
    } else if (pressed(pad, PAD_L1) | pressed(pad, PAD_L2)) {
        OptionsMenu_previousPage(pauseMenu_options);
    } else if (pressed(pad, PAD_R1) | pressed(pad, PAD_R2)) {
        OptionsMenu_nextPage(pauseMenu_options);
    } else if (MenuKeys_get(menuKeys, 4) == one) {
        OptionsMenu_moveUp(pauseMenu_options);
    } else if (MenuKeys_get(menuKeys, 4) == MENU_DOWN) {
        OptionsMenu_moveDown(pauseMenu_options);
    } else if (MenuKeys_get(menuKeys, 4) == MENU_LEFT) {
        OptionsMenu_chooseLeft(pauseMenu_options);
        if (changesPicture(pauseMenu_options))
            pauseOptions_captureStep = one;
    } else if (MenuKeys_get(menuKeys, 4) == four) {
        OptionsMenu_chooseRight(pauseMenu_options);
        if (changesPicture(pauseMenu_options))
            pauseOptions_captureStep = 1;
    }
}

/* Opens the options menu and waits until it is visible. */
void pauseMenu_enterOptions()
{
    if (!pauseMenu_step.isStarted) {
        PauseMonitor_showText(pauseMenu_monitor, "");
        OptionsMenu_open(pauseMenu_options);
        OptionsMenu_showHelp(pauseMenu_options, false);
        pauseTitle_opacity = 0.0f;
        D_006925D0 = 0;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    updateOptions();
    if (OptionsMenu_getLayoutTime(pauseMenu_options, 0) >= 1.0f)
        goTo(pauseMenu_runOptions);
}

/* ---- The page of the costumes ----------------------------------------------------------------------------------------- */

/* Draws the page while it fades out. */
static inline void fadeOutCostumes()
{
    PauseHelp_update(pauseMenu_help, false);
    PauseMonitor_update(pauseMenu_monitor, false);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    CostumeName_update(pauseMenu_costumeName, pauseTitle_opacity);
    CostumeRing_update(pauseMenu_costumeRing, pauseCostumes_opacity, pauseCostumes_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseQuit_opacity);
    pauseCostumes_opacity = StepRunner_decrease(&pauseMenu_step, pauseCostumes_opacity, 0.08f, 0.0f);
    pauseTitle_opacity = StepRunner_decrease(&pauseMenu_step, pauseTitle_opacity, 0.16f, 0.0f);
}

/* START on the page of the costumes: the page fades out, then the menu ends. */
void pauseMenu_closeFromCostumes()
{
    if (!pauseMenu_step.isStarted) {
        pauseCostumes_opacity = 1.0f;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    b8 arrived = hasArrived(pauseMenu_help);
    if (pauseCostumes_opacity <= 0.0f && arrived)
        finishClosing();
    fadeOutCostumes();
}

/* SQUARE or TRIANGLE on the page of the costumes: the page fades out, then the first page comes back. */
void pauseMenu_leaveCostumes()
{
    if (!pauseMenu_step.isStarted) {
        pauseCostumes_opacity = 1.0f;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    if (pauseCostumes_opacity <= 0.0f)
        goTo(pauseMenu_returnToMain);
    fadeOutCostumes();
}

/* The player turns the ring; CROSS or CIRCLE makes the costume in front the one of the quick button. It is the named value
 * "quick_costume_type", a number from 1. The page stays open. */
void pauseMenu_chooseCostume()
{
    if (!pauseMenu_step.isStarted) {
        pauseCostumes_lastChoice = -1;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    PauseHelp_update(pauseMenu_help, true);
    PauseMonitor_update(pauseMenu_monitor, true);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    CostumeName_update(pauseMenu_costumeName, pauseTitle_opacity);
    CostumeRing_update(pauseMenu_costumeRing, pauseCostumes_opacity, pauseCostumes_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseCostumes_opacity);
    pauseCostumes_opacity = StepRunner_increase(&pauseMenu_step, pauseCostumes_opacity, 0.08f, 1.0f);
    CostumeRing_readInput(pauseMenu_costumeRing);

    s32 choice = choiceOf(pauseMenu_costumeRing);
    if (pauseCostumes_lastChoice != choice) {
        switch (choice) {
        case 0: PauseMonitor_showText(pauseMenu_monitor, "CHANGE_KNIGHT"); break;
        case 1: PauseMonitor_showText(pauseMenu_monitor, "CHANGE_COWBOY"); break;
        case 2: PauseMonitor_showText(pauseMenu_monitor, "CHANGE_NINJA"); break;
        case 3: PauseMonitor_showText(pauseMenu_monitor, "CHANGE_ALADDIN"); break;
        case 4: PauseMonitor_showText(pauseMenu_monitor, "CHANGE_KUNGFU"); break;
        case 5: PauseMonitor_showText(pauseMenu_monitor, "CHANGE_HERO"); break;
        case 6: PauseMonitor_showText(pauseMenu_monitor, "CHANGE_APE"); break;
        }
        if (choice != -1)
            CostumeName_show(pauseMenu_costumeName, choice, false);
    }
    pauseCostumes_lastChoice = choice;

    if (pressed(PAD_START)) {
        sound_play(NAME("COM3_NSYS_OK"));
        sound_play(NAME("COM3_NSYS_PauseScreen_Close"));
        goTo(pauseMenu_closeFromCostumes);
    } else if (pressed(PAD_SQUARE) | pressed(PAD_TRIANGLE)) {
        sound_play(NAME("COM3_NSYS_Cansel"));
        goTo(pauseMenu_leaveCostumes);
    } else if ((pressed(PAD_CIRCLE) | pressed(PAD_CROSS)) && choice != -1) {
        sound_play(NAME("COM3_NSYS_OK"));
        NamedValues *values = getGameValues();
        Variables_setNumber(values, NAME("quick_costume_type"), choice + 1);
        StatusEnergy_enlargeQuickIcon(D_006A3318, 1);
    }
}

/* matching device: PlayerStatus::items.costumes from number 1 on as one member, to be copied at once. */
struct CostumeView {
    s32 pad00[8];
    CostumeList costumes;           /* 0x20 */
};

/* Turns the present quick costume to the front and fades the page in. */
void pauseMenu_enterCostumes()
{
    if (!pauseMenu_step.isStarted) {
        CostumeRing *ring = pauseMenu_costumeRing;
        PlayerStatus *player = playerState();
        ring->costumes = ((const CostumeView *)player)->costumes;
        ring->angle = 0;
        ring->isTurning = false;
        pauseCostumes_opacity = 0.0f;
        ring->chosen = 0;
        pauseTitle_opacity = 0.0f;
        ring->step = 1;
        NamedValues *values = getGameValues();
        s32 costume = Variables_getNumber(values, NAME("quick_costume_type")) - 1;
        ring->chosen = costume;
        ring->angle = 63 - costume * 9;
        CostumeName_show(pauseMenu_costumeName, choiceOf(pauseMenu_costumeRing), false);
        PauseTitle_setPage(pauseMenu_title, PAUSE_COSTUMES);
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    if (pauseCostumes_opacity >= 1.0f)
        goTo(pauseMenu_chooseCostume);
    PauseHelp_update(pauseMenu_help, true);
    PauseMonitor_update(pauseMenu_monitor, true);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    CostumeName_update(pauseMenu_costumeName, pauseTitle_opacity);
    CostumeRing_update(pauseMenu_costumeRing, pauseCostumes_opacity, pauseCostumes_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseCostumes_opacity);
    pauseCostumes_opacity = StepRunner_increase(&pauseMenu_step, pauseCostumes_opacity, 0.08f, 1.0f);
    pauseTitle_opacity = StepRunner_increase(&pauseMenu_step, pauseTitle_opacity, 0.16f, 1.0f);
}

/* ---- The page for quitting -------------------------------------------------------------------------------------------- */

/* The player quits or begins again: the page fades out, the menu ends, and the stage gets the order to end. */
void pauseMenu_quitStage()
{
    if (!pauseMenu_step.isStarted) {
        pauseQuit_opacity = 1.0f;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    b8 arrived = hasArrived(pauseMenu_help);
    if (pauseTitle_opacity <= 0.0f && arrived) {
        finishClosing();
        if (isDemo()) {
            stageCommand_breakGame(NAME("title"));
        } else if (gameProgress_isSurvival()) {
            stageCommand_breakGame(NAME("title"));
        } else if (gameMode_isTimeAttack()) {
            if (pauseQuit_restarts)
                stageCommand_restartStage();
            else
                stageCommand_quitStage();
        } else if (presentStage_isTravelStation()) {
            stageCommand_breakGame(NAME("title"));
        } else {
            stageCommand_quitStage();
        }
    }
    PauseHelp_update(pauseMenu_help, false);
    PauseMonitor_update(pauseMenu_monitor, true);
    QuitRing_update(pauseMenu_quitRing, pauseQuit_opacity, pauseQuit_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseQuit_opacity);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    pauseQuit_opacity = StepRunner_decrease(&pauseMenu_step, pauseQuit_opacity, 0.08f, 0.0f);
    pauseTitle_opacity = StepRunner_decrease(&pauseMenu_step, pauseTitle_opacity, 0.16f, 0.0f);
}

/* START on the page for quitting: the page fades out, then the menu ends. */
void pauseMenu_closeFromQuit()
{
    if (!pauseMenu_step.isStarted) {
        pauseQuit_opacity = 1.0f;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    b8 arrived = hasArrived(pauseMenu_help);
    if (pauseTitle_opacity <= 0.0f && arrived) {
        PauseTitle_setPage(pauseMenu_title, PAUSE_CONTINUE);
        finishClosing();
    }
    PauseHelp_update(pauseMenu_help, false);
    PauseMonitor_update(pauseMenu_monitor, false);
    QuitRing_update(pauseMenu_quitRing, pauseQuit_opacity, pauseQuit_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseQuit_opacity);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    pauseQuit_opacity = StepRunner_decrease(&pauseMenu_step, pauseQuit_opacity, 0.08f, 0.0f);
    pauseTitle_opacity = StepRunner_decrease(&pauseMenu_step, pauseTitle_opacity, 0.16f, 0.0f);
}

/* "No", SQUARE or TRIANGLE: the page fades out, then the first page comes back. */
void pauseMenu_leaveQuit()
{
    if (!pauseMenu_step.isStarted) {
        pauseQuit_opacity = 1.0f;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    if ((pauseQuit_opacity <= 0.0f) & (pauseTitle_opacity <= 0.0f)) {
        PauseTitle_setPage(pauseMenu_title, PAUSE_CONTINUE);
        goTo(pauseMenu_returnToMain);
    }
    PauseHelp_update(pauseMenu_help, false);
    PauseMonitor_update(pauseMenu_monitor, false);
    QuitRing_update(pauseMenu_quitRing, pauseQuit_opacity, pauseQuit_opacity);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseQuit_opacity);
    pauseQuit_opacity = StepRunner_decrease(&pauseMenu_step, pauseQuit_opacity, 0.08f, 0.0f);
    pauseTitle_opacity = StepRunner_decrease(&pauseMenu_step, pauseTitle_opacity, 0.16f, 0.0f);
}

/* The player chooses between no, yes and, in one mode of the game, beginning again. */
void pauseMenu_chooseQuit()
{
    if (!pauseMenu_step.isStarted)
        pauseMenu_step.isStarted = true;
    screen_ignoreDelay();
    PauseHelp_update(pauseMenu_help, true);
    PauseMonitor_update(pauseMenu_monitor, false);
    QuitRing_update(pauseMenu_quitRing, pauseQuit_opacity, pauseQuit_opacity);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseQuit_opacity);
    pauseQuit_opacity = StepRunner_increase(&pauseMenu_step, pauseQuit_opacity, 0.08f, 1.0f);
    QuitRing_readInput(pauseMenu_quitRing);

    s32 choice = choiceOf(pauseMenu_quitRing);
    /* matching device: keep the number of the second entry in a register across the tests of the buttons. */
    register s32 yes asm("s0") = QUIT_YES;
    if (pressed(PAD_START)) {
        asm("" : : "r"(yes));
        sound_play(NAME("COM3_NSYS_OK"));
        sound_play(NAME("COM3_NSYS_PauseScreen_Close"));
        goTo(pauseMenu_closeFromQuit);
    } else if (pressed(PAD_SQUARE) | pressed(PAD_TRIANGLE)) {
        sound_play(NAME("COM3_NSYS_Cansel"));
        goTo(pauseMenu_leaveQuit);
    } else if (pressed(PAD_CIRCLE) | pressed(PAD_CROSS)) {
        if (choice == QUIT_NO) {
            goTo(pauseMenu_leaveQuit);
            sound_play(NAME("COM3_NSYS_OK"));
        } else if (choice == yes) {
            goTo(pauseMenu_quitStage);
            sound_play(NAME("COM3_NSYS_OK"));
            pauseQuit_restarts = false;
        } else if (choice == QUIT_RESTART) {
            goTo(pauseMenu_quitStage);
            sound_play(NAME("COM3_NSYS_OK"));
            pauseQuit_restarts = yes;
        }
    }
}

static inline void beginQuitRing(QuitRing *ring, s32 count)
{
    ring->count = count;
    ring->isTurning = false;
    ring->chosen = QUIT_NO;
    ring->angle = 0;
}

/* Begins with "no" in front and fades the page in. */
void pauseMenu_enterQuit()
{
    if (!pauseMenu_step.isStarted) {
        pauseQuit_opacity = 0.0f;
        pauseTitle_opacity = 0.0f;
        if (gameMode_isTimeAttack())
            beginQuitRing(pauseMenu_quitRing, 3);
        else
            beginQuitRing(pauseMenu_quitRing, 2);
        PauseTitle_setPage(pauseMenu_title, PAUSE_QUIT);
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    if ((pauseQuit_opacity >= 1.0f) & (pauseTitle_opacity >= 1.0f))
        goTo(pauseMenu_chooseQuit);
    PauseHelp_update(pauseMenu_help, true);
    PauseMonitor_update(pauseMenu_monitor, false);
    PauseTitle_update(pauseMenu_title, pauseTitle_opacity);
    QuitRing_update(pauseMenu_quitRing, 0.0f, pauseQuit_opacity);
    BlueRings_update(pauseMenu_blueRings, pauseQuit_opacity);
    pauseQuit_opacity = StepRunner_increase(&pauseMenu_step, pauseQuit_opacity, 0.08f, 1.0f);
    pauseTitle_opacity = StepRunner_increase(&pauseMenu_step, pauseTitle_opacity, 0.16f, 1.0f);
}

/* ---- The first page --------------------------------------------------------------------------------------------------- */

static inline b8 same(const simd::Octaword &a, const simd::Octaword &b)
{
    return EQ128(a.lo, b.lo) && EQ128(a.hi, b.hi);
}

static inline void setBrightness(s32 entry, f32 level)
{
    Layout_setColor(pauseMenu_mainRing->layouts[entry], level, level, level);
}

/* Shows the entries dark that the player cannot choose now: costumes if there are none, if the quick button is not there yet
 * or in the modes 1 and 2; quitting in the stage "zero_a", the first one; gadgets in the modes 1 and 2. */
#define SHOW_WHAT_CAN_BE_CHOSEN()                                               \
    do {                                                                        \
        if (gameMode_isTutorial() || !pauseMenu_countCostumes()) {                    \
            setBrightness(PAUSE_COSTUMES, 0.25f);                               \
        } else {                                                                \
            NamedValues *values = getGameValues();                              \
            if ((u8)Variables_getNumber(values, NAME("quick_costume_flag")))          \
                setBrightness(PAUSE_COSTUMES, 1.0f);                            \
            else                                                                \
                setBrightness(PAUSE_COSTUMES, 0.25f);                           \
        }                                                                       \
        const simd::Octaword *stage = stage_getAreaName();                          \
        if (same(*stage, NAME("zero_a")))                                       \
            setBrightness(PAUSE_QUIT, 0.25f);                                   \
        else                                                                    \
            setBrightness(PAUSE_QUIT, 1.0f);                                    \
        if (gameMode_isTutorial())                                                    \
            setBrightness(PAUSE_GADGETS, 0.25f);                                \
        else                                                                    \
            setBrightness(PAUSE_GADGETS, 1.0f);                                 \
    } while (0)

/* Another page was left: the first page fades in again. */
void pauseMenu_returnToMain()
{
    if (!pauseMenu_step.isStarted) {
        SHOW_WHAT_CAN_BE_CHOSEN();
        pauseMainReturn_timer = 1.0f;
        pauseMainReturn_opacity = 0.0f;
        D_0073FEA4 = 0.0f;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    PauseHelp_update(pauseMenu_help, false);
    PauseMonitor_update(pauseMenu_monitor, false);
    BlueRings_update(pauseMenu_blueRings, pauseMainReturn_opacity);
    MainRing_update(pauseMenu_mainRing, pauseMainReturn_opacity, pauseMainReturn_opacity);
    pauseMainReturn_timer = StepRunner_decrease(&pauseMenu_step, pauseMainReturn_timer, 0.08f, 0.0f);
    pauseMainReturn_opacity = StepRunner_increase(&pauseMenu_step, pauseMainReturn_opacity, 0.08f, 1.0f);
    D_0073FEA4 = StepRunner_increase(&pauseMenu_step, D_0073FEA4, 0.08f, 1.0f);
    if (pauseMainReturn_timer <= 0.0f)
        goTo(pauseMenu_chooseMain);
}

/* An entry was chosen: the first page fades out, then the page of the entry begins. */
void pauseMenu_enterPage()
{
    if (!pauseMenu_step.isStarted) {
        pauseMainLeave_opacity = 1.0f;
        D_0073FEB0 = 1.0f;
        pauseMainLeave_timer = 0.0f;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    PauseHelp_update(pauseMenu_help, false);
    PauseMonitor_update(pauseMenu_monitor, false);
    BlueRings_update(pauseMenu_blueRings, pauseMainLeave_opacity);
    MainRing_update(pauseMenu_mainRing, pauseMainLeave_opacity, pauseMainLeave_opacity);
    pauseMainLeave_timer = StepRunner_increase(&pauseMenu_step, pauseMainLeave_timer, 0.08f, 1.0f);
    pauseMainLeave_opacity = StepRunner_decrease(&pauseMenu_step, pauseMainLeave_opacity, 0.08f, 0.0f);
    D_0073FEB0 = StepRunner_decrease(&pauseMenu_step, D_0073FEB0, 0.08f, 0.0f);
    if (pauseMainLeave_timer >= 1.0f) {
        switch (pauseMenu_mainRing->chosen) {
        case PAUSE_QUIT: goTo(pauseMenu_enterQuit); break;
        case PAUSE_OPTIONS: goTo(pauseMenu_enterOptions); break;
        case PAUSE_COSTUMES: goTo(pauseMenu_enterCostumes); break;
        case PAUSE_GADGETS: goTo(pauseMenu_enterGadgets); break;
        }
    }
}

/* Back to the game from the first page: it fades out, and after 15 frames the menu ends. */
void pauseMenu_closeFromMain()
{
    if (!pauseMenu_step.isStarted) {
        pauseMainClose_frames = 15.0f;
        pauseMainClose_opacity = 1.0f;
        GadgetButtons *buttons = gadgetButtons_instance;
        GadgetButtons_fadeTo(buttons, 0.0f, 0.08f);
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    PauseHelp_update(pauseMenu_help, false);
    PauseMonitor_update(pauseMenu_monitor, false);
    PauseStatus_update(pauseMenu_status, false);
    pauseMainClose_frames = StepRunner_decrease(&pauseMenu_step, pauseMainClose_frames, 1.0f, 0.0f);
    BlueRings_update(pauseMenu_blueRings, pauseMainClose_opacity);
    MainRing_update(pauseMenu_mainRing, pauseMainClose_opacity, pauseMainClose_opacity);
    pauseMainClose_opacity = StepRunner_decrease(&pauseMenu_step, pauseMainClose_opacity, 0.08f, 0.0f);
    if (pauseMainClose_frames <= 0.0f) {
        PauseMonitor_showText(pauseMenu_monitor, "");
        finishClosing();
    }
}

/* The entry cannot be chosen now: a buzzer, at most twice in a second. */
#define REFUSE()                                            \
    do {                                                    \
        if (pauseMain_buzzerPause <= 0) {                   \
            sound_play(NAME("COM2_SYS_Buzzer"));         \
            pauseMain_buzzerPause = 30;                     \
        }                                                   \
        return;                                             \
    } while (0)

#define ACCEPT()                                            \
    do {                                                    \
        sound_play(NAME("COM3_NSYS_OK"));                \
        goTo(pauseMenu_enterPage);                          \
    } while (0)

/* The first page. A text explains the entry in front, or why it cannot be chosen; with "back to the game" in front there is
 * the display of lives, coins and monkeys instead. The energy is shown for the entries it matters for, the buttons for the
 * gadgets. */
void pauseMenu_chooseMain()
{
    PlayerStatus *player = &playerStatus;
    if (!pauseMenu_step.isStarted) {
        pauseMain_lastChoice = -1;
        pauseMain_buzzerPause = 0;
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();

    if (pauseMain_lastChoice != pauseMenu_mainRing->chosen) {
        switch (pauseMenu_mainRing->chosen) {
        case PAUSE_CONTINUE: PauseMonitor_showText(pauseMenu_monitor, ""); break;
        case PAUSE_QUIT: PauseMonitor_showText(pauseMenu_monitor, "MENU_002"); break;
        case PAUSE_OPTIONS: PauseMonitor_showText(pauseMenu_monitor, "MENU_006"); break;
        case PAUSE_COSTUMES: {
            NamedValues *values = getGameValues();
            if ((u8)Variables_getNumber(values, NAME("quick_costume_flag")))
                PauseMonitor_showText(pauseMenu_monitor, "MENU_005");
            else if (gameMode_isTutorial())
                PauseMonitor_showText(pauseMenu_monitor, "MENU_008");
            else
                PauseMonitor_showText(pauseMenu_monitor, "MENU_007");
            break;
        }
        case PAUSE_GADGETS:
            if (player->items.costume)
                PauseMonitor_showText(pauseMenu_monitor, "MENU_004");
            else
                PauseMonitor_showText(pauseMenu_monitor, "MENU_003");
            break;
        }
    }
    pauseMain_lastChoice = pauseMenu_mainRing->chosen;
    PauseHelp_update(pauseMenu_help, true);
    BlueRings_update(pauseMenu_blueRings, 1.0f);
    MainRing_update(pauseMenu_mainRing, 1.0f, 1.0f);
    if (pauseMenu_mainRing->chosen == PAUSE_CONTINUE) {
        PauseStatus_update(pauseMenu_status, true);
        PauseMonitor_update(pauseMenu_monitor, false);
    } else {
        PauseStatus_update(pauseMenu_status, false);
        PauseMonitor_update(pauseMenu_monitor, true);
    }
    if (pauseMenu_mainRing->chosen == PAUSE_GADGETS) {
        s32 target = (s32)(pauseMenu_status->target * 1000.0f);
        s32 level = (s32)(pauseMenu_status->level * 1000.0f);
        if (target == level)
            GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.08f);
    } else {
        GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.1f);
    }
    StatusEnergy_fadeTo(D_006A3318,
                  pauseMenu_mainRing->chosen == PAUSE_CONTINUE || pauseMenu_mainRing->chosen == PAUSE_COSTUMES ? 1.0f : 0.0f,
                  0.08f);

    s32 choice = MainRing_readInput(pauseMenu_mainRing);
    b8 close = pressed(PAD_START);
    if (choice == PAUSE_CANCEL || close) {
        sound_play(NAME("COM3_NSYS_PauseScreen_Close"));
        if (choice != PAUSE_CANCEL)
            sound_play(NAME("COM3_NSYS_OK"));
        goTo(pauseMenu_closeFromMain);
    } else if (pressed(PAD_CIRCLE) | pressed(PAD_CROSS)) {
        const simd::Octaword *stage;
        NamedValues *values;
        switch (choice) {
        case PAUSE_CONTINUE:
            sound_play(NAME("COM3_NSYS_PauseScreen_Close"));
            goTo(pauseMenu_closeFromMain);
            break;
        case PAUSE_QUIT:
            stage = stage_getAreaName();
            if (same(*stage, NAME("zero_a")))
                REFUSE();
            ACCEPT();
            break;
        case PAUSE_OPTIONS:
            ACCEPT();
            break;
        case PAUSE_COSTUMES:
            if (gameMode_isTutorial())
                REFUSE();
            if (!pauseMenu_countCostumes())
                REFUSE();
            values = getGameValues();
            if ((u8)Variables_getNumber(values, NAME("quick_costume_flag")))
                ACCEPT();
            else
                REFUSE();
            break;
        case PAUSE_GADGETS:
            if (gameMode_isTutorial())
                REFUSE();
            if (player->items.costume == 0)
                ACCEPT();
            else
                REFUSE();
            break;
        }
    }
    if (pauseMain_buzzerPause <= 0)
        pauseMain_buzzerPause = 0;
    else
        --pauseMain_buzzerPause;
}

/* START in the game: takes the still picture of the scene and fades the first page in, "back to the game" in front. */
void pauseMenu_openMain()
{
    if (!pauseMenu_step.isStarted) {
        sound_play(NAME("COM3_NSYS_PauseScreen_Open"));
        pauseMainOpen_opacity = 0.0f;
        D_0073FECC = 0.0f;
        MainRing *ring = pauseMenu_mainRing;
        ring->angle = 0;
        ring->isTurning = false;
        ring->chosen = PAUSE_CONTINUE;
        SHOW_WHAT_CAN_BE_CHOSEN();
        pauseMenu_filterPicture();
        GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.08f);
        pauseMenu_step.isStarted = true;
    }
    screen_ignoreDelay();
    PauseHelp_update(pauseMenu_help, true);
    PauseStatus_update(pauseMenu_status, true);
    PauseMonitor_update(pauseMenu_monitor, false);
    BlueRings_update(pauseMenu_blueRings, pauseMainOpen_opacity);
    MainRing_update(pauseMenu_mainRing, pauseMainOpen_opacity, pauseMainOpen_opacity);
    pauseMainOpen_opacity = StepRunner_increase(&pauseMenu_step, pauseMainOpen_opacity, 0.08f, 1.0f);
    D_0073FECC = StepRunner_increase(&pauseMenu_step, D_0073FECC, 0.05f, 1.0f);
    if (hasArrived(pauseMenu_help)) {
        holdScene(1);
        goTo(pauseMenu_chooseMain);
    }
}

/* ---- Making, opening and freeing the menu ------------------------------------------------------------------------------ */

/* The step while the menu is closed: waits for pauseMenu_open. */
void pauseMenu_waitForRequest()
{
    switch (pauseMenu_request) {
    case PAUSE_WITH_START:
        screen_ignoreDelay();
        goTo(pauseMenu_openMain);
        break;
    case PAUSE_WITH_SELECT:
        screen_ignoreDelay();
        goTo(pauseMenu_openGadgets);
        break;
    }
}

/* The first step. */
void pauseMenu_start()
{
    goTo(pauseMenu_waitForRequest);
}

static inline UiLoader *loader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new UiLoader;
    return boss_cutinLoader;
}

static inline UiLayout *newLayout()
{
    UiLayout *layout = (UiLayout *)_Znwj(sizeof(UiLayout));
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    return layout;
}

/* Makes a layout of the menu, hidden at first. The rings, the headline and the display are in layer 6, the rest in layer 1. */
static inline void loadLayout(UiLayout *&slot, const char *name, s32 layer = 1)
{
    UiLayout *layout = newLayout();
    slot = layout;
    Layout_setFile(layout, LayoutFinder_find(layer == 6 ? loader() : getLayoutFinder(), name, "/static", "ui_static"));
    Layout_createSprites(layout, layer);
    Layout_clearFlags(slot, DRAW_ALWAYS | DRAW_NOW);
    Layout_setTextureMode(slot, 5);
}

/* matching device: stored as a bool; the compiler takes a store of a u8 for one that may change any variable. */
static inline void setFlag(u8 &flag, b8 value)
{
    (b8 &)flag = value;
}

static inline PauseName *createName(const char *layout)
{
    PauseName *name = (PauseName *)_Znwj(sizeof(PauseName));
    loadLayout(name->layout, layout);
    Layout_setGrowPoint(name->layout, 0.0f, 0.5f);
    name->isShown = true;
    name->size = 1.0f;
    name->speed = name->offset = 0.0f;
    setFlag(name->isRising, true);
    setFlag(name->wasRising, true);
    name->chosen = -1;
    return name;
}

template <class Bar>
static inline void constructBar(Bar *bar, const char *layout)
{
    loadLayout(bar->layout, layout);
    bar->end = bar->layout->data->length - 1.0f;
    bar->level = 0.0f;
    setFlag(bar->state.wasShown, false);
    setFlag(bar->state.isShown, false);
    bar->state.target = 0.0f;
    bar->state.speed = 0.2f;
    setFlag(bar->state.wasRising, false);
    setFlag(bar->state.isRising, false);
}

/* matching device: a function as an argument of the template keeps each allocation next to its constructor. */
template <class T, void (*construct)(T *)>
static inline T *create(u32 size)
{
    T *object = (T *)_Znwj(size);
    construct(object);
    return object;
}

/* Makes the menu when a stage begins. Everything stays loaded until the stage ends; the steps only show and hide it. */
void pauseMenu_create()
{
    if (stage_isSnakeGame()) {
        mgsPause_create();
        return;
    }
    StepRunner_start(&pauseMenu_step, pauseMenu_start);
    pauseMenu_blueRings = create<BlueRings, BlueRings_construct>(sizeof(BlueRings));
    pauseMenu_mainRing = create<MainRing, MainRing_construct>(sizeof(MainRing));
    pauseMenu_quitRing = create<QuitRing, QuitRing_construct>(sizeof(QuitRing));
    pauseMenu_costumeRing = create<CostumeRing, CostumeRing_construct>(sizeof(CostumeRing));
    pauseMenu_gadgetRing = create<GadgetRing, GadgetRing_construct>(sizeof(GadgetRing));

    PauseTitle *title = (PauseTitle *)_Znwj(sizeof(PauseTitle));
    loadLayout(title->layout, "pm_title", 6);
    title->exitMessage = Layout_findPictureOrFirst(title->layout, "exit_mes");
    title->showsExitMessage = false;
    pauseMenu_title = title;

    OptionsMenu *options = (OptionsMenu *)_Znwj(sizeof(OptionsMenu));
    OptionsMenu_construct(options);
    pauseMenu_options = options;
    pauseMenu_gadgetName = createName("pm_gmname");
    pauseMenu_costumeName = createName("pm_csname");

    PauseMonitor *monitor = (PauseMonitor *)_Znwj(sizeof(PauseMonitor));
    constructBar(monitor, "pm_window");
    monitor->state.window[0] = monitor->state.window[1] = -1;
    monitor->state.current = 0;
    pauseMenu_monitor = monitor;
    SlidingBar *help = (SlidingBar *)_Znwj(sizeof(SlidingBar));
    constructBar(help, "pm_help");
    pauseMenu_help = help;
    SlidingBar *gadgetHelp = (SlidingBar *)_Znwj(sizeof(SlidingBar));
    constructBar(gadgetHelp, "pm_gmhelp");
    pauseMenu_gadgetHelp = gadgetHelp;

    pauseMenu_status = create<PauseStatus, PauseStatus_construct>(sizeof(PauseStatus));
    Pointer *pointer = (Pointer *)_Znwj(sizeof(Pointer));
    MenuPointer_construct(pointer);
    pauseMenu_pointer = pointer;
    pauseMenu_options->pointer = pointer;
#ifdef VERSION_SCPS_15096
    MenuPointer_load(pointer, 1);
#else
    MenuPointer_load(pointer, 1, "/static", "ui_static");
#endif
    MenuPointer_moveTo(pauseMenu_pointer, 0.0f, 0.0f, 0.0f);
    MenuPointer_show(pauseMenu_pointer, 1);
    MenuPointer_fadeTo(pauseMenu_pointer, 1.0f, 1.0f);
}

/* Frees the pictures of a layout, then the layout. */
static inline void freeLayout(UiLayout *&slot)
{
    Layout_clear(slot);
    UiLayout *layout = slot;
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
}

/* The parts that own nothing but their layout. */
template <class T>
static inline void freeWithLayout(T *part)
{
    if (part) {
        freeLayout(part->layout);
        _ZdlPv(part);
    }
}

/* Frees the menu when the stage ends. */
void pauseMenu_destroy()
{
    if (stage_isSnakeGame()) {
        mgsPause_destroy();
        return;
    }
    if (PauseMonitor *part = pauseMenu_monitor) {
        PauseMonitor_destruct(part);
        _ZdlPv(part);
    }
    freeWithLayout(pauseMenu_help);
    freeWithLayout(pauseMenu_gadgetHelp);
    freeWithLayout(pauseMenu_status);
    if (BlueRings *part = pauseMenu_blueRings) {
        BlueRings_destruct(part);
        _ZdlPv(part);
    }
    if (MainRing *part = pauseMenu_mainRing) {
        MainRing_destruct(part);
        _ZdlPv(part);
    }
    if (QuitRing *part = pauseMenu_quitRing) {
        QuitRing_destruct(part);
        _ZdlPv(part);
    }
    if (CostumeRing *part = pauseMenu_costumeRing) {
        CostumeRing_destruct(part);
        _ZdlPv(part);
    }
    if (GadgetRing *part = pauseMenu_gadgetRing) {
        GadgetRing_destruct(part);
        _ZdlPv(part);
    }
    freeWithLayout(pauseMenu_title);
    if (OptionsMenu *part = pauseMenu_options) {
        OptionsMenu_destruct(part);
        _ZdlPv(part);
    }
    freeWithLayout(pauseMenu_gadgetName);
    freeWithLayout(pauseMenu_costumeName);
    if (Pointer *part = pauseMenu_pointer) {
        MenuPointer_destruct(part);
        _ZdlPv(part);
    }
    StepRunner_stop(&pauseMenu_step);
}

/* Opens the menu; the caller (StagePaused_update, the pause of the stage) hands over which button the player pressed. The present
 * step sees the request in the next frame. */
void pauseMenu_open(s32 request)
{
    if (stage_isSnakeGame()) {
        mgsPause_open();
        return;
    }
    pauseMenu_request = request;
}

/* True from pauseMenu_open until the menu has faded out. */
s32 pauseMenu_isOpen()
{
    s32 isOpen;
    if (stage_isSnakeGame())
        isOpen = mgsPause_isOpen();
    else
        isOpen = pauseMenu_request != PAUSE_CLOSED;
    return isOpen;
}

/* The object that calls the steps; area_addProcesses puts it into the list of tasks of the stage. */
PauseMenuTask *pauseMenu_getTask()
{
    if (!pauseMenuTask_isMade) {
        pauseMenuTask.vtable = PauseMenuTask_vtable;
        pauseMenuTask_isMade = true;
        atexit(pauseMenu_destructTask);
    }
    return &pauseMenuTask;
}

/* The original was made by the compiler for the static objects of the file: `construct` is 1 at the start of the program and 0 at
 * its end, `priority` is always 0xFFFF. */
void pauseMenu_constructStatics(s32 construct, s32 priority)
{
    s32 otherPriority = priority ^ 0xFFFF;
    if ((otherPriority | (construct ^ 1)) == 0) {
        StepRunner_construct(&pauseMenu_step);
        u8 *flags = D_006925D8;
        /* matching device: keep the address in a register, and the order of the four stores. */
        asm("" : "+r"(flags));
        D_006925D8[0] = 0;
        asm("" : : : "memory");
        flags[3] = 0;
        asm("" : : : "memory");
        flags[1] = 0;
        asm("" : : : "memory");
        flags[2] = 0;
    }
    if ((otherPriority | construct) == 0)
        StepRunner_destruct(&pauseMenu_step);
}

/* At the end of the program. */
void pauseMenu_destructTask()
{
    PauseMenuTask_destruct(&pauseMenuTask);
}

/* The start and the end of the program call these two. */
void pauseMenu_runConstructors()
{
    pauseMenu_constructStatics(1, 0xFFFF);
}

void pauseMenu_runDestructors()
{
    pauseMenu_constructStatics(0, 0xFFFF);
}

/* ---- The bars and the window with the text ----------------------------------------------------------------------------- */

/* Draws a bar and moves it on by a frame. `tenths`: how far below its place it is when it is gone, in tenths of the
 * height of the screen. */
template <s32 tenths, class Bar>
static inline __attribute__((always_inline)) void slide(Bar *bar, u8 show)
{
    bar->state.isShown = show;
    if (bar->state.wasShown != show) {
        if (show) {
            bar->state.target = 1.0f;
            bar->state.speed = 0.16f;
        } else {
            bar->state.target = 0.0f;
            bar->state.speed = 0.2f;
        }
    }
    bar->state.wasShown = bar->state.isShown;
    Layout_setFlags(bar->layout, DRAW_NOW);
    Layout_setPlaceFrame(bar->layout, bar->end);
    Layout_setOffset(bar->layout, 0.0f, (1.0f - bar->level) * (tenths * 0.1f));
    if (bar->state.target < bar->level) {
        bar->state.isRising = false;
        bar->level = bar->level - bar->state.speed;
    } else if (bar->level < bar->state.target) {
        bar->state.isRising = true;
        bar->level = bar->level + bar->state.speed;
    }
    s32 shown = bar->state.isShown;
    if (shown)
        bar->state.speed = bar->state.speed * 0.92f;
    else
        bar->state.speed = bar->state.speed * 0.94f;
    u8 rising = bar->state.isRising;
    if (bar->state.wasRising != rising) {
        /* matching device: the flag is cut to a byte once more. */
        asm("" : "+r"(shown));
        if ((u8)shown)
            bar->state.speed = bar->state.speed * 0.92f;
        else
            bar->state.speed = bar->state.speed * 0.94f;
    }
    bar->state.wasRising = rising;
}

/* The help at the bottom of the screen. */
void PauseHelp_update(SlidingBar *self, u8 show)
{
    slide<2>(self, show);
}

/* The help of the page of the gadgets. */
void PauseGadgetHelp_update(SlidingBar *self, u8 show)
{
    slide<2>(self, show);
}

static inline TextWindows *textWindows()
{
    if (!windowManager) {
        TextWindows *windows = (TextWindows *)_Znwj(sizeof(TextWindows));
        WindowManager_construct(windows);
        windowManager = windows;
    }
    return windowManager;
}

static inline void freeWindow(s32 &window)
{
    if (window != -1) {
        WindowManager_close(textWindows(), window);
        window = -1;
    }
}

/* Frees both texts and the layout. */
void PauseMonitor_destruct(PauseMonitor *self)
{
    freeWindow(self->state.window[0]);
    freeWindow(self->state.window[1]);
    freeLayout(self->layout);
}

/* Shows the text with this key from the file "monitor" in place of the one before. An empty key only takes the text away. */
void PauseMonitor_showText(PauseMonitor *self, const char *key)
{
    TextWindows *windows = textWindows();
    PauseMonitor::State *state = &self->state;

    if (state->window[self->state.current] != -1) {
        WindowManager_close(textWindows(), state->window[self->state.current]);
        state->window[self->state.current] = -1;
    }
    if (strcmp("", key) == 0)
        return;

    self->state.current ^= 1;
    if (state->window[self->state.current] != -1)
        return;
    state->window[self->state.current] = WindowManager_open(windows, 5, 3);
    WindowManager_showMessage(windows, state->window[self->state.current], "monitor", key, Octaword_fromText("pausemenu"));
    TextLabel_setLetterDelay(SHandle_h2p(WindowManager_getText(windows, state->window[self->state.current])), 0);
    WindowManager_setTextPlace(windows, state->window[self->state.current], m2c_ee_vec4_bits(0.49f, 0.65f, 0.0f, 1.0f));
}

/* The window with the text. When it has gone, the text is freed. */
void PauseMonitor_update(PauseMonitor *self, u8 show)
{
    slide<5>(self, show);
    PauseMonitor::State *state = &self->state;
    /* matching device: read the flag again after the bar has moved. */
    asm("" : "+m"(self->state.isShown));
    if (!self->state.isShown && (s32)(self->state.target * 100.0f) == (s32)(self->level * 100.0f) &&
        state->window[self->state.current] != -1) {
        WindowManager_close(textWindows(), state->window[self->state.current]);
        state->window[self->state.current] = -1;
    }
}

/* ---- The display of lives, coins and monkeys --------------------------------------------------------------------------- */

/* Loads the display and looks up its parts by their names. */
void PauseStatus_construct(PauseStatus *self)
{
    register PauseStatus *status asm("$17") = self; /* matching device: register pin */
    UiLayout *layout = newLayout();
    status->layout = layout;
    Layout_setFile(layout, LayoutFinder_find(loader(), "pm_stat", "/static", "ui_static"));
    Layout_createSprites(layout, 6);
    Layout_clearFlags(status->layout, DRAW_ALWAYS | DRAW_NOW);
    Layout_setTextureMode(status->layout, 5);
    Layout_visitPictures(status->layout);
    status->lives[0] = Layout_findPictureOrFirst(status->layout, "pl_num0");
    status->lives[1] = Layout_findPictureOrFirst(status->layout, "pl_num1");
    status->coins[0] = Layout_findPictureOrFirst(status->layout, "gc_num0");
    status->coins[1] = Layout_findPictureOrFirst(status->layout, "gc_num1");
    status->coins[2] = Layout_findPictureOrFirst(status->layout, "gc_num2");
    status->coins[3] = Layout_findPictureOrFirst(status->layout, "gc_num3");
    status->monkeys = Layout_findPictureOrFirst(status->layout, "ps_num00");
    status->monkeysTens = Layout_findPictureOrFirst(status->layout, "ps_num11");
    status->monkeysOnes = Layout_findPictureOrFirst(status->layout, "ps_num10");
    status->monkeysLabel = Layout_findPictureOrFirst(status->layout, "noko_mes");
    status->monkeysUnit = Layout_findPictureOrFirst(status->layout, "hiki");
    for (s32 i = 0; i < STATUS_WINDOWS; i++)
        status->windows[i] = Layout_findPictureOrFirst(status->layout, pauseStatus_windowNames[i]);
    status->end = status->layout->data->length - 1.0f;
    setFlag(status->wasShown, false);
    setFlag(status->isShown, false);
    status->level = 0.0f;
    status->target = 0.0f;
    status->speed = 0.2f;
    setFlag(status->wasRising, false);
    setFlag(status->isRising, false);
}

static inline void hidePart(PauseStatus *self, const s32 &part)
{
    Layout_clearPictureFlags(self->layout, part, DRAW_ALWAYS | DRAW_NOW);
}

/* Puts a digit into its place; the animation of a digit has one picture for each. */
static inline void setDigit(PauseStatus *self, const s32 &part, f32 digit)
{
    Layout_setPictureTextureFrame(self->layout, part, digit);
}

/* Without the number of the monkeys and the window behind it. */
static inline void hideMonkeys(PauseStatus *self)
{
    hidePart(self, self->monkeys);
    hidePart(self, self->monkeysTens);
    hidePart(self, self->monkeysOnes);
    hidePart(self, self->monkeysLabel);
    hidePart(self, self->monkeysUnit);
    for (s32 i = 0; i < STATUS_WINDOWS; i++)
        hidePart(self, self->windows[i]);
}

static inline simd::Octaword savedName(NamedValues *values, simd::Octaword name)
{
    return Variables_getText(values, name);
}

/* Writes the numbers into the display, draws it and moves it on by a frame. It comes from above, the monkeys from the right.
 * Lives and monkeys are shown up to 99, coins up to 9999. The number of the monkeys is not shown where there is none to catch:
 * where the player chooses stages, in the modes 1 and 2 and in the stage "boss6_a". In a stage that is also the value
 * "stage_progress" ("tomo...", "space...") the number is always 1. */
void PauseStatus_update(PauseStatus *self, u8 show)
{
    self->isShown = show;
    if (self->wasShown != show) {
        if (show) {
            self->target = 1.0f;
            self->speed = 0.16f;
        } else {
            self->target = 0.0f;
            self->speed = 0.2f;
        }
    }
    self->wasShown = self->isShown;
    Layout_setFlags(self->layout, DRAW_NOW);
    Layout_setPlaceFrame(self->layout, self->end);
    Layout_setOffset(self->layout, 0.0f, (1.0f - self->level) * -0.3f);
    for (s32 i = 0; i < STATUS_WINDOWS; i++)
        Layout_setPictureOffset(self->layout, self->windows[i], (1.0f - self->level) * 0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->monkeys, (1.0f - self->level) * 0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->monkeysTens, (1.0f - self->level) * 0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->monkeysOnes, (1.0f - self->level) * 0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->monkeysLabel, (1.0f - self->level) * 0.4f, 0.0f);
    Layout_setPictureOffset(self->layout, self->monkeysUnit, (1.0f - self->level) * 0.4f, 0.0f);

    StageCounters *counters = statusValues_get();
    u8 tens, ones;
    u32 number = counters->lives;
    if (number >= 99) {
        tens = 9;
        ones = 9;
    } else {
        tens = number / 10;
        ones = number % 10;
    }
    setDigit(self, self->lives[0], (f32)tens);
    setDigit(self, self->lives[1], (f32)ones);

    u16 thousand, hundred, ten, one;
    if (counters->coins >= 9999) {
        one = 9;
        ten = 9;
        hundred = 9;
        thousand = 9;
    } else {
        thousand = counters->coins / 1000;
        one = counters->coins % 10;
        hundred = counters->coins % 1000 / 100;
        ten = counters->coins % 1000 % 100 / 10;
    }
    setDigit(self, self->coins[0], (f32)thousand);
    setDigit(self, self->coins[1], (f32)hundred);
    setDigit(self, self->coins[2], (f32)ten);
    setDigit(self, self->coins[3], (f32)one);
    if (counters->coins < 1000)
        hidePart(self, self->coins[0]);

    simd::Octaword progress = savedName(getGameValues(), NAME("stage_progress"));
    if (presentStage_isTravelStation()) {
        hideMonkeys(self);
    } else if (gameMode_isTutorial()) {
        hideMonkeys(self);
    } else if (same(*stage_getAreaName(), NAME("boss6_a"))) {
        hideMonkeys(self);
    } else if (((strcmp("tomo", (const char *)&progress) == 0) & (strncmp("tomo", (const char *)stage_getAreaName(), 4) == 0)) ||
               ((strcmp("space", (const char *)&progress) == 0) & (strncmp("space", (const char *)stage_getAreaName(), 5) == 0))) {
        setDigit(self, self->monkeys, 1.0f);
        hidePart(self, self->monkeysTens);
        hidePart(self, self->monkeysOnes);
    } else {
        if (counters->monkeysLeft >= 99) {
            setDigit(self, self->monkeysTens, 9.0f);
            setDigit(self, self->monkeysOnes, 9.0f);
            hidePart(self, self->monkeys);
        } else if (counters->monkeysLeft < 10) {
            setDigit(self, self->monkeys, (f32)counters->monkeysLeft);
            hidePart(self, self->monkeysTens);
            hidePart(self, self->monkeysOnes);
        } else {
            setDigit(self, self->monkeysTens, (f32)(counters->monkeysLeft / 10));
            setDigit(self, self->monkeysOnes, (f32)(counters->monkeysLeft % 10));
            hidePart(self, self->monkeys);
        }
#ifndef VERSION_SCPS_15096
        s32 isUs = language_current == EDITION_US;
        s32 isUsDemo = language_current == EDITION_US_DEMO;
        if (isUs | isUsDemo | language_isEuropean) {
            if (counters->monkeysLeft >= 2)
                setDigit(self, self->monkeysUnit, 0.0f);
            else
                setDigit(self, self->monkeysUnit, 1.0f);
        }
#endif
    }
    if (counters->monkeysLeft == 1)
        setDigit(self, self->monkeysLabel, 1.0f);
    else
        setDigit(self, self->monkeysLabel, 0.0f);

    if (self->target < self->level) {
        self->isRising = false;
        self->level = self->level - self->speed;
    } else if (self->level < self->target) {
        self->isRising = true;
        self->level = self->level + self->speed;
    }
    /* As in slide. matching device: the variables of the digits hold the two flags. */
    number = self->isShown;
    if (number)
        self->speed = self->speed * 0.92f;
    else
        self->speed = self->speed * 0.94f;
    tens = self->isRising;
    if (self->wasRising != tens) {
        if ((u8)number)
            self->speed = self->speed * 0.92f;
        else
            self->speed = self->speed * 0.94f;
    }
    number = tens;
    self->wasRising = number;
}

/* ---- The blue rings ----------------------------------------------------------------------------------------------------- */

/* Loads the same layout into several places. A macro, because an inline function would keep the name in a register. */
#define LOAD_LAYOUTS(layouts, count, name)                                                  \
    do {                                                                                    \
        UiLayout **slot = layouts;                                                          \
        s32 left = count - 1;                                                               \
        do {                                                                                \
            UiLayout *layout = newLayout();                                                 \
            *slot = layout;                                                                 \
            UiLoader *from = loader();                                                      \
            left--;                                                                         \
            Layout_setFile(layout, LayoutFinder_find(from, name, "/static", "ui_static"));       \
            Layout_createSprites(layout, 6);                                                       \
            Layout_clearFlags(*slot, DRAW_ALWAYS | DRAW_NOW);                                   \
            slot++;                                                                         \
        } while (left >= 0);                                                                \
    } while (0)

static inline void freeLayouts(UiLayout **layouts, s32 count)
{
    for (s32 i = 0; i < count; i++)
        freeLayout(layouts[i]);
}

void BlueRings_construct(BlueRings *self)
{
    LOAD_LAYOUTS(self->layouts, BLUE_RINGS, "pm_bluering");
    f32 length = self->layouts[0]->data->length;
    self->time = 0.0f;
    self->period = length - 1.0f;
}

void BlueRings_destruct(BlueRings *self)
{
    freeLayouts(self->layouts, BLUE_RINGS);
}

/* Draws the rings and moves the light on. The first ring is bright, the others behind it get darker and bluer. A sound comes
 * with the light each time it passes the fifth ring. */
void BlueRings_update(BlueRings *self, f32 opacity)
{
    /* matching device: the time before this frame stays in f1 during the test for the end. */
    register f32 before asm("$f1") = self->time;
    f32 period = self->period;
    s32 i;
    f32 first = 0.25f;
    /* matching device: keep the brightness in a register through the test. */
    asm("" : "+f"(first) : "f"(before), "f"(period));
    self->time = before + 1.0f;
    if (before >= period)
        self->time -= period;

    f32 time = before;
    f32 brightness = first;
    /* matching device: one light, in s2; the compiler must not know the number, retail divides by it. */
    register s32 lights asm("s2") = 1;
    asm("" : "+r"(lights));
    UiLayout **slot = self->layouts;
    i = 0;
    /* matching device: the label keeps the order of the assignments in front of the loop. */
next_ring:
    do {
        Layout_setFlags(*slot, DRAW_NOW);
        Layout_setPlaceFrame(*slot, time);
        Layout_setScaleFrame(*slot, time, 1.0f, 1.0f);
        time -= 1.0f;
        if (time < 0.0f) {
            if (i == 4)
                sound_play(NAME("COM3_NSYS_Ring_LightMove"));
            time += 59.0f;
        }
        if (i % (BLUE_RINGS / lights) == 0) {
            brightness = 0.25f;
            Layout_setOpacity(*slot, opacity, 0);
            Layout_setColor(*slot, 1.0f, 1.0f, 1.0f);
        } else {
            Layout_setOpacity(*slot, brightness * opacity, 0);
            Layout_setColor(*slot, 0.5f, 0.5f, 2.0f);
        }
        brightness -= first / (BLUE_RINGS / lights);
    } while (i++, slot++, i < BLUE_RINGS);
}

/* ---- The ring of the first page ----------------------------------------------------------------------------------------- */

void MainRing_construct(MainRing *self)
{
    LOAD_LAYOUTS(self->layouts, MainRing::ENTRIES, "pm_br_menu");
    self->angle = 0;
    self->isTurning = false;
    self->chosen = 0;
}

void MainRing_destruct(MainRing *self)
{
    freeLayouts(self->layouts, MainRing::ENTRIES);
}

/* Draws one entry of a ring at an angle from 0 to 60: 0 is in front, 30 behind. It is brighter near the front. */
static inline void drawEntry(UiLayout *&layout, f32 picture, f32 angle, f32 opacity, f32 size)
{
    f32 time = angle * size;
    Layout_setFlags(layout, DRAW_NOW);
    Layout_setPlaceFrame(layout, time);
    Layout_setScaleFrame(layout, time, 1.0f, 1.0f);
    Layout_setTextureFrame(layout, picture);
    s32 fromFront = (s32)angle;
    if (angle > 30.0f)
        fromFront = abs((s32)(angle - 60.0f));
    if (fromFront < 6)
        Layout_setOpacity(layout, (30 - fromFront) * opacity * 0.026666665f + 0.2f, 0);
    else
        Layout_setOpacity(layout, (30 - fromFront) * opacity * 0.013333333f + 0.2f, 0);
}

/* Draws the entries, evenly around the ring, and turns it on by one of 60: 12 frames for an entry. While the page fades, `size`
 * makes all angles smaller, so that the ring spreads out from the front. */
void MainRing_update(MainRing *self, f32 opacity, f32 size)
{
    UiLayout **slot = self->layouts;
    s32 i = 0;
    do {
        f32 picture = (f32)i;
        f32 angle = picture * 11.999999f + (f32)self->angle;
        if (angle >= 60.0f)
            angle -= 60.0f;
        drawEntry(*slot, picture, angle, opacity, size);
        i++;
        slot++;
    } while (i < MainRing::ENTRIES);

    if (self->isTurning) {
        s32 before = self->angle;
        if (self->turnsLeft) {
            s32 next = before + 1;
            self->angle = next;
            if (next >= 60)
                self->angle = before - 59;
        } else {
            s32 next = before - 1;
            self->angle = next;
            if (next <= 0)
                self->angle = before + 59;
        }
        s32 left = self->frames - 1;
        self->frames = left;
        if (left <= 0)
            self->isTurning = false;
    }
}

/* What the controller asks for in this frame; a held button repeats slowly. */
static inline u8 asks(s32 input)
{
    return MenuKeys_get(menuKeys, 4) == input;
}

static inline b8 asksFor(s32 input)
{
    return MenuKeys_get(menuKeys, 4) == input;
}

/* Puts the pointer on the entry in front and turns the ring by one entry when the player asks for it, up and right to the next
 * one. Returns the chosen entry (PauseEntry), or PAUSE_CANCEL if SQUARE or TRIANGLE went down. */
s32 MainRing_readInput(MainRing *self)
{
    pauseMenu_pointAt(self->layouts[self->chosen], 0, m2c_ee_vec4_bits(0, 0.02f, 0, 0), 0.08f);
    if (asks(MENU_UP) && !self->isTurning) {
        sound_play(NAME("COM3_NSYS_Ring_Spin_Right"));
next:
        self->turnsLeft = false;
        self->isTurning = true;
        self->frames = 12;
        /* matching device: read the entry after the flag is written. */
        s32 chosen;
        asm("lw %0,%1" : "=r"(chosen) : "m"(self->chosen), "m"(self->turnsLeft));
        if (chosen == MainRing::ENTRIES - 1)
            self->chosen = 0;
        else
            self->chosen = chosen + 1;
    } else {
        u8 yes = true;
        if (asks(MENU_DOWN) && !self->isTurning) {
            sound_play(NAME("COM3_NSYS_Ring_Spin_Left"));
            self->isTurning = yes;
            self->turnsLeft = yes;
            self->frames = 12;
            if (self->chosen == 0)
                self->chosen = MainRing::ENTRIES - 1;
            else
                self->chosen--;
        } else if (asks(MENU_RIGHT) && !self->isTurning) {
            sound_play(NAME("COM3_NSYS_Ring_Spin_Right"));
            goto next;
        } else {
            u8 yes = true;
            if (asks(MENU_LEFT) && !self->isTurning) {
                sound_play(NAME("COM3_NSYS_Ring_Spin_Left"));
                self->isTurning = yes;
                self->turnsLeft = yes;
                self->frames = 12;
                if (self->chosen == 0)
                    self->chosen = MainRing::ENTRIES - 1;
                else
                    self->chosen--;
            } else {
                PadState *pad = &pads_states[0];
                /* matching device: the address of the pad before its buttons. */
                asm("" : "+r"(pad));
                u32 buttons = pad->pressed;
                u32 square = buttons & PAD_SQUARE, triangle = buttons & PAD_TRIANGLE;
                if ((!!square | !!triangle) && !self->isTurning) {
                    sound_play(NAME("COM3_NSYS_Cansel"));
                    return PAUSE_CANCEL;
                }
            }
        }
    }
    return self->chosen;
}

/* ---- The ring for quitting ---------------------------------------------------------------------------------------------- */

void QuitRing_construct(QuitRing *self)
{
    LOAD_LAYOUTS(self->layouts, QuitRing::MOST, "pm_br_yesno");
    f32 length = self->layouts[0]->data->length;
    self->chosen = 0;
    self->angle = 0;
    self->isTurning = false;
    self->end = length - 1.0f;
}

void QuitRing_destruct(QuitRing *self)
{
    freeLayouts(self->layouts, QuitRing::MOST);
}

/* Draws the entries, evenly around the ring, and turns it on by 2 of 60. */
void QuitRing_update(QuitRing *self, f32 opacity, f32 size)
{
    s32 count = self->count;
    if (count > 0) {
        /* matching device: the index is in s2 across the calls, set before the number is copied. */
        register s32 i asm("s2") = 0;
        asm("" : "+r"(i));
        s32 entries = count;
        UiLayout **slot = self->layouts;
        do {
            f32 picture = (f32)i;
            f32 angle = (60.0f / (f32)entries) * picture + (f32)self->angle;
            if (angle >= 60.0f)
                angle -= 60.0f;
            drawEntry(*slot, picture, angle, opacity, size);
            i++;
            slot++;
            entries = self->count;
        } while (i < entries);
    }

    if (self->isTurning) {
        s32 before = self->angle;
        s32 next;
        if (self->turnsLeft) {
            next = before + 2;
            self->angle = next;
            if (next >= 59) {
                next = before - 58;
                /* matching device: keep this apart from the first assignment. */
                asm("" : "+r"(next));
                self->angle = next;
            }
        } else {
            next = before - 2;
            self->angle = next;
            if (next < 2) {
                next = before + 58;
                self->angle = next;
            }
        }
        s32 left = self->frames - 2;
        self->frames = left;
        if (left < 2)
            self->isTurning = false;
    }
}

/* As MainRing_readInput, without the way back. */
void QuitRing_readInput(QuitRing *self)
{
    pauseMenu_pointAt(self->layouts[self->chosen], 0, m2c_ee_vec4_bits(0, 0.02f, 0, 0), 0.08f);
    if (asks(MENU_UP) && !self->isTurning) {
        sound_play(NAME("COM3_NSYS_Ring_Spin_Right"));
        self->turnsLeft = false;
        self->isTurning = true;
        self->frames = 60 / self->count;
        if (self->count - 1 == self->chosen)
            self->chosen = 0;
        else
            self->chosen++;
    } else {
        u8 yes = true;
        if (asks(MENU_DOWN) && !self->isTurning) {
            sound_play(NAME("COM3_NSYS_Ring_Spin_Left"));
            self->isTurning = yes;
            self->turnsLeft = yes;
            self->frames = 60 / self->count;
            if (self->chosen == 0)
                self->chosen = self->count - 1;
            else
                self->chosen--;
        } else {
            u8 yes = true;
            if (asks(MENU_RIGHT) && !self->isTurning) {
                sound_play(NAME("COM3_NSYS_Ring_Spin_Right"));
                self->turnsLeft = false;
                self->isTurning = yes;
                self->frames = 60 / self->count;
                if (self->count - 1 == self->chosen)
                    self->chosen = 0;
                else
                    self->chosen++;
            } else {
                u8 yes = true;
                if (asks(MENU_LEFT) && !self->isTurning) {
                    sound_play(NAME("COM3_NSYS_Ring_Spin_Left"));
                    self->isTurning = yes;
                    self->turnsLeft = yes;
                    self->frames = 60 / self->count;
                    if (self->chosen == 0)
                        self->chosen = self->count - 1;
                    else
                        self->chosen--;
                }
            }
        }
    }
}

/* ---- The ring of the costumes ------------------------------------------------------------------------------------------- */

/* The boy and the girl have costumes of their own. */
void CostumeRing_construct(CostumeRing *self)
{
    UiLayout **slot = self->layouts;
    s32 left = COSTUMES - 1;
    do {
        UiLayout *layout = (UiLayout *)_Znwj(sizeof(UiLayout));
        *slot = layout;
        /* matching device: zeros of another type; as pointers and integers they would be stored after the test below. */
        f32 *fields = (f32 *)layout;
        fields[0] = 0.0f;
        fields[2] = 0.0f;
        fields[1] = 0.0f;
        fields[3] = 0.0f;
        fields[4] = 0.0f;
        fields[5] = 0.0f;
        if (playerStatus.character == PLAYER_BOY) {
            if (!boss_cutinLoader)
                boss_cutinLoader = (UiLoader *)_Znwj(1);
            const char *name = "pm_br_cossel_b";
            const char *folder = "/static";
            const char *file = "ui_static";
            /* matching device: these two come before the name. */
            asm("" : "+r"(folder), "+r"(file));
            Layout_setFile(layout, LayoutFinder_find(boss_cutinLoader, name, folder, file));
        } else {
            Layout_setFile(layout, LayoutFinder_find(loader(), "pm_br_cossel_g", "/static", "ui_static"));
        }
        --left;
        Layout_createSprites(layout, 6);
        Layout_clearFlags(*slot, DRAW_ALWAYS | DRAW_NOW);
        slot++;
    } while (left >= 0);
    self->chosen = 0;
    self->angle = 0;
    /* matching device: the flag is stored last. */
    asm("" : : : "memory");
    self->isTurning = false;
}

void CostumeRing_destruct(CostumeRing *self)
{
    freeLayouts(self->layouts, COSTUMES);
}

/* Then the ring stands still. */
#define HAS_NO_COSTUME(self)                                                                                \
    ((self)->costumes.state[0] != ITEM_OWNED && (self)->costumes.state[1] != ITEM_OWNED &&                \
     (self)->costumes.state[2] != ITEM_OWNED && (self)->costumes.state[3] != ITEM_OWNED &&                \
     (self)->costumes.state[4] != ITEM_OWNED && (self)->costumes.state[5] != ITEM_OWNED &&                \
     (self)->costumes.state[6] != ITEM_OWNED)

/* Draws the costumes and turns the ring on. All seven layouts are the same; the parts of the right costume are switched on, or
 * the part "q", a question mark. */
void CostumeRing_update(CostumeRing *self, f32 opacity, f32 size)
{
    char name[16];
    s32 i, fromFront;
    /* matching device: the number of the part is in s3 across the calls. */
    register s32 piece asm("s3");
    f32 angle;

    for (i = 0; i < COSTUMES; i++) {
        angle = (f32)i * 8.999999f + (f32)self->angle;
        if (angle >= 63.0f)
            angle -= 63.0f;
        if (self->costumes.state[i] == ITEM_OWNED) {
            if (playerStatus.character == PLAYER_BOY) {
                for (piece = 0; piece < costumeRing_boyPieces[i]; piece++) {
                    sprintf(name, "%s%d", costumeRing_boyNames[i], piece);
                    Layout_setPictureFlags(self->layouts[i], Layout_findPictureOrFirst(self->layouts[i], name), DRAW_NOW);
                }
            } else {
                for (piece = 0; piece < costumeRing_girlPieces[i]; piece++) {
                    sprintf(name, "%s%d", costumeRing_girlNames[i], piece);
                    Layout_setPictureFlags(self->layouts[i], Layout_findPictureOrFirst(self->layouts[i], name), DRAW_NOW);
                }
            }
        } else {
            Layout_setPictureFlags(self->layouts[i], Layout_findPictureOrFirst(self->layouts[i], "q"), DRAW_NOW);
        }
        Layout_setFrame(self->layouts[i], angle * size);
        fromFront = (s32)angle;
        if (angle > 31.0f)
            fromFront = int_abs((s32)(angle - 63.0f));
        if (fromFront < 6)
            Layout_setOpacity(self->layouts[i], (f32)(30 - fromFront) * opacity * 0.026666665f + 0.2f, 0);
        else
            Layout_setOpacity(self->layouts[i], (f32)(30 - fromFront) * opacity * 0.013333333f + 0.2f, 0);
    }

    if (HAS_NO_COSTUME(self))
        self->isTurning = false;
    if (self->isTurning) {
        if (self->turnsLeft) {
            self->angle += self->step;
            if (self->angle >= 63)
                self->angle -= 63;
        } else {
            self->angle -= self->step;
            if (self->angle <= 0)
                self->angle += 63;
        }
        if (--self->frames <= 0)
            self->isTurning = false;
    }
}

/* Puts the pointer on the costume in front and turns the ring to the next one that the player has, in 9 frames: faster if it
 * is further away. */
void CostumeRing_readInput(CostumeRing *self)
{
    if (HAS_NO_COSTUME(self))
        return;
    b8 yes = true;
    pauseMenu_pointAt(self->layouts[self->chosen], 0, m2c_ee_vec4_bits(-0.03f, 0.03f, 0.0f, 0.0f), 0.08f);
    MenuPad *pad = menuKeys;
    if ((MenuKeys_get(pad, 4) == MENU_UP | MenuKeys_get(pad, 4) == MENU_RIGHT) & !self->isTurning) {
        sound_play(NAME("COM3_NSYS_Ring_Spin_Right"));
        self->step = CostumeRing_countSteps(self, self->chosen, true);
        s32 chosen = self->chosen + CostumeRing_countSteps(self, self->chosen, true);
        self->chosen = chosen;
        if (chosen >= COSTUMES)
            self->chosen = chosen - COSTUMES;
        self->isTurning = yes;
        self->frames = 9;
        self->turnsLeft = false;
    } else if ((MenuKeys_get(pad, 4) == MENU_DOWN | MenuKeys_get(pad, 4) == MENU_LEFT) & !self->isTurning) {
        sound_play(NAME("COM3_NSYS_Ring_Spin_Left"));
        self->step = CostumeRing_countSteps(self, self->chosen, false);
        s32 chosen = self->chosen - CostumeRing_countSteps(self, self->chosen, false);
        self->chosen = chosen;
        if (chosen < 0)
            self->chosen = chosen + COSTUMES;
        self->isTurning = yes;
        self->frames = 9;
        self->turnsLeft = yes;
    }
}

/* A new name begins large, at the side, and moves to its place. */
static inline void beginName(PauseName *name, u32 chosen, u8 again)
{
    if (name->chosen != chosen || again) {
        name->size = 1.86f;
        name->offset = 1.0f;
        name->speed = 0.32f;
    }
    name->chosen = chosen;
}

/* Shows the name of the costume at this place of the ring, 0 to 6. `again`: also begin again if it is the same as before.
 * It is hidden only if the state is 0; ITEM_LOCKED is 1, so that a locked one is shown too. The test takes the state of the costume
 * before it, probably a mistake: places count from 0, costumes from 1. */
void CostumeName_show(PauseName *self, u32 costume, u8 again)
{
    s32 picture = costume;
    switch (costume) {
    case 0: picture = 0; break;
    case 1: picture = 2; break;
    case 2: picture = 1; break;
    case 3: picture = 6; break;
    case 4: picture = 3; break;
    case 5: picture = 9; break;
    case 6: picture = 5; break;
    }

    Layout_setTextureFrame(self->layout, (f32)picture);
    u32 player = (u32)&playerStatus;
    /* matching device: keep the address of the state in a register. */
    asm("" : "+r"(player));
    s32 *place = (s32 *)(player + costume * sizeof(s32));
    if (place[7])                                   /* items.costumes[costume]: it should be costume + 1 (probably) */
        self->isShown = true;
    else
        self->isShown = false;
    beginName(self, costume, again);
}

/* Draws a name and moves it on. While it is still large, it is dark and blended in another way. */
static inline __attribute__((always_inline)) void updateName(PauseName *name, f32 opacity)
{
    if (name->isShown) {
        f32 zero = 0;
        Layout_setFlags(name->layout, DRAW_NOW);
        Layout_setOffset(name->layout, name->offset * 0.8f, zero);
        Layout_setPictureScale(name->layout, 0, name->size, name->size);
        if (name->size > 1.1f) {
            Layout_setOpacity(name->layout, opacity * name->offset, 0);
            Layout_setColor(name->layout, 0.2f, 0.2f, 0.2f);
            Layout_setPictureBlend(name->layout, 0, 1);
        } else {
            Layout_setOpacity(name->layout, opacity < zero ? zero : opacity, 0);
            Layout_setColor(name->layout, 1.0f, 1.0f, 1.0f);
            Layout_setPictureBlend(name->layout, 0, 0);
        }
    }
    if (name->size > 1.0f)
        name->size = name->size - name->speed;
    else if (name->size < 1.0f)
        name->size = name->size + name->speed;
    if (name->offset > 0.0f) {
        name->isRising = false;
        name->offset = name->offset - name->speed;
    } else if (name->offset < 0.0f) {
        name->isRising = true;
        name->offset = name->offset + name->speed;
    }
    u8 rising = name->isRising;
    name->speed = name->speed * 0.86f;
    if (name->wasRising != rising)
        name->speed = name->speed * 0.48f;
    name->wasRising = rising;
}

void CostumeName_update(PauseName *self, f32 opacity)
{
    updateName(self, opacity);
}

/* ---- The ring of the gadgets -------------------------------------------------------------------------------------------- */

/* The models are loaded later, in GadgetRing_open. */
void GadgetRing_construct(GadgetRing *self)
{
    Matrix_construct(&self->place);
    /* matching device: an empty loop, the constructors of something that has seven members and nothing to do. */
    s32 i = 6;
    while (--i != -1) {
    }
    MenuModel **model = self->models;
    for (i = 6; i >= 0; i--)
        *model++ = 0;
    self->remoteControl = 0;
}

void GadgetRing_destruct(GadgetRing *self)
{
    for (s32 i = 0; i < GADGETS; i++) {
        if (self->models[i]) {
            Model_clear(self->models[i]);
            self->models[i] = 0;
        }
    }
    if (self->remoteControl) {
        Model_clear(self->remoteControl);
        self->remoteControl = 0;
    }
}

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: the register vf0 of the vector unit, always 0 0 0 1, supplies the last number of a row. */
register v4sf vectorZero asm("vf0");

static inline u128 packVector(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the numbers in pairs. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* A matrix that only moves. */
static inline ModelMatrix translation(u128 position)
{
    ModelMatrix matrix;
    Matrix_construct(&matrix);
    v2di zero = (v2di)(__int128_t)0;
    v2di zeroOne = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vectorZero));
    u128 row1 = (u128)__builtin_mips5900_pcpyud(zeroOne, zero);
    v4sf last;
    last = __builtin_mips5900_vmove(7, (v4sf)position, last);
    u128 row3 = (u128)__builtin_mips5900_vmove(8, vectorZero, last);
    matrix.row[3] = row3;
    u128 row0 = (u128)__builtin_mips5900_prot3w((v4si)row1);
    matrix.row[1] = row1;
    u128 row2 = (u128)__builtin_mips5900_prot3w((v4si)row0);
    matrix.row[0] = row0;
    matrix.row[2] = row2;
    return ModelMatrix(matrix);
}

/* Loads the models when the page opens: one for each gadget the player has, a question mark for the others. The boy and the
 * girl have different ones. `chosen` stands in front, the others follow at a seventh of a turn each, from 140 degrees on.
 * If a model is still there from the last time, it stays, even if the player has found the gadget since. */
void GadgetRing_open(GadgetRing *self, s32 chosen)
{
    PlayerStatus *player = &playerStatus;
    s32 i = GADGETS - 1;

    /* matching device: both branches do the same; they end a block, so that the first loop gets its own counter. */
    if (player->character == PLAYER_BOY)
        self->owned[0] = player->items.gadgets[1];
    else
        self->owned[0] = player->items.gadgets[1];
    self->owned[1] = player->items.gadgets[2];
    self->owned[2] = player->items.gadgets[3];
    self->owned[3] = player->items.gadgets[4];
    self->owned[4] = player->items.gadgets[5];
    self->owned[5] = player->items.gadgets[6];
    self->owned[6] = player->items.gadgets[7];
    s32 place = 0;
    do {
        self->floating[place] = 0.0f;
        self->shade[place] = 0.6f;
        place++;
    } while (--i >= 0);
    /* matching device: copy the rows in this order. */
    ModelMatrix start = translation(packVector(0.0f, 0.0f, 1.0f, 0.0f));
    self->place.row[2] = start.row[2];
    self->place.row[0] = start.row[0];
    self->place.row[3] = start.row[3];
    self->place.row[1] = start.row[1];
    simd::Octaword name;

    if (player->character == PLAYER_BOY) {
        for (i = 0; i < GADGETS; i++) {
            if (!self->models[i]) {
                if (self->owned[i] == ITEM_OWNED) {
                    switch (i) {
                    case PAUSE_CLUB: name = NAME("gm_b_clb"); break;
                    case PAUSE_NET: name = NAME("gm_b_net"); break;
                    case PAUSE_RADAR: name = NAME("gm_b_rad"); break;
                    case PAUSE_HOOP: name = NAME("gm_b_hop"); break;
                    case PAUSE_SLINGSHOT: name = NAME("gm_b_slg"); break;
                    case PAUSE_CAR: name = *playerCar_getModelName(); break;
                    case PAUSE_FLYER: name = NAME("gm_b_fly"); break;
                    }
                } else {
                    name = NAME("gm_ques_model");
                }
                MenuModel *model = screenModels_create(name, self->place);
                void *animator = model->animator;
                self->models[i] = model;
                switch (i) {
                case PAUSE_CLUB: Animator_setMotionByName(animator, NAME("gm_b_clb_sel")); break;
                case PAUSE_NET: Animator_setMotionByName(animator, NAME("gm_b_net_sel")); break;
                case PAUSE_RADAR: Animator_setMotionByName(animator, NAME("gm_b_rad_sel")); break;
                case PAUSE_HOOP: Animator_setMotionByName(animator, NAME("gm_b_hop_sel")); break;
                case PAUSE_SLINGSHOT: Animator_setMotionByName(animator, NAME("gm_b_slg_sel")); break;
                case PAUSE_CAR: Animator_setMotionByName(animator, NAME("gm_b_rcc_1_sel")); break;
                case PAUSE_FLYER: Animator_setMotionByName(animator, NAME("gm_b_fly_sel")); break;
                }
            }
        }
        if (!self->remoteControl) {
            MenuModel *model = screenModels_create(NAME("gm_b_rcc_prop"), self->place);
            void *animator = model->animator;
            static const NameText text = {"gm_b_rcc_prop_sel"};
            /* matching device: the halves are copied one by one, to keep them in front of the next line. */
            simd::Octaword animation;
            animation.lo = ((const simd::Octaword &)text).lo;
            animation.hi = ((const simd::Octaword &)text).hi;
            self->remoteControl = model;
            Animator_setMotionByName(animator, animation);
            self->remoteControl->isVisible = false;
        }
    } else {
        for (i = 0; i < GADGETS; i++) {
            if (!self->models[i]) {
                if (self->owned[i] == ITEM_OWNED) {
                    switch (i) {
                    case PAUSE_CLUB: name = NAME("gm_g_clb"); break;
                    case PAUSE_NET: name = NAME("gm_g_net"); break;
                    case PAUSE_RADAR: name = NAME("gm_g_rad"); break;
                    case PAUSE_HOOP: name = NAME("gm_g_hop"); break;
                    case PAUSE_SLINGSHOT: name = NAME("gm_g_slg"); break;
                    case PAUSE_CAR: name = *playerCar_getModelName(); break;
                    case PAUSE_FLYER: name = NAME("gm_g_fly"); break;
                    }
                } else {
                    name = NAME("gm_ques_model");
                }
                MenuModel *model = screenModels_create(name, self->place);
                void *animator = model->animator;
                self->models[i] = model;
                switch (i) {
                case PAUSE_CLUB: Animator_setMotionByName(animator, NAME("gm_g_clb_sel")); break;
                case PAUSE_NET: Animator_setMotionByName(animator, NAME("gm_g_net_sel")); break;
                case PAUSE_RADAR: Animator_setMotionByName(animator, NAME("gm_g_rad_sel")); break;
                case PAUSE_HOOP: Animator_setMotionByName(animator, NAME("gm_g_hop_sel")); break;
                case PAUSE_SLINGSHOT: Animator_setMotionByName(animator, NAME("gm_g_slg_sel")); break;
                case PAUSE_CAR: Animator_setMotionByName(animator, NAME("gm_g_rcc_sel")); break;
                case PAUSE_FLYER: Animator_setMotionByName(animator, NAME("gm_g_fly_sel")); break;
                }
            }
        }
        if (!self->remoteControl) {
            MenuModel *model = screenModels_create(NAME("gm_g_rcc_prop"), self->place);
            void *animator = model->animator;
            static const NameText text = {"gm_g_rcc_prop_sel"};
            /* matching device: the halves are copied one by one, to keep them in front of the next line. */
            simd::Octaword animation;
            animation.lo = ((const simd::Octaword &)text).lo;
            animation.hi = ((const simd::Octaword &)text).hi;
            self->remoteControl = model;
            Animator_setMotionByName(animator, animation);
            self->remoteControl->isVisible = false;
        }
    }

    s32 next = chosen;
    for (s32 n = 0; n < GADGETS; n++) {
        self->target[next] = self->angle[next] = n * 0.8971428f + 2.4422219f;
        next = next != GADGETS - 1 ? next + 1 : 0;
    }
    self->chosen = chosen;
    self->turnsLeft = true;
    self->isTurning = false;
}

/* GadgetRing_update stands here in the executable; it is in pause/GadgetRing_update.cpp, because it needs another option of the
 * compiler. */

/* Puts the pointer on the model in front and turns the ring by one place when the player asks for it. A gadget that the player
 * does not have stays in front for a few frames only, then the ring turns on in the same direction. */
void GadgetRing_readInput(GadgetRing *self)
{
    void *camera = screenModels_getCamera();
    Point place;
    place.quad = SceneCamera_toScreen(camera, Model_getPosition(self->models[self->chosen]));
    f32 x, y;
    /* matching device: both numbers in one expression, so that they get places on the stack of their own. */
    x = (place[0] + 1.0f) * 0.5f, y = (place[1] + 1.0f) * 0.5f;
    MenuPointer_moveTo(pauseMenu_pointer, x, y, 0.08f);

    b8 forward;
    if (self->owned[self->chosen] == ITEM_OWNED) {
        if (asksFor(MENU_UP) && !self->isTurning)
            forward = true;
        else if (asksFor(MENU_DOWN) && !self->isTurning)
            forward = false;
        else if (asksFor(MENU_RIGHT) && !self->isTurning)
            forward = true;
        else if (asksFor(MENU_LEFT) && !self->isTurning)
            forward = false;
        else
            return;
    } else {
        if (--self->delay != -1)
            return;
        forward = !self->turnsLeft;
    }
    self->isTurning = true;
    s32 entry = self->chosen;
    s32 i;
    for (i = 0; i < GADGETS; i++) {
        self->angle[entry] = i * 0.8971428f + 2.4422219f;
        entry = entry >= 6 ? entry - 6 : entry + 1;
    }
    if (forward) {
        sound_play(NAME("COM3_NSYS_Ring_Spin_Right"));
        if (self->chosen >= 6)
            self->chosen = self->chosen - 6;
        else
            self->chosen = self->chosen + 1;
        self->turnsLeft = false;
    } else {
        sound_play(NAME("COM3_NSYS_Ring_Spin_Left"));
        if (self->chosen <= 0)
            self->chosen = self->chosen + 6;
        else
            self->chosen = self->chosen - 1;
        self->turnsLeft = true;
    }
    entry = self->chosen;
    for (i = 0; i < GADGETS; i++) {
        self->target[entry] = i * 0.8971428f + 2.4422219f;
        entry = entry >= 6 ? entry - 6 : entry + 1;
    }
}

/* ---- The headline and the name of the gadget --------------------------------------------------------------------------- */

/* Draws the headline; it unfolds from its middle line as the opacity rises. */
void PauseTitle_update(PauseTitle *self, f32 opacity)
{
    Layout_setFlags(self->layout, DRAW_NOW);
    Layout_stretchHeight(self->layout, opacity, 5.0f);
    if (opacity < 0.0f)
        Layout_setOpacity(self->layout, 0.0f, 0);
    else
        Layout_setOpacity(self->layout, opacity, 0);
    if (!self->showsExitMessage)
        Layout_clearPictureFlags(self->layout, self->exitMessage, DRAW_ALWAYS | DRAW_NOW);
}

/* Takes the headline for a page: its number (PauseEntry) is the number of the picture. The question on the page for quitting
 * has a picture for each case: 4 back to the title (demo, "survival", where the player chooses stages), 2 in the mode 4,
 * 0 for leaving an ordinary stage. */
void PauseTitle_setPage(PauseTitle *self, f32 page)
{
    Layout_setTextureFrame(self->layout, page);
    if (page == PAUSE_QUIT)
        self->showsExitMessage = true;
    else
        self->showsExitMessage = false;

    if (isDemo() || gameProgress_isSurvival())
        Layout_setPictureTextureFrame(self->layout, self->exitMessage, 4.0f);
    else if (gameMode_isFreePlay())
        Layout_setPictureTextureFrame(self->layout, self->exitMessage, 2.0f);
    else if (!gameMode_isTimeAttack() && presentStage_isTravelStation())
        Layout_setPictureTextureFrame(self->layout, self->exitMessage, 4.0f);
    else
        Layout_setPictureTextureFrame(self->layout, self->exitMessage, 0.0f);
}

/* Shows the name of the gadget at this place of the ring. As CostumeName_show, with the same shift by one in the test. The
 * numbers 7 to 9 have pictures, but no place on the ring. */
void GadgetName_show(PauseName *self, u32 gadget, u8 again)
{
    s32 picture;
    switch (gadget) {
    case PAUSE_CLUB: picture = 2; break;
    case PAUSE_NET: picture = 0; break;
    case PAUSE_RADAR: picture = 1; break;
    case PAUSE_HOOP: picture = 6; break;
    case PAUSE_SLINGSHOT: picture = 3; break;
    case PAUSE_CAR:
    case 9: picture = 9; break;
    case PAUSE_FLYER: picture = 10; break;
    case 7: picture = 7; break;
    case 8: picture = 8; break;
    default: return;
    }

    Layout_setTextureFrame(self->layout, (f32)picture);
    u32 player = (u32)&playerStatus;
    /* matching device: keep the address of the state in a register. */
    asm("" : "+r"(player));
    s32 *place = (s32 *)(player + gadget * sizeof(s32));
    if (place[15])                                  /* items.gadgets[gadget]: it should be gadget + 1 (probably) */
        self->isShown = true;
    else
        self->isShown = false;
    beginName(self, gadget, again);
}

void GadgetName_update(PauseName *self, f32 opacity)
{
    updateName(self, opacity);
}

/* ---- The task ------------------------------------------------------------------------------------------------------------ */

void PauseMenuTask_delete(PauseMenuTask *self)
{
    self->vtable = SceneProcess_vtable;
    _ZdlPv(self);
}

void PauseMenuTask_destruct(PauseMenuTask *self)
{
    self->vtable = SceneProcess_vtable;
}

/* Every frame of a stage: calls the present step. While the menu is open, it also draws the pointer and the still picture of
 * the scene. */
void PauseMenuTask_run(PauseMenuTask *self)
{
    if (stage_isSnakeGame()) {
        mgsPause_update();
        return;
    }
    if (D_00635548)
        return;
    if (pauseMenu_request == PAUSE_CLOSED)
        self->frames = 0;
    else
        self->frames = self->frames < 128 ? self->frames + 1 : 128;
    StepRunner_run(&pauseMenu_step);
    if (pauseMenu_isOpen()) {
        MenuPointer_update(pauseMenu_pointer);
        MenuPointer_draw(pauseMenu_pointer);
        pauseMenu_drawGrey(self->frames);
        if (GadgetButtons_getReelState(gadgetButtons_instance))
            GadgetButtons_closeReel(gadgetButtons_instance, 1);
    }
}

/* How many places the ring has to turn from the costume `from` to the next one that the player has. */
s32 CostumeRing_countSteps(CostumeRing *self, s32 from, u8 forward)
{
    s32 count = 0;
    s32 place;
    if (forward)
        place = StepRunner_cycleUpInt(&pauseMenu_step, from, 1, COSTUMES - 1, 0);
    else
        place = StepRunner_cycleDownInt(&pauseMenu_step, from, 1, 0, COSTUMES - 1);
    while (self->costumes.state[place] != ITEM_OWNED) {
        if (forward)
            place = StepRunner_cycleUpInt(&pauseMenu_step, place, 1, COSTUMES - 1, 0);
        else
            place = StepRunner_cycleDownInt(&pauseMenu_step, place, 1, 0, COSTUMES - 1);
        count++;
    }
    return count + 1;
}
