#ifndef GAME_MENUS_STATUS_DISPLAY_INTERNAL_H
#define GAME_MENUS_STATUS_DISPLAY_INTERNAL_H

/*
 * What src/game/menus/status_display.cpp and the files in src/game/menus/status_display/ share: names, the state of the player,
 * functions of other original files and the loading of layouts.
 */
#include "game/menus/gadget_buttons.h"
#include "game/menus/player_status.h"
#include "game/menus/status_display.h"
#include "m2c_ee_packed.h"

typedef s32 Words __attribute__((vector_size(16)));

/* A name of a sound, a stage or a value: 32 bytes, copied as two registers. */
struct Name {
    Words words[2];
    Name() {}
    Name(const Name &other)
    {
        words[0] = other.words[0];
        words[1] = other.words[1];
    }
};

struct NameText {
    char text[32];
} __attribute__((aligned(16)));

/* A text as a name of 32 bytes: a Name, and a plain one for the styles of texts. */
#define TEXT32(type, string) (*(const type *)({ static const NameText constant = {string}; &constant; }))
#define NAME(string) TEXT32(Name, string)
#define STYLE(string) TEXT32(simd::Octaword, string)

/* A text as a name of 16 bytes. */
#define NAME16(string) (*({ static const char constant[16] __attribute__((aligned(16))) = string; (const s128 *)constant; }))

/* Flags of the sprites, see parts.h. */
enum { SPRITE_DRAWN_ALWAYS = 4, SPRITE_DRAWN_NOW = 8, SPRITE_DRAWN = 4 | 8 };

/* Layers of sprites. */
enum { COUNTER_LAYER = 4, FRONT_LAYER = 7 };

/* What a gadget button can hold, as far as the displays ask for it. */
extern "C" {
extern PlayerStatus playerStatus;
}


/* The gadget that the player has in the hand. */
static inline s32 gadgetInHand(const PlayerStatus *player)
{
    const s32 *button = player->items.buttons;
    button += player->selected;
    return *button;
}

enum { NO_LIMIT = -1 };

/* A part of the player that knows what they are doing. */
struct PlayerAction {
    virtual s32 kind();             /* the number of the action. Hiding the displays: 41, 15 and others, see below */
};

struct MainPlayer {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual void virtual_14();
    virtual void virtual_18();
    virtual void virtual_1C();
    virtual void virtual_20();
    virtual void virtual_24();
    virtual void virtual_28();
    virtual void virtual_2C();
    virtual s32 virtual_30();       /* without it the screen of the radar stays closed */
};

struct Player {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void *query(s128 part);
};

struct LayoutLoader {};             /* finds the data of layouts */
struct NamedValues;                 /* see parts.h */
struct TextLabel;                   /* a text on the screen */
struct Random;

/* One number of a vector. */
struct Place;

struct PlaceLane {
    Place *const place;
    const s32 lane;
    PlaceLane(Place *place_, s32 lane_) : place(place_), lane(lane_) {}
    operator f32() const;
};

struct Place {
    s128 quad;
    PlaceLane operator[](s32 lane) { return PlaceLane(this, lane); }
};

inline PlaceLane::operator f32() const
{
    s128 shifted;
    /* matching device: the number is shifted to the lowest place; the nops keep the distance that mtsab needs. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(lane * 4), "r"(place->quad));
    f32 number;
    /* matching device: takes the lowest word of the 128 bits as a float. */
    asm("sll %0,%1,0" : "=r"(number) : "r"(shifted));
    return number;
}

extern "C" {
extern f32 game_pictureRate;              /* frames for each second */
#ifdef VERSION_SCES_53642
extern u8 language_isEuropean;               /* a European edition (Edition 4 to 13) */
#endif
extern s32 D_0064991C;              /* PlayerStatus::Gear::costume by its own address */
extern u8 preference_hide_cockpit;               /* the displays are not drawn (probably) */
extern PadState pads_states;
extern s32 D_00649990;              /* PlayerStatus::Gear::shell by its own address */
extern Random gameRandom;
extern LayoutLoader *boss_cutinLoader;    /* made when it is first needed */
extern StatusEnergy *D_006A3318;
extern GadgetButtons *gadgetButtons_instance;
extern s32 caughtNames_texts[CaughtNames::LINES];       /* handles; 0 for no text */

void *_Znwj(u32) throw();
void _ZdlPv(void *) throw();
s32 sprintf(char *, const char *, ...);
s32 strcmp(const char *, const char *) throw();
s32 strncmp(const char *, const char *, u32) throw();
f32 sinf(f32);
Player *getPlayer();

StatusValues *statusValues_get();
const Name *stage_getAreaName();        /* the name of the present stage */
s32 gameMode_isTutorial();                /* "game_mode" is 1 or 2: there are no monkeys to count */
s32 gameMode_isTimeAttack();                /* "game_mode" is 3: time attack */
s32 gameMode_isFreePlay();                /* "game_mode" is 4: free play */
bool presentStage_isTomoOrSpaceInStory();               /* the player is in the stage "tomo..." or "space..." of the value "stage_progress" */
NamedValues *getGameValues() throw();
Name Variables_getText(NamedValues *, const Name &) throw();
s32 costumeMenu_isOpen();           /* the player is choosing a costume */
s32 monkeyCamera_isOpen();          /* a monkey is introduced, see monkey_camera.h; then the picture of the radar closes at once */
s32 GadgetButtons_getReelState(GadgetButtons *); /* ReelState */
s32 pauseMenu_isOpen();
s32 stageTime_getHundredths();
s32 Random_int(Random *, s32 low, s32 high);
s32 sound_play(const Name &);    /* plays a sound */
void *filmEffect_getInstance(s32 remove);    /* the vibration of the controllers */
void FilmEffect_drawColor(void *, s32, f32, f32, f32, f32);    /* starts a vibration */

/* The displays that are made when they are first asked for; with 1 they are deleted. */
SlingSight *SlingSight_get(s32 remove);
CookieCrumbs *CookieCrumbs_get(s32 remove);

s32 spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer) throw();
void *LayoutFinder_find(LayoutLoader *, const char *name, const char *file, const char *node);
void Layout_visitPictures(UiLayout *);
void Layout_setFile(UiLayout *, void *data);
void Layout_clear(UiLayout *) throw();
void Layout_createSprites(UiLayout *, s32 layer);
void Layout_setPictureTexture(UiLayout *, s32 part, const char *texture, s32 layer);       /* another texture */
s32 Layout_findPictureOrFirst(UiLayout *, const char *name);
UiSprite *Layout_getSprite(UiLayout *, s32 part);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, u32 flags);
void Layout_setTextureMode(UiLayout *, s32 mode);
void Layout_setPictureGrowPoint(UiLayout *, s32 part, f32, f32);     /* the point around which it is scaled (probably) */
/* Opacity and color. The number between or behind them: 1 also changes parts of parts (probably). */
void Layout_setOpacity(UiLayout *, f32 opacity, u8);
void Layout_setPictureOpacity(UiLayout *, s32 part, u8, f32 opacity);
f32 Layout_getPictureOpacity(UiLayout *, s32 part);                /* the opacity */
void Layout_setPictureBrightness(UiLayout *, s32 part, f32 light);
void Layout_setColor(UiLayout *, f32 red, f32 green, f32 blue);
void Layout_setPictureColor(UiLayout *, s32 part, u8, f32 red, f32 green, f32 blue);
/* Moves and stretches: the whole layout, one part. */
void Layout_setOffset(UiLayout *, f32 x, f32 y);
void Layout_setPictureOffset(UiLayout *, s32 part, f32 x, f32 y);
void Layout_setPictureScale(UiLayout *, s32 part, f32 scaleX, f32 scaleY);
/* The middle of a part (corner 4) on the screen; and how far the animation moved a part down. */
Place Layout_getPicturePoint(UiLayout *, s32 part, s32 corner);
f32 Layout_getPictureOffsetY(UiLayout *, s32 part);
/* These set the layout or a part to a frame of its animations: */
void Layout_setFrame(UiLayout *, f32 frame);              /* all of them */
void Layout_setPictureFrame(UiLayout *, s32 part, f32 frame);
void Layout_setPlaceFrame(UiLayout *, f32 frame);              /* the place */
void Layout_setOpacityFrame(UiLayout *, f32 frame);              /* the opacity */
void Layout_setTextureFrame(UiLayout *, f32 frame);              /* the position */
void Layout_setPictureTextureFrame(UiLayout *, s32 part, f32 frame);    /* the picture: for a digit the digit itself */
void Layout_setScaleFrame(UiLayout *, f32 frame, f32 scaleX, f32 scaleY);              /* the scale */
void Layout_setPictureScaleFrame(UiLayout *, s32 part, f32 frame, f32 scaleX, f32 scaleY);
/* A part of the texture of a part: left, right and two offsets (probably). */
void Layout_insetPictureTexture(UiLayout *, s32 part, f32, f32, f32, f32);

/* texts, see parts.h */
s32 text_create(const char *file, const char *key, simd::Octaword style);
void TextLabel_setListener(TextLabel *, simd::Octaword effect);
void TextLabel_setStays(TextLabel *, s32 stays);
f32 TextLabel_setOpacity(TextLabel *, f32 opacity);
void TextLabel_setScreenPlace(TextLabel *, s128 place);
void TextLabel_setScale(TextLabel *, s128 size);
void CTask_kill(TextLabel *);
TextLabel *SHandle_h2p(s32 handle);
s32 SHandle_isAlive(s32 handle);           /* only its lowest byte counts */
}

extern "C" {
/* The two copies of each constructor and destructor: the first is made for classes below this one, and nobody calls it. */
void ChipCounter_construct_base(ChipCounter *self);
void ChipCounter_construct(ChipCounter *self);
void ChipCounter_destruct_base(ChipCounter *self);
void ChipCounter_destruct(ChipCounter *self);
void MonkeyCounter_construct_base(MonkeyCounter *self);
void MonkeyCounter_construct(MonkeyCounter *self);
void MonkeyCounter_destruct_base(MonkeyCounter *self);
void MonkeyCounter_destruct(MonkeyCounter *self);
void LifeCounter_construct_base(LifeCounter *self);
void LifeCounter_construct(LifeCounter *self);
void LifeCounter_destruct_base(LifeCounter *self);
void LifeCounter_destruct(LifeCounter *self);
void ShellDisplay_construct_base(ShellDisplay *self);
void ShellDisplay_construct(ShellDisplay *self);
void ShellDisplay_destruct_base(ShellDisplay *self);
void ShellDisplay_destruct(ShellDisplay *self);
void SlingSight_construct_base(SlingSight *self);
void SlingSight_construct(SlingSight *self);
void SlingSight_destruct_base(SlingSight *self);
void SlingSight_destruct(SlingSight *self);
void RadarDisplay_construct_base(RadarDisplay *self);
void RadarDisplay_construct(RadarDisplay *self);
void RadarDisplay_destruct_base(RadarDisplay *self);
void RadarDisplay_destruct(RadarDisplay *self);
void SwimGauge_construct_base(SwimGauge *self);
void SwimGauge_construct(SwimGauge *self);
void SwimGauge_destruct_base(SwimGauge *self);
void SwimGauge_destruct(SwimGauge *self);
void RobotDisplay_construct_base(RobotDisplay *self);
void RobotDisplay_construct(RobotDisplay *self);
void RobotDisplay_destruct_base(RobotDisplay *self);
void RobotDisplay_destruct(RobotDisplay *self);
void RadarPicture_construct_base(RadarPicture *self);
void RadarPicture_construct(RadarPicture *self);
void RadarPicture_destruct_base(RadarPicture *self);
void RadarPicture_destruct(RadarPicture *self);
void CaughtNames_construct_base(CaughtNames *self);
void CaughtNames_construct(CaughtNames *self);
void CaughtNames_destruct_base(CaughtNames *self);
void CaughtNames_destruct(CaughtNames *self);
void CookieCrumbs_construct_base(CookieCrumbs *self);
void CookieCrumbs_construct(CookieCrumbs *self);
void CookieCrumbs_destruct_base(CookieCrumbs *self);
void CookieCrumbs_destruct(CookieCrumbs *self);
void FreePlaySign_construct_base(FreePlaySign *self);
void FreePlaySign_construct(FreePlaySign *self);
void FreePlaySign_destruct_base(FreePlaySign *self);
void FreePlaySign_destruct(FreePlaySign *self);
void StageClock_construct_base(StageClock *self);
void StageClock_construct(StageClock *self);
void StageClock_destruct_base(StageClock *self);
void StageClock_destruct(StageClock *self);
void FirstPersonHelp_construct_base(FirstPersonHelp *self);
void FirstPersonHelp_construct(FirstPersonHelp *self);
void FirstPersonHelp_destruct_base(FirstPersonHelp *self);
void FirstPersonHelp_destruct(FirstPersonHelp *self);
void statusDisplay_constructStatics(s32 isConstruction, s32 priority);
void statusDisplay_constructStaticsAtStart();
}

static inline void playSound(Name name)
{
    sound_play(name);
}

/* ---- Loading and freeing layouts ------------------------------------------------------------------------------------- */

static inline LayoutLoader *getLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutLoader;
    return boss_cutinLoader;
}

static inline UiLayout *clearLayout(UiLayout *layout)
{
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    return layout;
}

static inline UiLayout *newLayout()
{
    return clearLayout((UiLayout *)_Znwj(sizeof(UiLayout)));
}

/* Loads a layout into `slot` and takes the flags away from all of its parts, so that nothing is drawn yet. A macro, because the
 * compiler puts the address of the name in another place if it is the argument of a function. */
#define LOAD_LAYOUT(slot, name, number, flags)                                                          \
    do {                                                                                                \
        UiLayout *made = newLayout();                                                                   \
        slot = made;                                                                                    \
        Layout_setFile(made, LayoutFinder_find(getLoader(), name, "/static", "ui_static"));                  \
        Layout_createSprites(made, number);                                                                    \
        Layout_clearFlags(slot, flags);                                                                     \
    } while (0)

static inline void deleteLayout(UiLayout *layout)
{
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
}

/* The destructors of most displays free the pictures twice; the second time there are none left. */
static inline void freeLayout(UiLayout *&slot)
{
    Layout_clear(slot);
    deleteLayout(slot);
}

/* ---- The player ------------------------------------------------------------------------------------------------------ */

/* What the player is doing. */
static inline PlayerAction *actionOf(Player *player) { return (PlayerAction *)player->query(NAME16("player")); }

/* ---- Chips ----------------------------------------------------------------------------------------------------------- */

/* matching device: the larger and the smaller of two words as one instruction for packed words, and its lowest word. */
static inline u128 maxWord(s32 a, s32 b) { u128 r; asm("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline u128 minWord(s32 a, s32 b) { u128 r; asm("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s32 lowWord(u128 v) { s32 r; asm("sll %0,%1,0" : "=r"(r) : "r"(v)); return r; }

static inline s32 clampChips(s32 chips)
{
    return lowWord(minWord(lowWord(maxWord(chips, 0)), MAX_CHIPS));
}

/* ---- Monkeys --------------------------------------------------------------------------------------------------------- */

/* matching device: compares four words and packs the result; the last three instructions stay together. */
static inline bool same(Words a, Words b)
{
    s32 answer;
    Words equal = __builtin_mips5900_pceqw(a, b);
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(answer) : "r"(equal));
    return answer;
}

static inline bool same(const Name *a, Name b)
{
    return same(a->words[0], b.words[0]) && same(a->words[1], b.words[1]);
}

/* The counter does not exist in the first stage, in the stages of the bosses and in the modes 1 and 2. A macro, because each
 * function has the names once more. */
#define RETURN_WITHOUT_MONKEYS()                                \
    if (same(stage_getAreaName(), NAME("zero_a"))) return;          \
    if (same(stage_getAreaName(), NAME("boss1_a"))) return;         \
    if (same(stage_getAreaName(), NAME("boss2_a"))) return;         \
    if (same(stage_getAreaName(), NAME("boss3_a"))) return;         \
    if (same(stage_getAreaName(), NAME("boss4_a"))) return;         \
    if (same(stage_getAreaName(), NAME("boss5_a"))) return;         \
    if (same(stage_getAreaName(), NAME("boss5_b"))) return;         \
    if (same(stage_getAreaName(), NAME("boss5_c"))) return;         \
    if (same(stage_getAreaName(), NAME("boss6_a"))) return;         \
    if (same(stage_getAreaName(), NAME("specter1_a"))) return;      \
    if (same(stage_getAreaName(), NAME("specter1_b"))) return;      \
    if (same(stage_getAreaName(), NAME("specter1_c"))) return;      \
    if (same(stage_getAreaName(), NAME("specter2_a"))) return;      \
    if (gameMode_isTutorial()) return

static inline Name savedName(NamedValues *values, Name key)
{
    return Variables_getText(values, key);
}

#endif
