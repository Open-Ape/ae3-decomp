/*
 * What all costumes share: the time and the energy, the gadgets on the buttons, and the root of the player's actions.
 *
 * docs/game/costumes.md describes the life of a costume. How it is put on and taken off: dress.cpp.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/costume_base.h"
#include "game/player/matrix.h"
#include "random_range.h"
#include "voice_line.h"

struct SoundSlot;

/* Constructs an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

/* A color: red, green, blue, and how much of it is mixed into the model. */
struct StepColor {
    u128 value;

    StepColor(f32 r, f32 g, f32 b, f32 strength)
    {
        s128 low = m2c_ee_ppacw_bits(g, r);
        s128 high = m2c_ee_ppacw_bits(strength, b);
        value = (u128)m2c_ee_ppacw(high, low);
    }
    StepColor() : value(0) {}
};

/* One step of a series of colors for the model. */
struct ColorStep {
    StepColor color;
    s32 updates;                    /* how long; -1: this is the last one */
};

/* A rope that the ninja can run on, as far as it is known here. */
struct Rope {
    u8 unknown_00[0x10];
    u128 direction;
    f32 speed;                      /* 0x20: of the player along the rope, below 0 backwards */
};

/* The same functions as in the player's own headers, with other types of the arguments. */
void ModelHolder_runPreDraw(Gadget *) asm("ModelHolder_runPreDraw");       /* before it is drawn */
void ModelHolder_runUpdate(Gadget *) asm("ModelHolder_runUpdate");       /* its update */
PlayerState *PlayerJump_create(PlayerBody *, s32 airMode, f32, f32 rise) asm("PlayerJump_create");    /* Jump */
s32 GroundContact_getHarm(void *body) asm("GroundContact_getHarm");      /* touches something that hurts */

extern "C" {
extern PlayerStatus playerStatus;       /* the state of the player that is saved */
extern s32 D_0064998C;              /* the button whose gadget is in the hand */
extern void *gadgetButtons_instance;            /* the menu that puts gadgets on buttons */
extern PlayerEntity *currentPlayer;      /* the player as an object of the stage */
extern struct SoundSlot D_006970F0; /* the sound of a picked up item */
extern void *costumeDataBuffer;            /* what loads files while the game runs */

s32 GadgetButtons_getReelState(void *menu);      /* 2: the menu is open */
void GadgetButtons_closeReel(void *menu, s32 cancel);     /* closes it */
void HitList_deleteOfAttacker(void *hits, void *entity);   /* the hits of this entity end */
void Gadget_select(Gadget *);       /* the gadget is taken into the hand */
void Gadget_deselect(Gadget *);       /* it is put away */
void Gadget_pop(Gadget *, s32 appears);      /* it springs up or shrinks */
void SoundLimiter_update(struct SoundSlot *);
void SoundLimiter_play(struct SoundSlot *, const simd::Octaword *sound);
f32 PlayerStatus_addCostumeEnergy(PlayerStatus *, f32 amount);    /* adds energy between 0 and the capacity; returns the new energy */
/* The display. */
void *statusValues_get();
void StatusValues_setFormTime(void *display, f32 seconds);     /* the longest time of the costume */
void StatusValues_setFormEnergy(void *display, u8 atOnce, f32 energy);
void StatusValues_setFormTimeLeft(void *display, f32 seconds);     /* the time that is left */
/* Saved flags with names. */
void *getGameValues();
s32 Variables_getNumber(void *flags, const simd::Octaword *name);
s32 gameMode_isKnightTutorialStart();                /* a kind of stage without the quick change */
s32 PlayerBody_playsIdleMotion(PlayerBody *);        /* the player stands or walks, probably */
u8 playerDebug_isCostumeEndless();                 /* a switch that stops the time of the costume */
s32 playerDebug_isCostumeShort();                /* a switch for costumes that last 4 seconds */
void PlayerEffects_playAtJoint(void *voice, EffectNumber *result, s32 joint, const char *effect, f32 size);
void PlayerEffects_updateEnergy(void *voice);    /* the glow around the player when there is energy for a change */
void PlayerEffects_sayCostumeLine(void *voice, s32 next);  /* the voice of the costume: 0 its first line, 1 another one */
const ColorStep *colorFlash_getEnergyKeys();   /* the colors for an energy item */
void boss_ColorFlash_start(void *model, const ColorStep *colors, f32 speed, f32 strength);
void BusterEntity_stop(Costume *, s32 now);         /* takes back what the costume has thrown to catch a monkey */
/* The name of a file or motion: "pl_HERO_COSTUME", and its parts. */
s32 playerFile_makePlayer(simd::Octaword *name, s32 costume, s32);
const char *playerFile_getPart(const simd::Octaword *name, s32 from);
void StaticDataBuffer_load(void *loader, const simd::Octaword *file, s32 inBackground);
void ModelHolder_construct(ModelHolder *, const simd::Octaword *file, const simd::Octaword *otherwise, s32 entries); /* its constructor */
void PlayerBody_setModel(PlayerBody *, ModelHolder *body);
s32 strcmp(const char *, const char *);
/* Ropes. */
s32 PlayerGrip_findTarget(Rope *);          /* the player falls onto it */
void PlayerGrip_grab(Rope *);         /* the player stands on it now */
void PlayerGrip_release(Rope *);         /* the player leaves it */
s32 PlayerGrip_getPlayerMatrix(Rope *, Matrix *);    /* moves the player along; false at the end of the rope */
/* What the player can do next; each makes an action. */
PlayerState *PlayerStand_create(PlayerBody *, s32 blendFrames);   /* Stand */
PlayerState *PlayerDieNoEnergy_create(PlayerBody *);    /* Die */
PlayerState *PlayerDieFall_create(PlayerBody *);    /* Die, another way */
PlayerState *PlayerJump_createSecond(PlayerBody *);    /* Jump: goes on with the jump of the last action */
PlayerState *PlayerSlipDown_create(PlayerBody *, u8);    /* SlipDown */
PlayerState *playerState_createLanded(PlayerBody *);    /* Stand, after a landing */
PlayerState *Reflected_create(PlayerBody *, f32 seconds);   /* Reflected: the player is thrown back */
PlayerState *PlayerCostumeState_reactToHit(CostumeAction *);     /* what a hit does to the player, or 0 */
PlayerState *PlayerSwimming_create(void *costume, u8, f32);  /* the player sinks into dangerous ground, probably */
PlayerState *ScopeView_create(PlayerBody *);    /* ScopeView: looking around */
s32 player_wantsScope(PlayerBody *);        /* the player asks for that */
PlayerState *PlayerDebugMove_create(PlayerBody *);    /* DebugMove: flying around, for the developers */
PlayerState *PlayerHolding_create(PlayerBody *, s32, s32);  /* Holding */
PlayerState *Riding_create(PlayerBody *, s32 vehicle);   /* Riding */
PlayerState *PlayerWarpin_create(PlayerBody *, f32);    /* Warpin */
PlayerState *PlayerClear_create(PlayerBody *);     /* Clear */
PlayerState *SimpleCatch_create(PlayerBody *, s32 how);   /* Getyou: something that the player drives or throws catches a monkey */
PlayerState *PlayerCaught_create(PlayerBody *, s32 how);   /* Getyou: the target is the player */
/* Gadgets that a monkey can take: club and net, number 0 and 1. */
void *getStageValues();
void Variables_getText(simd::Octaword *value, void *flags, const simd::Octaword *name);     /* a saved text or place */
const simd::Octaword *stage_getAreaName();                  /* the name of this stage */
/* lostGadget_getPositionKey with the place for its result: name of the flag with the place */
void lostGadget_writePositionKey(simd::Octaword *name, s32 number) asm("lostGadget_getPositionKey");
void lostGadget_getAreaKey(simd::Octaword *name, s32 number);   /* name of the flag with the stage */
void lostGadget_getMonkeyKey(simd::Octaword *name, s32 number);   /* name of the flag that it was taken away */
s32 droppedGadget_getGadget(s32 number);      /* its GadgetKind */
s32 PlayerBody_putGadgetDown(PlayerBody *, s32 kind, u128 place);      /* puts it there */

extern s32 game_buildKind;              /* kind of the build: 2 is the finished game */
extern s64 D_006A2F28;              /* number of the next hit */
s32 PlayerBody_shouldSwim(PlayerBody *, f32);   /* dangerous ground is reached */
s32 isPlayer(s32 entity);
void PlayerBody_updateMusic(PlayerBody *);       /* the music of the costume: does what musicWanted says */
void PlayerBody_closeGadgetSelect(PlayerBody *);       /* the turns of the model end */
f32 PlayerBody_getLeftLength(PlayerBody *);        /* how far the left stick is pushed, as a speed */
void *cameras_getCurrent();              /* the camera that is on */
void *scopeCamera_find();              /* the camera for looking around */
void PlayerBody_land(PlayerBody *);       /* the player is on the ground */
void cameraPunch_start(f32, f32, f32);  /* an effect of the picture */

const ColorStep *getDressOnColors();
const ColorStep *getDressFlashColors();
u128 getDressFallName();
}


inline CostumeGadgets::CostumeGadgets(u32 length) : count(length)
{
    items = new Gadget *[length];
    for (u32 i = 0; i < length; i++)
        items[i] = 0;
}

NOT_INLINED inline void CostumeGadgets::clear()
{
    s32 left = count;
    while (left != 0) {
        s32 i = left - 1;
        if (items[i]) {
            delete items[i];
            items[i] = 0;
        }
        left = i;
    }
}

/* matching device: the numbers of the two series are filled in when they are asked for the first time; the names of the
 * compiler's marks for that are given here. */
asm("D_00741950 = _ZGVZ16getDressOnColorsE5steps");
asm("D_00741A00 = _ZGVZ19getDressFlashColorsE5steps");

/* The model turns green and white while the costume is put on. */
const ColorStep *getDressOnColors()
{
    static const ColorStep steps[5] asm("D_00741960") = {
        {StepColor(1.0f, 1.0f, 1.0f, 0.25f), 4},
        {StepColor(0.8f, 1.0f, 0.9f, 0.5f), 4},
        {StepColor(0.6f, 1.0f, 0.6f, 0.9f), 15},
        {StepColor(1.0f, 1.0f, 1.0f, 1.0f), 15},
        {StepColor(0.8f, 1.0f, 0.9f, 0.7f), -1},
    };
    return steps;
}

/* White, then back to normal: the new look appears. */
const ColorStep *getDressFlashColors()
{
    static const ColorStep steps[8] asm("D_00741A10") = {
        {StepColor(1.0f, 1.0f, 1.0f, 1.0f), 1},
        {StepColor(1.0f, 1.0f, 1.0f, 1.0f), 10},
        {StepColor(1.0f, 1.0f, 1.0f, 0.9f), 8},
        {StepColor(1.0f, 1.0f, 1.0f, 0.75f), 5},
        {StepColor(1.0f, 1.0f, 1.0f, 0.5f), 8},
        {StepColor(1.0f, 1.0f, 1.0f, 0.25f), 5},
        {StepColor(1.0f, 1.0f, 1.0f, 0.1f), 5},
        {StepColor(), -1},
    };
    return steps;
}

extern const Name16 DRESS_FALL = {"DressFall"};

/* The name of the action in which the player comes down in a new costume. */
u128 getDressFallName()
{
    return DRESS_FALL.name;
}

/* All clothes begin without a weapon in the hand and with their time at 0; startCostume sets the time. */
/* matching device: the compiler makes two copies of a constructor, one for derived classes and one for complete objects. In retail
 * the second one calls the constructor of the list, the first one has its code. That cannot be written as one constructor, so
 * both copies are functions here. Nobody calls the second one. */
inline Costume::Costume(PlayerBody *owner, u32 gadgetCount, ListIsInside)
    : player(owner)
{
    gadgets.count = gadgetCount;
    gadgets.items = new Gadget *[gadgetCount];
    CostumeGadgets *list = &gadgets;
    if (gadgetCount != 0) {
        Gadget **item = list->items;
        u32 i = 0;
        do {
            *item = 0;
            i++;
            item++;
        } while (i < gadgetCount);
    }
    current = GADGET_NONE;
    replaced = 0;
    timeLeft = 0.0f;
    changeWait = 0.0f;
    backWait = 0.0f;
    voiceWait = 0.0f;
    refillUpdates = updatesOf(60.499996f);
}

inline Costume::Costume(PlayerBody *owner, u32 gadgetCount, ListIsCalled how)
    : player(owner), gadgets(gadgetCount, how), current(GADGET_NONE), replaced(0), timeLeft(0.0f), changeWait(0.0f),
      backWait(0.0f), voiceWait(0.0f), refillUpdates(updatesOf(60.499996f))
{
}

extern "C" void Costume_construct_base(Costume *costume, PlayerBody *owner, u32 gadgetCount)
{
    new (costume) Costume(owner, gadgetCount, ListIsInside());
}

extern "C" void Costume_construct(Costume *costume, PlayerBody *owner, u32 gadgetCount)
{
    new (costume) Costume(owner, gadgetCount, ListIsCalled());
}

extern const Name16 ROPE = {"iRope"};

/* Takes back what was thrown at a monkey and lets go of a rope. */
Costume::~Costume()
{
    BusterEntity_stop(this, true);
    gadgets.clear();
    if (Rope *rope = (Rope *)currentPlayer->query(ROPE.name))
        PlayerGrip_release(rope);
    gadgets.clear();
    delete[] gadgets.items;
}

/* Puts a gadget on one of the four buttons. */
void Costume::assignGadget(s32 button, s32 kind)
{
    s32 *assigned = (s32 *)&playerStatus;
    assigned += 27;
    *(assigned + button) = kind;
}

s32 Costume::getAssignedGadget(s32 button)
{
    s32 *assigned = (s32 *)&playerStatus;
    assigned += 27;
    return *(assigned + button);
}

void Costume::setCurrentButton(s32 button)
{
    D_0064998C = button;
}

s32 Costume::getCurrentButton()
{
    return D_0064998C;
}

/* `index` is a place in the list of gadgets. */
static inline u8 isGadget(u32 index) { return index < GADGET_NONE; }

/* Shows or hides what the player has in the hand. It springs up or shrinks when that changes. While the player has no model,
 * nothing happens. */
void Costume::showWeapon(bool visible)
{
    if (isGadget(current)) {
        Gadget **slot = gadgets.items;
        slot += current;
        Gadget *gadget = *slot;
        s32 before = ModelHolder_isShown(gadget);
        if (player->gadgetShown) {
            ModelHolder_setShown(gadget, visible);
            if (before != visible)
                Gadget_pop(gadget, visible);
        }
    }
}

s32 Costume::isWeaponVisible()
{
    if (!isGadget(current) || player->swimming)
        return false;
    s32 visible = ModelHolder_isShown(gadgets.items[current]);
    KEEP_LAST_CALL();
    return visible;
}

/* Takes another gadget into the hand. The hits of the old one end, and pushes of the right stick that were meant for it are
 * forgotten. */
void Costume::selectGadget(u32 index)
{
    if (isGadget(index)) {
        Gadget *next = gadgets.items[index];
        if (isGadget(current)) {
            Gadget *last = gadgets.items[current];
            HitList_deleteOfAttacker(D_00697CF8, currentPlayer);
            Gadget_deselect(last);
            StickInput *stick = player->sticks;
            stick->rightTurns = 0;
            asm("" : "+r"(stick) : : "memory");
            stick->pad7C[0x89 - 0x7C] = false;
            stick->pad7C[0x88 - 0x7C] = false;
            stick->rightTime = 0;
            stick->pad7C[0x8A - 0x7C] = true;
        }
        current = index;
        Gadget_select(next);
    }
}

s32 Costume::isMenuOpen()
{
    return GadgetButtons_getReelState(gadgetButtons_instance) == 2;
}

void Costume::closeMenu()
{
    void *menu = gadgetButtons_instance;
    if (isMenuOpen())
        GadgetButtons_closeReel(menu, 0);
}

/* If the gadget of the current button is on another button as well, that one gets the gadget that the current button had before
 * (`replaced`). */
void Costume::applyMenu()
{
    void *menu = gadgetButtons_instance;
    if (!isMenuOpen())
        return;
    s32 button = getCurrentButton();
    s32 kind = getAssignedGadget(button);
    for (s32 i = 0; i < 4; i++) {
        s32 other = getAssignedGadget(i);
        if (button != i && kind == other) {
            assignGadget(i, replaced);
            assignGadget(button, kind);
            break;
        }
    }
    GadgetButtons_closeReel(menu, 0);
}

/* Before the player is drawn. */
void Costume::preDrawAll()
{
    preDraw();
    ModelHolder_runPreDraw(gadgets.items[current]);
    SoundLimiter_update(&D_006970F0);
}

void Costume::interactAll()
{
    interact();
}

/* A number without its fraction. */
static inline f32 whole(f32 x)
{
    /* matching device: this one stays in the floating-point unit, a cast goes through a general register. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "=f"(x) : "0"(x));
    return x;
}

/* 0 in place of a number below 0. */
static inline f32 atLeastZero(f32 a)
{
    f32 result;
    /* matching device: 0 is the first operand of the statement and the second one of the instruction. */
    __asm__("max.s %0,%2,%1" : "=f"(result) : "f"(0.0f), "f"(a));
    return result;
}

static inline f32 clamp(f32 a, f32 b)
{
    f32 result;
    __asm__("max.s %0,%1,%2" : "=&f"(result) : "f"(a), "f"(b));
    return result;
}

/* Two clocks that run to 0. */
static inline void countDown(f32 &a, f32 &b)
{
    a -= game_pictureTime;
    f32 rest = atLeastZero(b - game_pictureTime);
    a = atLeastZero(a);
    b = rest;
}

/* Once per update. The time of a costume runs only in stages that have costumes, not while the costume is being put on, and not
 * for 3 seconds after more time was picked up than fits (addTime). While an action must not be interrupted
 * (STATE_KEEPS_COSTUME), the time stops just before 0. */
void Costume::updateAll()
{
    update();
    ModelHolder_runUpdate(gadgets.items[current]);
    PlayerBody *player = this->player;
    if (!player->controlled) {
        if (player_getCostume() != COSTUME_NORMAL) {
            if (player->action != ACTION_DRESS) {
                s32 traits = player->stageFlags;
                if (traits & STAGE_HAS_COSTUMES) {
                    if (!(traits & STAGE_NO_CLOCK) && !playerDebug_isCostumeEndless()) {
                        if (timeHeld > 0.0f)
                            timeHeld -= game_pictureTime;
                        if (timeHeld <= 0.0f)
                            timeLeft = clamp(timeLeft - game_pictureTime, 0.0f);
                    }
                }
            }
            if (timeLeft <= 0.0f && (player->stateFlags & STATE_KEEPS_COSTUME))
                timeLeft = 0.001f;
            showTime();
            if (voiceWait > 0.0f) {
                voiceWait -= game_pictureTime;
                if (voiceWait < 0.0f) {
                    voiceWait = 0.0f;
                    PlayerEffects_sayCostumeLine(&player->effects, 0);
                }
            }
        }
        countDown(changeWait, backWait);
    }
}

static inline bool mayAsk(const Costume *costume, const PlayerBody *player, f32 timeLeft)
{
    return timeLeft > 0.0f && costume->backWait == 0.0f && !(player->stateFlags & STATE_NO_CATCH)
        && (player->stageFlags & STAGE_CHANGE_BACK);
}

/* The costume goes away when its time is over, or when the player asks for it: with the button for costumes, or with one of the
 * gadget buttons while standing, walking or attacking. */
s32 Costume::mayChangeBack()
{
    f32 timeLeft = this->timeLeft;
    PlayerBody *player = this->player;
    if (timeLeft <= 0.0f && !(player->stateFlags & STATE_NO_CATCH) && !player->onRope && !player->letGo)
        return true;
    if (!mayAsk(this, player, timeLeft))
        return false;
    if (PlayerBody_hasInput(player, INPUT_COSTUME))
        return true;
    if (player->stateFlags & STATE_NO_GADGET)
        return false;
    if (!PlayerBody_hasInput(player, INPUT_GADGET))
        return false;
    s32 action = player->action;
    if (PlayerBody_playsIdleMotion(player) || action == ACTION_START_RUN || action == ACTION_RUN || action == ACTION_JUMP)
        return true;
    return false;
}

extern const Name32 QUICK_COSTUME_FLAG = {"quick_costume_flag"};

/* With the quick change the player does not turn in the air and no menu appears: the costume is always the same one
 * ("quick_costume_type"). */
s32 Costume::isQuickChange()
{
    void *flags = getGameValues();
    simd::Octaword name = QUICK_COSTUME_FLAG.name;
    s32 quick = false;
    if ((u8)Variables_getNumber(flags, &name))
        quick = !gameMode_isKnightTutorialStart();
    return quick;
}

/* There is enough energy for a change. */
s32 Costume::hasEnergy()
{
    s32 enough = true;
    if (!(D_00649924 >= 100.0f))
        enough = false;
    return enough;
}

/* `atOnce`: the display does not move there slowly. */
void Costume::setEnergy(u8 atOnce, f32 amount)
{
    D_00649924 = amount;
    StatusValues_setFormEnergy(statusValues_get(), atOnce, amount);
}

/* Adds energy, up to what the player can carry. When a change becomes possible, the player glows and there is a sound. */
void Costume::addEnergy(f32 amount)
{
    s32 before = hasEnergy();
    f32 energy = PlayerStatus_addCostumeEnergy(&playerStatus, amount);
    StatusValues_setFormEnergy(statusValues_get(), false, energy);
    if (hasEnergy() && !before) {
        PlayerEffects *voice = &player->effects;
        PlayerEffects_playAtJoint(voice, 0, 7, "fx_pl_com_EnegyCharge", 1.0f);
        PlayerEffects_playSound(voice, "COM3_NSYS_Heashin_Change_OK");
        PlayerEffects_updateEnergy(voice);
    }
}

/* Pays for changes: 100 for each. */
void Costume::takeEnergy(s32 changes)
{
    addEnergy(changes * -100);
}

void Costume::setTime(f32 seconds)
{
    timeLeft = seconds;
    timeHeld = 0.0f;
    void *display = statusValues_get();
    StatusValues_setFormTime(display, getMaxTime());
    showTime();
}

/* How long the costume lasts: the column "costume_time" of its row, 20 to 60 seconds. */
f32 Costume::getMaxTime()
{
    if (playerDebug_isCostumeShort())
        return 4.0f;
    return costumeRow()->costumeTime;
}

void Costume::showTime()
{
    D_00649920 = timeLeft;
    StatusValues_setFormTimeLeft(statusValues_get(), timeLeft);
}

/* More time from an item. If it is more than fits, the clock stands still for 3 seconds. */
void Costume::addTime(f32 seconds)
{
    f32 time = timeLeft + seconds;
    f32 longest = getMaxTime();
    f32 none = 0.0f;
    f32 over = greater(time - longest, none);
    timeLeft = lesser(greater(time, none), longest);
    if (none < over)
        timeHeld = 3.0f;
    showTime();
}

/* The player has picked up energy. A big item is worth one whole change, a small one a tenth of it. While a costume is worn,
 * the item gives time instead, all of it or a tenth, and a big one gives energy as well if the player can carry at least 100. */
void Costume::pickUpEnergy(s32 isBig)
{
    s32 big = isBig & 0xFF;
    PlayerBody *player = this->player;
    f32 changes = D_00649928 * 0.01f;
    s32 worn = player_getCostume() != COSTUME_NORMAL;
    f32 energy, part, strength;
    s32 whole;
    if (big) {
        strength = 1.0f;
        energy = 100.0f;
        part = 1.0f;
        whole = 1;
    } else {
        energy = 10.0f;
        part = 0.1f;
        whole = 0;
        strength = 0.65f;
    }
    if (!worn || (whole && changes >= 1.0f))
        addEnergy(energy);
    if (worn)
        addTime(getMaxTime() * part);
    const char *sound;
    if (big)
        sound = "COM3_NSYS_EnergyGate_L";
    else
        sound = "COM3_NSYS_EnergyGate_S";
    simd::Octaword name = Octaword_fromText(sound);
    SoundLimiter_play(&D_006970F0, &name);
    void *colors = player->model->node->color;
    boss_ColorFlash_start(colors, colorFlash_getEnergyKeys(), 1.0f, strength);
}

/* The normal clothes get energy by themselves: in every `frames` frames as much as belongs to one update at 10 units per second,
 * or 5 if the player does not hide (PlayerBody::action 1: flat on the ground). It never goes past a whole change in one step. */
void Costume::refillEnergy(s32 frames)
{
    f32 step = 10.0f;
    if (player->action != 1)
        step = 5.0f;
    if (--refillUpdates == 0) {
        refillUpdates = (s32)(((f32)frames + 0.499999f) * game_pictureRate * 0.016666666f);
        f32 energy = D_00649924;
        step *= game_pictureTime;
        f32 changes = (f32)(s32)(energy * 0.01f);
        f32 after = whole((energy + step) * 0.01f);
        if (changes != after)
            step = after * 100.0f - energy;
        addEnergy(step);
    }
}

/* Loads the files of the costume (`name`: "pl_b_knt") if it is not the normal one, makes its model and gives it to the player. If
 * the model is missing the player gets the normal one. */
ModelHolder *Costume::loadModel(const simd::Octaword *name)
{
    if (strcmp(playerFile_getPart(name, 5), "nrm") != 0) {
        simd::Octaword file = Octaword_fromText((const char *)name + 3);
        StaticDataBuffer_load(costumeDataBuffer, &file, false);
    }
    simd::Octaword file, otherwise;
    ModelHolder *body = (ModelHolder *)operator new(0x70);
    file = *name;
    playerFile_makePlayer(&otherwise, COSTUME_NORMAL, 0);
    ModelHolder_construct(body, &file, &otherwise, 2);
    PlayerBody_setModel(player, body);
    return body;
}

extern const Name16 COSTUME = {"Costume"};

CostumeAction::CostumeAction(PlayerBody *owner, Costume *worn)
    : PlayerState(COSTUME.name, owner), costume(worn), step(&CostumeAction::begin)
{
    /* matching device: written as a Costume, so that the pointer above is stored first. */
    *(Costume **)&owner->costume = worn;
    wantsTop = 1;
}

/* The costume goes with its action. */
CostumeAction::~CostumeAction()
{
    PlayerState_deleteInner(this);
    delete costume;
}

/* The height of a point. */
static inline f32 heightOf(const u128 &point) { return getY((const Vector &)point); }

static inline u8 isZero(const f32 &value) { return value == 0.0f; }
static inline u8 isUpwards(const f32 &speed) { return speed >= 0.0f; }

/* The player is 19.5 units above the place where the ground was left. */
static inline bool isHigh(PlayerBody *player) { return player->mover.position.height.value - heightOf(player->takeOffPosition) >= 19.5f; }

/* The first update in a costume. What the player did before goes on: dying, coming down after the change, a jump, a fall; else
 * the player stands. */
PlayerState *CostumeAction::begin()
{
    PlayerBody *player = this->body;
    PlayerState *next;
    restoreLostGadgets();
    onPutOn();
    step = &CostumeAction::run;
    if (D_00649918 <= 0.0f) {
        next = PlayerDieNoEnergy_create(player);
    } else if (player->air == ACTION_FLOAT) {
        next = DressFall_create(player);
    } else if ((player->air == 2 && isUpwards(player->mover.velocity.height.value)) || (player->air == 3 && player->secondJumpTime <= 0.05f)) {
        player->gliding = true;
        next = PlayerJump_createSecond(player);
    } else if (PlayerBody_isInAir(player)) {
        f32 rise = player->mover.velocity.height.value;
        if (isUpwards(player->mover.velocity.height.value)) {
            if (isHigh(player))
                rise = rise <? 60.0f;
        } else {
            rise = greater(rise, -30.0f);
        }
        player->gliding = true;
        next = PlayerJump_create(player, 3, 0.0f, rise);
    } else {
        next = PlayerStand_create(player, 0);
    }
    next = PlayerState_changeTo(this, next);
    KEEP_LAST_CALL();
    return next;
}

/* A place: the fourth number of the vector becomes 1. */
static inline u128 asPoint(u128 p)
{
    VectorWords high;
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(p));
    high = __builtin_mips5900_prot3w(high);
    return (u128)__builtin_mips5900_pcpyld((VectorHalves)high, (VectorHalves)p);
}

/* A gadget can lie on the ground or be with a monkey (PlayerBody::lostGadgets). If that happened in this stage before, it is put
 * where it was. */
void CostumeAction::restoreLostGadgets()
{
    PlayerBody *player = this->body;
    for (s32 i = 0; i < 2; i++) {
        simd::Octaword name, value;
        void *flags = getStageValues();
        const simd::Octaword *stage = stage_getAreaName();
        lostGadget_writePositionKey(&name, i);
        Variables_getText(&value, flags, &name);
        u128 place = value.lo;
        if (!differentName(place, 0))
            continue;
        s32 kind = droppedGadget_getGadget(i);
        lostGadget_getAreaKey(&name, i);
        Variables_getText(&value, flags, &name);
        s32 same = sameNameAsWord(value.lo, stage->lo) && sameNameAsWord(value.hi, stage->hi);
        if (!(u8)same)
            continue;
        lostGadget_getMonkeyKey(&name, i);
        if (Variables_getNumber(flags, &name) < 0)
            PlayerBody_putGadgetDown(player, kind, asPoint(place));
    }
}

static inline bool isAlive(const PlayerBody *player) { return (player->action ^ ACTION_DIE) != 0; }

extern const Name16 DEBUG_MOVE = {"DebugMove"};
extern const Name16 DRESS = {"Dress"};
extern const Name16 DIE = {"Die"};
extern const Name16 CLEAR = {"Clear"};

/* Every later update. In this order: the music of the costume, pushes and hits, the rope, looking around, taking off the
 * costume, attacks, falling; and for the developers DebugMove. The first one that wants something else ends the rest. */
PlayerState *CostumeAction::run()
{
    PlayerBody *player = this->body;
    if (player_getCostume() != COSTUME_NORMAL && player->musicState == 1 && isAlive(player)) {
        player->musicCostume = player_getCostume();
        player->musicRequest = 4;
        PlayerBody_updateMusic(player);
    }
    if (PlayerState *next = PlayerState_changeTo(this, react()))
        return next;
    if (!player->controlled) {
        if (player->onRope)
            runOnRope();
        if (player_wantsScope(player)) {
            if (PlayerState *next = PlayerState_changeTo(this, ScopeView_create(player)))
                return next;
        }
        if (player_getCostume() != COSTUME_NORMAL) {
            if (PlayerState *next = PlayerState_changeTo(this, changeBackIfOver()))
                return next;
        }
        if (PlayerState *next = PlayerState_changeTo(this, chooseAttack()))
            return next;
        if (PlayerState *next = PlayerState_changeTo(this, checkFall()))
            return next;
    }
    if (game_buildKind != 2) {
        PlayerState *now = inner;
        if (PlayerBody_hasInput(player, INPUT_DEBUG_MOVE)) {
            u128 name = now->name;
            if (!sameNameAsWord(name, DEBUG_MOVE.name) && !sameNameAsWord(name, DRESS.name) && !sameNameAsWord(name, DIE.name)
                && !sameNameAsWord(name, CLEAR.name))
                return PlayerState_changeTo(this, PlayerDebugMove_create(player));
        }
    }
    return 0;
}

/* Undress, when the costume says so. If there was time left the player says something. */
PlayerState *CostumeAction::changeBackIfOver()
{
    PlayerBody *player = this->body;
    PlayerState *now = inner;
    Costume *costume = costumeOf(player);
    u128 falling = getDressFallName();
    if (!sameNameAsWord(now->name, falling) && costume->mayChangeBack()) {
        if (costume->timeLeft > 0.0f)
            PlayerEffects_say(&player->effects, VOICE_LINE(39));
        return Undress_create(player);
    }
    return 0;
}

/* When the body of the player touches something that hurts, the player gets a hit of 10. */
void CostumeAction::interact()
{
    PlayerBody *player = this->body;
    if (!player->controlled) {
        if (GroundContact_getHarm(&player->ground)) {
            s64 serial = D_006A2F28++;
            Hit hit;
            (u128 &)hit.direction = 0;
            (u128 &)hit.position = 0;
            hit.power = 10.0f;
            hit.kind = 0;
            hit.serial = serial;
            getPlayer()->onHit(0, 0, &hit);
        }
    }
}

/* An attack of the player bounced off something: the player is thrown back for 0.25 or 0.2 seconds ("Reflected"). Otherwise a
 * hit may have come in. */
PlayerState *CostumeAction::react()
{
    PlayerBody *player = this->body;
    u8 events = player->hitEvents;
    PlayerState *next;
    if ((events & 0x0B) && !(player->stateFlags & STATE_HAS_HIT) && !player->controlled) {
        f32 seconds = 0.25f;
        if (!(events & 2))
            seconds = 0.2f;
        next = Reflected_create(player, seconds);
        KEEP_LAST_CALL();
        return next;
    }
    next = PlayerCostumeState_reactToHit(this);
    asm("" : "+r"(next));
    return next;
}

/* Slippery ground, dangerous ground, and falling out of the stage. In a costume the player loses only the costume. */
PlayerState *CostumeAction::checkFall()
{
    PlayerBody *player = this->body;
    if ((player->ground.attribute & 2) && player->action != ACTION_SLIP_DOWN)
        return PlayerSlipDown_create(player, 0);
    s32 *ground = (s32 *)player->ground.liquid;
    s32 missing = 0;
    if (ground) {
        if (!*ground) {
            missing = 1;
        } else if (!player->swimming && PlayerBody_shouldSwim(player, 0.0f) && !sameNameAsWord(inner->name, DIE.name)) {
            PlayerBody_closeGadgetSelect(player);
            if (player_getCostume() != COSTUME_NORMAL)
                return Undress_create(player);
            return PlayerSwimming_create(costumeOf(player), 0, 1.0f);
        }
    }
    if ((missing || player->mover.position.height.value < -1000.0f) && !sameNameAsWord(inner->name, DIE.name)) {
        PlayerBody_closeGadgetSelect(player);
        if (player_getCostume() != COSTUME_NORMAL)
            return Undress_create(player);
        return PlayerDieFall_create(player);
    }
    PlayerState *next = grabRope();
    KEEP_LAST_CALL();
    return next;
}

/* A falling player meets a rope: the ninja stands on it, everybody else slips down. */
PlayerState *CostumeAction::grabRope()
{
    PlayerBody *player = this->body;
    if (isUpwards(player->mover.velocity.height.value))
        return 0;
    PlayerState *now = inner;
    u128 falling = getDressFallName();
    if (sameNameAsWord(now->name, falling))
        return 0;
    if (!isZero(player->noHoldTime))
        return 0;
    Rope *rope = (Rope *)currentPlayer->query(ROPE.name);
    if (!rope || !PlayerGrip_findTarget(rope))
        return 0;
    if (player_getCostume() == COSTUME_NINJA) {
        PlayerGrip_grab(rope);
        player->onRope = true;
        return playerState_createLanded(player);
    }
    if (player->action != ACTION_SLIP_DOWN)
        return PlayerSlipDown_create(player, 0);
    return 0;
}

/* In the later versions only the ninja stays on a rope. */
#ifdef VERSION_SCPS_15096
#define MAY_STAY_ON_ROPE true
#else
#define MAY_STAY_ON_ROPE (player_getCostume() == COSTUME_NINJA)
#endif

/* Moves the ninja along the rope: the stick says in which of the two directions, at 1.5 times the normal speed. At the end of the
 * rope, or after a jump, the ninja lets go and cannot take hold of one again for 0.15 seconds. */
void CostumeAction::runOnRope()
{
    PlayerBody *player = this->body;
    Rope *rope = (Rope *)currentPlayer->query(ROPE.name);

    if (rope && MAY_STAY_ON_ROPE) {
        bool letsGo = false;
        if (PlayerBody_isInAir(player)) {
            letsGo = true;
        } else {
            u128 along = rope->direction;
            u128 wanted = PlayerBody_getLeftDirection(player);
            f32 speed = PlayerBody_getLeftLength(player) * 1.5f;
            if ((player->stateFlags & STATE_NO_GADGET) || player->action == 1 || cameras_getCurrent() == scopeCamera_find())
                speed = 0.0f;
            else if (getX(dotVec((Vector)wanted, (Vector)along)) < 0.0f)
                speed = -speed;
            rope->speed = speed;

            Matrix place;
            if (PlayerGrip_getPlayerMatrix(rope, &place)) {
                u128 point = place.row[3];
                f32 zero = 0.0f;
                u128 flat = withY(point, zero);
                HOLD_TWEEN(player->mover.position.flat, flat);
                f32 height = simd_getY(point);
                HOLD_TWEEN(player->mover.position.height, height);
                HOLD_TWEEN(player->mover.velocity.height, zero);
                PlayerBody_land(player);
            } else {
                letsGo = true;
            }
        }
        if (!letsGo)
            return;
        PlayerGrip_release(rope);
        player->letGo = true;
        player->noHoldTime = 0.15f;
    }
    player->onRope = false;
}

/* A scene begins. */
void CostumeAction::stopForScene()
{
    BusterEntity_stop(costume, true);
    HitList_deleteAll(D_00697CF8);
    PlayerState_changeTo(this, playerState_createResting(body, 30, true));
}

extern const Name16 HOLDING = {"Holding"};

/* The player picks something up (`on`) or puts it down. Returns false if that is not possible now. */
s32 CostumeAction::setHolding(u8 on, s32 x, s32 y)
{
    PlayerState *next;
    /* matching device: the registers of the arguments and of the next action. */
    register s32 first asm("t5");
    if (on == sameNameAsm4(inner->name, HOLDING.name))
        goto fail;
    first = x;
    asm("" : "+r"(first));
    if (on) {
        if (body->stateFlags & STATE_NO_HOLD)
            goto fail;
        register s32 second asm("a2") = y;
        if (body->untouchableFrames > 0)
            goto fail;
        next = PlayerHolding_create(body, first, second);
    } else {
        next = playerState_createResting(body, 6, false);
    }
    {
        register PlayerState *action asm("a1") = next;
        PlayerState_changeTo(this, action);
    }
    return true;
fail:
    return false;
}

extern const Name16 RIDING = {"Riding"};

/* The player gets into a vehicle (`on`) by falling into it after a jump, or gets out of it. */
s32 CostumeAction::setRiding(u8 on, s32 vehicle)
{
    PlayerState *next;
    s32 jumps;
    PlayerBody *player = this->body;
    if (on == sameNameAsWord(inner->name, RIDING.name))
        goto fail;
    if (on) {
        jumps = false;
        /* matching device: three tests; written with || the compiler makes one test of the first two. */
        if (player->air == 2)
            goto jump;
        if (player->air == 3)
            goto jump;
        if (player->air == 11) {
jump:
            jumps = true;
        }
        if (!isZero(player->noHoldTime))
            goto fail;
        if (!jumps)
            goto fail;
        u8 rises = isUpwards(player->mover.velocity.height.value);
        if ((rises ^ 1) == 0)
            goto fail;
        if (player->controlled)
            goto fail;
        next = Riding_create(player, vehicle);
    } else {
        /* matching device: this argument is set before the one in front of it. */
        bool lies = false;
        asm("" : : "r"(lies));
        next = playerState_createResting(player, 6, lies);
    }
    {
        /* matching device: the register of the next action. */
        register PlayerState *action asm("a1") = next;
        PlayerState_changeTo(this, action);
    }
    return true;
fail:
    return false;
}

/* The player appears in the stage. */
void CostumeAction::warpIn(f32 value)
{
    PlayerState_changeTo(this, PlayerWarpin_create(body, value));
}

/* The stage is done: the player cheers. */
void CostumeAction::clearStage()
{
    PlayerBody_setControlled(body, 1, 0);
    PlayerState_changeTo(this, PlayerClear_create(body));
}

/* Slow motion for the player alone: half speed for 1.5 seconds in the air, a third for 2.5 seconds on the ground. */
void CostumeAction::slowDown(u8 on)
{
    if (on) {
        PlayerBody *player = this->body;
        f32 a = Random_float(&gameRandom, 0.4f, 0.6f);
        f32 b = Random_float(&gameRandom, 5.0f, 15.0f);
        f32 c = Random_float(&gameRandom, -10.0f, -20.0f);
        cameraPunch_start(a, b, c);
        if (PlayerBody_isInAir(player)) {
            player->slowCount = 2;
            player->slowEvery = 2;
            player->slowFrames = (s32)(game_pictureRate * 1.5f);
        } else {
            player->slowCount = 3;
            player->slowEvery = 3;
            player->slowFrames = (s32)(game_pictureRate * 2.5f);
        }
        screenGhost_start(1.5f, 0.4f);
        player->stageCleared = true;
    }
}

extern const Name16 CATCHING = {"Getyou"};

/* Something was caught: the player (`entity` is the player), or a monkey by something that the player drives or has thrown. */
void CostumeAction::beginCatch(s32 entity, s32 how)
{
    PlayerBody *player = this->body;
    if (sameNameAsWord(inner->name, CATCHING.name))
        return;
    if (isPlayer(entity)) {
        if (player->untouchableFrames > 0)
            return;
        if (player->stateFlags & STATE_NO_CATCH)
            return;
        PlayerState_changeTo(this, PlayerCaught_create(player, how));
    } else {
        PlayerState_changeTo(this, SimpleCatch_create(player, how));
    }
}

/* Lets the player look into a direction, turned to the side by `part` of the way between two angles (radians). */
void turnPlayerAside(PlayerBody *player, u128 direction, f32 part, f32 from, f32 to)
{
    Matrix turn = rotationY((to - from) * part);
    Heading_set(&player->mover.facing, (u128)turned(turn, direction));
}

/* The same; the part gets smaller from `scale` on the ground to 0 at the height `range`. Nobody calls it. */
void turnPlayerByHeight(PlayerBody *player, u128 direction, f32 scale, f32 range, f32 from, f32 to)
{
    f32 part = 1.0f - (player->mover.position.height.value - heightOf(player->takeOffPosition)) / range;
    turnPlayerAside(player, direction, greater(part, 0.0f) * scale, from, to);
    KEEP_LAST_CALL();
}

extern "C" {
void Swing_begin(Swing *);        /* a swing begins */
PlayerState *Swing_update(Swing *);     /* one update of the swing; returns what follows, or 0 */
void Swing_end(Swing *);        /* the swing is over */
void Swing_updateTrail(Swing *);        /* draws the trail */
s32 BusterEntity_getCurrent(Costume *);       /* something that it has thrown to catch a monkey is still on its way */
}

SwingAction::SwingAction(u128 name, PlayerBody *player)
    : PlayerState(name, player), phase(&SwingAction::begin), swing(player), posture(player)
{
}

/* After a swing the player does not lie any more. */
SwingAction::~SwingAction()
{
    PlayerBody *player = this->body;
    Swing_end(&swing);
    player->lying = false;
}

/* A swing begins, also the second and third one in a row. The stick does not move the player, who looks at things of interest
 * only with the head. */
PlayerState *SwingAction::begin()
{
    PlayerBody *player = this->body;
    /* matching device: the registers of the two numbers, and the order of loads and stores. */
    register s32 flags asm("t7");
    if (posture == 2) {
        flags = 0x14E0;
        asm("" : "+r"(flags));
    } else {
        flags = 0x14D0;
    }
    player->stateFlags = flags;
    player->action = ACTION_ATTACK;
    PlayerBody_closeGadgetSelect(player);
    s32 how = posture;
    register s32 head asm("t7") = 1;
    asm("" : "+r"(head));
    player->lookParts = head;
    asm("" : "+r"(how) : "m"(player->lookParts));
    player->lying = how == 1;
    Swing_begin(&swing);
    PlayerFace_setMood(&player->face, 8);
    player->unknown_914 = 0.5f;
    beginSwing();
    phase = &SwingAction::run;
    return PlayerState_updateAll(this);
}

void SwingAction::drawTrail()
{
    Swing_updateTrail(&swing);
}

/* Every later update, unless a child is at work. First the ground, then what the derived class wants, then the swing itself. When
 * the stick has asked for the next swing, everything begins again. */
PlayerState *SwingAction::run()
{
    if (inner && !innerChanged)
        return 0;
    if (PlayerState *next = posture == 2 ? checkLanding() : checkGround())
        return next;
    if (PlayerState *next = updateSwing())
        return next;
    if (PlayerState *next = Swing_update(&swing))
        return next;
    if (swing.nextBegins) {
        phase = &SwingAction::begin;
        return PlayerState_updateAll(this);
    }
    return 0;
}

/* Nothing: on the ground a swing goes on until its end. */
PlayerState *SwingAction::checkGround()
{
    return 0;
}

/* The player falls during a swing in the air, and the swing ends on the ground. */
PlayerState *SwingAction::checkLanding()
{
    PlayerBody *player = this->body;
    PlayerBody_moveInAir(player);
    if (player->air == 0) {
        if (PlayerState *next = land())
            return next;
        return playerState_createLanded(player);
    }
    return 0;
}

/* The right stick is pushed in the first 0.15 seconds, or was pushed in the last 5 frames. */
s32 SwingAction::wantsNext()
{
    s32 wants = false;
    if ((swing.time < 0.15f && PlayerBody_hasInput(body, INPUT_AIM)) || PlayerBody_hasInput(body, INPUT_SWING))
        wants = true;
    return wants;
}

/* The player pushes the button for costumes, and nothing forbids it: no costume is worn, the last one came off a quarter of a
 * second ago, the stage has costumes, and the player does not swim, hang or run on a rope. */
s32 mayPutCostumeOn(PlayerBody *player)
{
    Costume *costume;
    s32 ready;
    s32 traits;
    if (!PlayerBody_hasInput(player, INPUT_COSTUME))
        goto fail;
    costume = costumeOf(player);
    ready = false;
    if (costume->timeLeft == 0.0f && costume->changeWait == 0.0f) {
        PlayerBody *owner = costume->player;
        if (!owner->letGo) {
            s32 forbidden = owner->stateFlags & STATE_NO_CATCH;
            ready = forbidden == 0;
        }
    }
    if (!(u8)ready)
        goto fail;
    if (player_getCostume())
        goto fail;
    traits = player->stageFlags;
    if (!(traits & STAGE_HAS_COSTUMES))
        goto fail;
    if ((traits & 1) == 0)
        goto fail;
    if (player->swimming)
        goto fail;
    if (player->unknown_838 < 0.2f)
        goto fail;
    if (player->onRope)
        goto fail;
    return true;
fail:
    return false;
}

/* The button for catching is pushed and the last thing that was thrown at a monkey is gone. */
s32 Costume_wantsToCatch(Costume *costume)
{
    s32 wants = false;
    PlayerBody *player = costume->player;
    if (PlayerBody_hasInput(player, INPUT_R3_PRESSED) && !PlayerBody_hasInput(player, INPUT_LIE))
        wants = BusterEntity_getCurrent(costume) == 0;
    return wants;
}

/* matching device: the constructor of the list as a function, for Costume_construct. */
extern "C" void GadgetList_construct(CostumeGadgets *list, u32 length)
{
    new (list) CostumeGadgets(length);
}
