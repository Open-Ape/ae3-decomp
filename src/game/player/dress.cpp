/*
 * Putting a costume on and taking it off (dress.h tells the order), and the throw that catches monkeys.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/dress.h"

/* One step of a series of colors for the model. */
struct ColorStep;

/* Constructs an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

/* The same functions as in the player's own headers, with other types of the arguments. */
void MotionPart_constructBetweenFrames(PlainMotionPart *part, f32 rate, f32 first, f32 last) asm("MotionPart_constructBetweenFrames");    /* between two frames */
void MotionPart_constructWithRate(PlainMotionPart *part, f32 rate) asm("MotionPart_constructWithRate");     /* the whole motion */

extern "C" {
extern void *costumeDataBuffer;            /* what loads files while the game runs */

const ColorStep *getDressOnColors();
const ColorStep *getDressFlashColors();
void boss_ColorFlash_start(void *model, const ColorStep *colors, f32 speed, f32 strength);
void boss_ColorFlash_stop(void *model);    /* the colors of the model end */
u128 getDressFallName();

/* The picture. */
void screenDarkness_start(f32 seconds, f32 strength);  /* it flashes, probably */
void screenDarkness_startAtPeak(f32 seconds, f32 strength);  /* the same, beginning in the middle */
void screen_darken(f32 strength);   /* it is darker while the menu is open, probably */
void effects_setPaused(s32 on);         /* a switch of the effects, probably that they go on while the stage stands still */
void EffectHandle_remove(EffectNumber *); /* ends an effect */
void EffectHandle_setAlwaysInView(EffectNumber *); /* nothing holds on to the effect any more: it ends by itself */

/* The menu with the costumes. It is a state of the stage: "beginDress" opens it. */
void stageCommand_beginDress();               /* asks for the state "beginDress" */
void stageCommand_cancelDress();               /* asks for the state "cancelDress" */
s32 costumeMenu_isOpen();                /* the player has not chosen yet */
s32 costumeMenu_getChosen();                /* PlayerCostumeKind that was chosen, 0: none */
void screen_ignoreDelay();               /* sets a flag of the display, each frame during the change */

/* Files, saved flags. */
s32 StaticDataBuffer_finishLoad(void *loader);    /* all files are there */
void StaticDataBuffer_load(void *loader, const simd::Octaword *file, s32 inBackground);
void StaticDataBuffer_removeArchives(void *loader);   /* stops */
s32 playerFile_makePlayer(simd::Octaword *name, s32 costume, s32);
void *getGameValues();
void *getStageValues();
s32 Variables_getNumber(void *flags, const simd::Octaword *name);
void Variables_setNumber(void *flags, const simd::Octaword *name, s32 value);

/* The player. */
void PlayerBody_closeGadgetSelect(PlayerBody *);       /* the turns of the model end */
PlayerState *playerState_createLanded(PlayerBody *);    /* Stand, after a landing */
void PlayerEffects_makeStep(PlayerEffects *voice, s32 kind);  /* dust and sound of a step */
void PlayerEffects_sayCostumeLine(PlayerEffects *voice, s32 next);  /* the voice of the costume: 0 its first line, 1 another one */
void PlayerBody_updateMusic(PlayerBody *);       /* the music of the costume: does what musicWanted says */
s32 PlayerBody_hasMusic(PlayerBody *, s32 costume);   /* this costume has music of its own (always) */
void PlayerBody_accelerate(PlayerBody *, f32 accel, f32 speed);     /* moves the player where the stick points to, up to this speed */
void PlayerBody_returnToGround(PlayerBody *, u8 check, f32 distance);   /* the player goes on over the next ground, probably */
void PlayerBody_bounce(PlayerBody *, f32 up);   /* throws the player up and a little to the front */
void PlayerBody_clearInput(PlayerBody *);       /* forgets the buttons that were pushed */
const char *PlayerBody_getMotionName(PlayerBody *, const char *name, s32 hold);    /* fills in how the gadget is held: chg_?_land */
/* What the costumes throw at monkeys: from a place, in a direction. */
s32 BusterEntity_create(Costume *, Vector from, u128 direction, s32 kind, f32 speed, f32 size);
void BusterEntity_stop(Costume *, s32 now);     /* takes it back */

/* The root actions of the other costumes. */
void player_setCostume(s32 kind);       /* from now on the player wears this one */
void PlayerEffects_updateEnergy(PlayerEffects *voice);
void PlayerEffects_playAtJoint(PlayerEffects *voice, EffectNumber *result, s32 joint, const char *effect, f32 size);
void playerParry_advanceCounters();               /* counts the changes in the saved state, probably */
CostumeAction *CowboyCostume_create(PlayerBody *);
CostumeAction *NinjaCostume_create(PlayerBody *);
CostumeAction *MagicianCostume_create(PlayerBody *);
CostumeAction *KungfuCostume_create(PlayerBody *);
CostumeAction *HeroCostume_create(PlayerBody *);
CostumeAction *KnightCostume_create(PlayerBody *);
}

/* ---- MonkeyBuster ---- */

extern const Name16 MONKEY_BUSTER = {"MonkeyBuster"};

inline MonkeyBuster::MonkeyBuster(Costume *owner, const char *first, const char *after, s32 what, f32 scale)
    : PlayerState(MONKEY_BUSTER.name, owner->player), costume(owner), step(&MonkeyBuster::begin), motion(first), motionAfter(after),
      thrown(false), kind(what), size(scale)
{
}

PlayerState *MonkeyBuster_create(Costume *costume, const char *motion, const char *after, s32 kind, f32 size)
{
    return new MonkeyBuster(costume, motion, after, kind, size);
}

/* ---- Making the actions ---- */

PlayerState *Dress_create(PlayerBody *player)
{
    return new Dress(player);
}

inline DressFall::DressFall(PlayerBody *player)
    : PlayerState(getDressFallName(), player), step(&DressFall::begin), spoken(false), turned(false),
      /* matching device: the track is cleared before the camera is made. */
      camera(({ CLEAR_TWEEN(speed); 300; }))
{
    camera.action = this;
}

PlayerState *DressFall_create(PlayerBody *player)
{
    return new DressFall(player);
}

extern const Name16 UNDRESS = {"Undress"};

inline Undress::Undress(PlayerBody *player) : PlayerState(UNDRESS.name, player), step(&Undress::begin) {}

PlayerState *Undress_create(PlayerBody *player)
{
    return new Undress(player);
}

/* The change itself, at once: makes the costume and its root action, which takes the place of the old one. With COSTUME_NORMAL
 * these are the normal clothes; every other change is counted in the saved flag "costume_count". The new costume cannot be
 * taken off in the first second, or, with effects, not be put on again within 0.25 seconds. */
CostumeAction *startCostume(PlayerBody *player, s32 kind, u8 effects, f32 seconds)
{
    PlayerEffects *voice = &player->effects;
    CostumeAction *action;
    player_setCostume(kind);
    PlayerSettings_loadCostume(playerSettings);
    PlayerEffects_updateEnergy(voice);
    if (kind == COSTUME_NORMAL) {
        action = (CostumeAction *)NormalCostumeState_create(player);
        if (effects) {
            PlayerEffects_playAtJoint(voice, 0, JOINT_CHEST, "fx_pl_com_dress_flash", 1.0f);
            PlayerEffects_playSound(voice, "COM2_PC_Damage_Ice");
            PlayerEffects_playSound(voice, "COM3_NSYS_Heashin_Cage_End");
            void *colors = player->model->node->color;
            boss_ColorFlash_start(colors, getDressFlashColors(), 0.7f, 0.6f);
            screenDarkness_start(0.3f, 0.3f);
        }
        seconds = 0.0f;
    } else {
        if (seconds == 0.0f)
            seconds = Costume::getMaxTime();
        static const Name32 COUNT = {"costume_count"};
        s32 count;
        {
            void *flags = getStageValues();
            simd::Octaword name = COUNT.name;
            count = Variables_getNumber(flags, &name);
        }
        {
            static const Name32 COUNT_AGAIN = {"costume_count"};
            void *flags = getStageValues();
            count++;
            simd::Octaword name = COUNT_AGAIN.name;
            Variables_setNumber(flags, &name, count);
        }
        playerParry_advanceCounters();
        if (kind == COSTUME_COWBOY)
            action = CowboyCostume_create(player);
        else if (kind == COSTUME_NINJA)
            action = NinjaCostume_create(player);
        else if (kind == COSTUME_MAGICIAN)
            action = MagicianCostume_create(player);
        else if (kind == COSTUME_KUNGFU)
            action = KungfuCostume_create(player);
        else if (kind == COSTUME_HERO)
            action = HeroCostume_create(player);
        else if (kind == COSTUME_MONKEY)
            action = ApeCostume_create(player);
        else
            action = KnightCostume_create(player);
    }
    costumeOf(player)->setTime(seconds);
    f32 changeWait = 0.0f, backWait = 0.0f;
    if (effects)
        changeWait = 0.25f;
    else
        backWait = 1.0f;
    costumeOf(player)->changeWait = changeWait;
    costumeOf(player)->backWait = backWait;
    /* matching device: written as a number, not as a bool. */
    (u8 &)player->letGo = false;
    return action;
}

/* The functions from here on stood inside the classes in the original, that is in a header. */

/* ---- Dress ---- */

extern const Name16 DRESS_NAME = {"Dress"};

Dress::Dress(PlayerBody *player) : PlayerState(DRESS_NAME.name, player), step(&Dress::begin),
      /* matching device: all this is cleared before the camera is made. */
      camera(({
          CLEAR_TWEEN(lift);
          updatesToMenu = 0;
          loading = false;
          menuOpened = false;
          unknown_72 = false;
          hasEnergy = false;
          300;
      }))
{
    camera.action = this;
}

/* matching device: what Tween and AngleTween begin with, and AngleTween::whole with a type of its own. With them the compiler
 * knows which stores of Dress::begin it may move past each other. */
struct TweenTimer {
    f32 time, duration;
    TweenCurve curve;
};
#define TIMER(track) ((TweenTimer &)(track))
enum TurnKind { TURN_SHORTER, TURN_WHOLE };

/* The player gathers for the leap. The velocity ends here. With energy for a change there is a flash of light, the picture
 * shakes, and with the quick change the player does not turn round; without it the leap is lower and nothing else happens. */
PlayerState *Dress::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = 0xB2B0;
    player->lookParts = 0;
    player->action = ACTION_DRESS;
    PlayerBody_closeGadgetSelect(player);
    result = DRESS_GOES_ON;
    velocity = withY(withY(player->mover.velocity.flat.value, player->mover.velocity.height.value), 0.0f);
    HOLD_TWEEN(player->mover.velocity.height, 0.0f);
    s32 enough = costumeOf(player)->hasEnergy();
#ifdef VERSION_SCPS_15096
    hasEnergy = enough;
#else
    Costume *costume = costumeOf(player);
    hasEnergy = enough;
    quick = costume->isQuickChange();
#endif
    f32 angle, seconds, height;
    s32 frames;
#ifdef VERSION_SCPS_15096
    if (enough) {
#else
    if (hasEnergy) {
#endif
        if (costumeOf(player)->isQuickChange()) {
            angle = 0.0f;
            frames = 0;
            seconds = 0.5f;
        } else {
            seconds = 0.7f;
            frames = 8;
            angle = 6.28318453f;
            screenDarkness_start(0.3f, 0.4f);
        }
        height = 4.0f;
        if (!PlayerBody_isInAir(player))
            height = 14.0f;
        EffectNumber effect;
        simd::Octaword name = Octaword_fromText("fx_pl_com_dress_flash");
        Vector place = floats(withY(player->mover.position.flat.value, player->mover.position.height.value));
        Vector up = (Vector)makeVec(0.0f, 9.0f, 0.0f, 0.0f);
        place = add(place, up);
        effects_playAt(&effect, &name, (u128)place);
        (u8 &)EffectHandle_playback(&effect)->unknown_01 = true;
        ModelNode_setMaterial((GadgetModel *)player->model->node, 11);
        cameras_shake(0.3f, 3.0f, 0.6f, 0.0f);
    } else {
        angle = 0.0f;
        height = 10.0f;
        frames = 0;
        seconds = 0.35f;
    }
    TIMER(lift).time = TIMER(lift).duration = 0.0f;
    lift.start = lift.end = lift.value = 0.0f;
    lift.end = height;
    TIMER(lift).duration = seconds;
    TIMER(lift).time = lesser(TIMER(lift).time, seconds);
    TIMER(lift).curve = easeBump;
    updatesToMenu = (s32)((frames + 0.499998987f) * game_pictureRate * 0.016666666f);
    TIMER(player->mover.turn).time = 0.0f;
    TIMER(player->mover.turn).duration = 0.6f;
    player->mover.turn.start = player->mover.turn.value;
    player->mover.turn.end = angle;
    TIMER(player->mover.turn).time = lesser(TIMER(player->mover.turn).time, 0.6f);
    TIMER(player->mover.turn).curve = easeInOutEarly;
    (TurnKind &)player->mover.turn.way = TURN_WHOLE;
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructBetweenFrames(&part, 2.8f, 0.0f, 27.0f);
    playerMotion_make(&motion, "chg_s_01", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f)->newest->tracks[0].once = 1;
    PlayerFace_setMood(&player->face, 8);
    PlayerEffects_say(&player->effects, VOICE_LINE(38));
    PlayerEffects_playSoundAtBody(&player->effects, "COM2_PC_Damage_Fire");
    PlayerBody_startSlide(player, -156.0f);
    step = &Dress::gather;
    return PlayerState_updateAll(this);
}

/* Until the motion is over. 8 frames after the start the stage gets the order to open the menu, but not with the quick change. */
PlayerState *Dress::gather()
{
    PlayerBody *player = this->body;
    if (PlayerBody_isMotionOver(player)) {
        step = &Dress::leap;
        return PlayerState_updateAll(this);
    }
    if (hasEnergy && !costumeOf(player)->isQuickChange()) {
        if (--updatesToMenu == 0 && !menuOpened) {
            stageCommand_beginDress();
            menuOpened = true;
            effects_setPaused(1);
        }
    }
    return 0;
}

/* The player leaves the ground, in a light that follows. Without energy the change ends here. */
PlayerState *Dress::leap()
{
    PlainMotionClip first;
    PlainMotionPart part;
    PlainMotionClip second;
    EffectNumber effect;
    simd::Octaword name;
    PlainMotionClip motion;
    PlayerBody *player = this->body;
    PlayerBody_leaveGround(player, ACTION_FLOAT);
    if (hasEnergy) {
        MotionPart_constructFromFrame(&part, 3.0f, 28.0f);
        playerMotion_make(&first, "chg_s_01", &part);
        MotionPart_constructWithRate(&part, 1.0f);
        playerMotion_make(&second, "chg_s_02", &part);
        MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &first, 2, 1.0f);
        motions->newest->tracks[0].once = 1;
        MotionPlayer_queueMotion(motions, &second, 2, 1.0f);
        if (!costumeOf(player)->isQuickChange()) {
            new (&name) simd::Octaword(Octaword_fromText("fx_pl_com_dress_jump1"));
            effects_playScaled(&effect, &name, (VectorWords)withY(player->mover.position.flat.value, player->mover.position.height.value), (VectorWords)makeVec(1.0f, 1.0f, 1.0f, 0.0f));
            (EffectNumber &)glow = effect;
            EffectHandle_playback(&glow)->unknown_01 = true;
            EffectAnchor *anchor = EffectHandle_following(&glow);
            anchor->frames = 20;
            anchor->unknown_04 = 0;
            anchor = EffectHandle_following(&glow);
            anchor->position = &PlayerBody_getModelMatrix(player)->position;
            EffectHandle_setAlwaysInView(&glow);
            EffectHandle_playback(&glow)->unknown_02 = 0;
            screenDarkness_start(1.0f, 0.5f);
        }
        Mover_turnToCamera(&player->mover, -1.0f, 0.0f);
    } else {
        MotionPart_constructFromFrame(&part, 2.5f, 28.0f);
        playerMotion_make(&motion, "chg_s_01", &part);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 2, 1.0f)->newest->tracks[0].once = 1;
    }
    PlayerFace_setMood(&player->face, 10);
    if (!hasEnergy) {
        result = DRESS_NO_ENERGY;
        step = &Dress::giveUp;
    } else {
        step = &Dress::hang;
    }
    return PlayerState_updateAll(this);
}

/* The player stands still in the air, and the music of the costume begins with its first part. */
PlayerState *Dress::hang()
{
    PlayerBody *player = this->body;
    HOLD_TWEEN(player->mover.velocity.flat, 0);
    player->musicRequest = 2;
    player->stateFlags |= 0x100;
    HOLD_TWEEN(player->mover.velocity.height, 0.0f);
    PlayerBody_updateMusic(player);
    step = &Dress::choose;
    PlayerState *next = PlayerState_updateAll(this);
    /* matching device: the last call stays a call. */
    asm("" : "+r"(next));
    return next;
}

/* The way down after a change that did not take place: 50 units within 0.2 seconds. */
#define START_FALL(track) START_TWEEN(track, 0.0f, -50.0f, 0.2f, easeIn)

extern const Name32 QUICK_COSTUME_TYPE = {"quick_costume_type"};

/* The player rises while the menu is open. The quick change takes the costume from the saved flag "quick_costume_type". */
PlayerState *Dress::choose()
{
    PlayerBody *player = this->body;
    player->mover.shift = (u128)makeVecHighFirst(0.0f, 5.0f, 0.0f, 0.0f);
    rise();
    if (costumeOf(player)->isQuickChange()) {
        void *flags = getGameValues();
        simd::Octaword name = QUICK_COSTUME_TYPE.name;
        kind = Variables_getNumber(flags, &name);
        effects_setPaused(0);
        result = DRESS_GOES_ON;
        step = &Dress::change;
        return PlayerState_updateAll(this);
    }
    if (costumeMenu_isOpen()) {
        screen_darken(0.75f);
        return 0;
    }
    kind = costumeMenu_getChosen();
    menuOpened = false;
    effects_setPaused(0);
    if (kind == COSTUME_NORMAL) {
        result = DRESS_NOTHING_CHOSEN;
        START_FALL(lift);
        step = &Dress::giveUp;
    } else {
        result = DRESS_GOES_ON;
        step = &Dress::change;
    }
    return PlayerState_updateAll(this);
}

/* The change begins: motion, colors, light and sound, and the files of the costume are loaded in the background. If the
 * stage has changed between the two kinds of change in the meantime, the player gives up. */
PlayerState *Dress::change()
{
    PlayerBody *player = this->body;
#ifndef VERSION_SCPS_15096
    s32 now = costumeOf(player)->isQuickChange();
    if (quick != now) {
        result = DRESS_NOTHING_CHOSEN;
        START_FALL(lift);
        step = &Dress::giveUp;
        return PlayerState_updateAll(this);
    }
#endif
    EffectHandle_remove(&glow);
    const u128 *chest = &player->joints[5].position;
    costumeOf(this->body)->showWeapon(false);
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructBetweenFrames(&part, 1.0f, 0.0f, 28.0f);
    playerMotion_make(&motion, "chg_s_03", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f)->newest->tracks[0].once = 1;
    void *colors = player->model->node->color;
    boss_ColorFlash_start(colors, getDressOnColors(), 1.0f, 1.0f);
    EffectNumber effect;
    simd::Octaword name = Octaword_fromText("fx_pl_com_dress_fall");
    effects_playAt(&effect, &name, *chest);
    EffectHandle_following(&effect)->position = chest;
    EffectAnchor *anchor = EffectHandle_following(&effect);
    anchor->unknown_04 = 0;
    anchor->frames = 120;
    EffectHandle_setAlwaysInView(&effect);
    screenDarkness_startAtPeak(0.4f, 0.8f);
    PlayerEffects_playSound(&player->effects, "COM3_KF_Spilit_Release");
    simd::Octaword costumeName;
    playerFile_makePlayer(&costumeName, kind, 0);
    new (&name) simd::Octaword(Octaword_fromText((const char *)&costumeName + 3));
    StaticDataBuffer_load(costumeDataBuffer, &name, 1);
    loading = true;
    step = &Dress::finish;
    return PlayerState_updateAll(this);
}

/* Until the files are there. Then the change is paid for (100 energy) and the new costume takes over. */
PlayerState *Dress::finish()
{
    PlayerBody *player = this->body;
    s32 ready = 1;
    player->mover.shift = (u128)makeVec(0.0f, 7.5f, 0.0f, 0.0f);
    if (costumeOf(player)->isQuickChange())
        ready = rise();
    if (ready && StaticDataBuffer_finishLoad(costumeDataBuffer)) {
        Costume *worn = costumeOf(player);
        loading = false;
        worn->takeEnergy(1);
        s32 costume = kind;
        /* matching device: the number is read before the music is asked for. */
        while (0) {}
        player->musicRequest = 4;
        player->musicCostume = costume;
        PlayerBody_updateMusic(player);
        u128 before = velocity;
        s32 chosen = kind;
        PlayerBody *current = this->body;
        *(u128 *)player->pad760 = before;     /* use unknown */
        PlayerState *next = startCostume(current, chosen, false, 0.0f);
        KEEP_LAST_CALL();
        return next;
    }
    return 0;
}

/* Nothing comes of it: the light and the music end, and the player turns away from the camera. */
PlayerState *Dress::giveUp()
{
    PlayerBody *player = this->body;
    EffectHandle_remove(&glow);
    player->stateFlags &= ~0x100;
    player->musicRequest = 1;
    PlayerBody_updateMusic(player);
    f32 angle = 3.1415923f, speed = 20.943947f;
    Mover_turnToCamera(&player->mover, speed, angle);
    screenDarkness_start(0.1f, 0.0f);
    PlayerFace_setMood(&player->face, 11);
    step = &Dress::fall;
    return PlayerState_updateAll(this);
}

/* The player comes down again, at most 360 units per second, and stands when the ground is reached. */
PlayerState *Dress::fall()
{
    PlayerBody *player = this->body;
    PlayerEffects *voice = &player->effects;
    player->mover.shift = (u128)makeVec(0.0f, 7.0f, 0.0f, 0.0f);
    f32 way = Tween_update(&lift) >? -359.63998f;
    if (Tween_getPart(&lift, lift.time) < 1.0f)
        HOLD_TWEEN(player->mover.velocity.height, way * player->frameRate);
    PlayerState *next = 0;
    if (player->air == 0) {
        PlayerEffects_say(voice, 15);
        PlayerEffects_makeStep(voice, 4);
        next = playerState_createLanded(player);
    }
    return next;
}

/* Moves the player up along the first half of the track; true when the highest point is reached. */
bool Dress::rise()
{
    PlayerBody *player = this->body;
    f32 way;
    bool done;
    if (Tween_getPart(&lift, lift.time) < 0.5f) {
        way = Tween_update(&lift);
        done = false;
    } else {
        way = 0.0f;
        done = true;
    }
    HOLD_TWEEN(player->mover.velocity.height, way * player->frameRate);
    return done;
}

/* ---- DressFall ---- */

/* The colors of the change end. */
DressFall::~DressFall()
{
    boss_ColorFlash_stop(body->model->node->color);
}

/* The new costume is there. The player turns once and moves where the stick points to; the fall gets faster for 0.4 seconds.
 * The ninja comes with cherry blossoms. */
PlayerState *DressFall::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = 0xD3F0;
    player->lookParts = 0;
    player->action = ACTION_DRESS;
    player->air = AIR_DRESS;
    Vector way = scale(scale(floats(PlayerBody_getLeftDirection(player)), 0.5f), player->frameRate);
    HOLD_TWEEN(player->mover.velocity.flat, withY((u128)way, 0.0f));
    f32 up = simd_getY((u128)way);
    HOLD_TWEEN(player->mover.velocity.height, up);
    phase = 0.0f;
    nearGround = player->ground.distance <= 30.0f;
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructFromFrame(&part, 1.0f, 24.0f);
    playerMotion_make(&motion, "chg_s_03", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f)->newest->tracks[0].once = 1;
    if (player_getCostume() == COSTUME_NINJA) {
        EffectNumber effect;
        simd::Octaword name = Octaword_fromText("fx_pl_nin_cherryblossom");
        effects_playAt(&effect, &name, withY(player->mover.position.flat.value, player->mover.position.height.value));
        EffectHandle_setAlwaysInView(&effect);
    }
    PlayerEffects_playSound(&player->effects, "COM2_SYS_Warp_in3");
    PlayerEffects_playSound(&player->effects, "COM3_HR_Dush_Jump1");
    START_TURN(player->mover.turn, 6.2831845f, 0.4f, easeInOutEarly);
    Costume *costume = costumeOf(player);
    f32 fastest = costume->isQuickChange() ? 1.9f : 2.0f;
    START_TWEEN(speed, 0.0f, fastest, 0.4f, easeIn);
    step = &DressFall::fall;
    return PlayerState_updateAll(this);
}

/* Until the ground is reached. The effects follow each other: after 16 frames, from frame 26 of the motion on, before
 * frame 38. */
PlayerState *DressFall::fall()
{
    PlayerBody *player = this->body;
    Tween_update(&speed);
    f32 part = speed.value;
    HOLD_TWEEN(player->mover.velocity.height, -(part * part * part) * player->frameRate);
    PlayerBody_accelerate(player, playerSettings->jumpAccel, playerSettings->jumpSpeed);
    player->mover.shift = (u128)makeVec(0.0f, 12.0f, 0.0f, 0.0f);
    if (phase == 0.0f) {
        MotionTrack *motion = playedMotion(player);
        if (game_pictureTime * 16.0f <= motion->time)
            phase += 1.0f;
    }
    if (phase == 1.0f && PlayerBody_getMotionFrame(player) >= 26.0f) {
        void *colors = player->model->node->color;
        boss_ColorFlash_start(colors, getDressFlashColors(), 1.0f, 0.5f);
        PlayerEffects_playSoundAtBody(&player->effects, "COM2_PC_Damage_Fire");
        phase += 1.0f;
    }
    if (phase == 2.0f && !(PlayerBody_getMotionFrame(player) >= 38.0f)) {
        cameras_shake(0.1f, 2.0f, 0.333333f, 0.0f);
        phase += 1.0f;
    }
    if (nearGround)
        PlayerBody_returnToGround(player, true, 30.0f);
    PlayerState *next = 0;
    if (player->air == 0) {
        player->musicRequest = 4;
        PlayerBody_updateMusic(player);
        step = &DressFall::land;
        next = PlayerState_updateAll(this);
    }
    return next;
}

static inline Vector upwards()
{
    Vector v;
    v = __builtin_mips5900_vsub(13, vf0, vf0, v);
    v = __builtin_mips5900_vaddbc(2, vf0, vf0, 8, v);
    return v;
}

/* Starts the form of a motion that fits how the gadget is held. */
static inline void playHeld(PlayerBody *player, const char *name, s32 layer, f32 speed)
{
    PlainMotionClip request;
    /* matching device: the address of the request is taken before the name is asked for. */
    PlainMotionClip *target = &request;
    playerMotion_makeWhole(target, PlayerBody_getMotionName(player, name, -1));
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), target, layer, speed)->newest->tracks[0].once = 1;
}

/* A copy of a name, made as a whole. */
struct WholeName : simd::Octaword {
    WholeName() {}
    WholeName(const Name32 &constant) { __builtin_memcpy(this, &constant, sizeof(*this)); }
};

extern const Name32 SHOVE = {"pl_shove"};

/* The landing pushes things away ("pl_shove"); the ape dances in place of that. */
PlayerState *DressFall::land()
{
    PlainMotionClip first, second;
    PlayerBody *player = this->body;
    PlayerFace_setMood(&player->face, 8);
    ModelNode_setMaterial((GadgetModel *)player->model->node, -1);
    if (player_getCostume() == COSTUME_MONKEY) {
        playerMotion_makeWhole(&first, "com_s_dance2");
        playerMotion_makeWhole(&second, "com_s_dance3");
        MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &first, 0, 1.0f);
        motions->newest->tracks[0].once = 1;
        MotionPlayer_queueMotion(motions, &second, 0, 1.0f)->newest->tracks[0].once = 1;
    } else {
        playHeld(player, "chg_?_land", 5, 1.0f);
        Vector up = upwards();
        u128 position = player->mover.position.flat.value;
        f32 height = player->mover.position.height.value;
        WholeName name(SHOVE);
        Entity *owner = currentPlayer;
        Exploade_create(name, "pl_shove", withY(position, height), (u128)up, owner);
    }
    cameras_shake(0.6f, 2.0f, 0.333333f, 0.0f);
    /* matching device: of the same type as the name above, so that both share their place on the stack. */
    WholeName name;
    EffectNumber effect;
    new (&name) simd::Octaword(Octaword_fromText("fx_pl_com_dress_landing"));
    effects_playAt(&effect, &name, withY(player->mover.position.flat.value, player->mover.position.height.value));
    EffectHandle_setAlwaysInView(&effect);
    PlayerEffects_playSoundAtBody(&player->effects, "COM2_Saru_Get6");
    PlayerEffects_playSoundAtBody(&player->effects, "COM2_Saru_Get7");
    PlayerEffects_playSoundAtBody(&player->effects, "COM2_HipAttack");
    screenGhost_start(0.3f, 0.3f);
    step = &DressFall::pose;
    return PlayerState_updateAll(this);
}

/* The pose. After 0.6 seconds the voice speaks; near the end, but not before frame 24, the player turns away from the camera.
 * From frame 14 on anything else can follow. */
PlayerState *DressFall::pose()
{
    PlayerBody *player = this->body;
    HOLD_TWEEN(player->mover.velocity.flat, 0);
    player->mover.shift = (u128)makeVec(0.0f, 0.0f, 0.0f, 0.0f);
    player->mover.velocity.height.end = 0.0f;
    player->mover.velocity.height.start = 0.0f;
    player->mover.velocity.height.duration = 0.0f;
    player->mover.velocity.height.time = 0.0f;
    player->mover.velocity.height.value = 0.0f;
    f32 time = playedMotion(player)->time;
    if (!spoken && time > 0.6f) {
        spoken = true;
        PlayerEffects_sayCostumeLine(&player->effects, 0);
    }
    f32 frame = (PlayerBody_getMotionLength(player) - 20.0f) >? 24.0f;
    /* matching device: the frame is ready before the flag is tested. */
    asm("" : "+f"(frame) : "r"(turned));
    if (!turned && frame <= PlayerBody_getMotionFrame(player)) {
        turned = true;
        f32 angle = 3.1415923f, speed = 10.471973f;
        Mover_turnToCamera(&player->mover, speed, angle);
    }
    StateRequest request;
    request.flags = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE;
    request.frame = 14.0f;
    request.blendFrames = 10;
    PlayerState *next = playerState_createFromInput(player, request);
    if (next) {
        if (spoken)
            PlayerEffects_sayCostumeLine(&player->effects, 1);
        else
            costumeOf(player)->voiceWait = 0.2f;
        return next;
    }
    return 0;
}

/* Looks at the player from 50 units: a low camera during the fall, a higher one after the landing. */
void DressFallCamera::aim(FollowCamera *camera)
{
    CameraSettings *settings = &camera->settings;
    camera->settings.flags &= ~(CAMERA_FLAG_40 | CAMERA_FLAG_80);
    if (this->action->step == &DressFall::fall) {
        camera->settings.distanceRate = 0.2f;
        camera->settings.lookRate = 0.2f;
        camera->settings.heightRate = 0.2f;
        camera->settings.lookRate2 = 0.05f;
        camera->settings.heightRate2 = 0.05f;
        camera->settings.lookHeight = 10.0f;
        camera->settings.height = 5.0f;
        camera->settings.distance = 50.0f;
        return;
    }
    if (this->action->step == &DressFall::pose) {
        settings->lookRate = 0.2f;
        settings->distance = 50.0f;
        settings->lookHeight = 14.0f;
        settings->heightRate2 = 0.1f;
        settings->lookRate2 = 0.1f;
        settings->height = 16.0f;
        settings->distanceRate = game_pictureTime * 10.0f;
        settings->heightRate = 0.2f;
    }
}

/* ---- Undress ---- */

PlayerState *Undress::begin()
{
    step = &Undress::finish;
    return PlayerState_updateAll(this);
}

/* The music and all hits of the costume end, buttons pushed before are forgotten, and the normal clothes are back. */
PlayerState *Undress::finish()
{
    PlayerBody *player = this->body;
    if (PlayerBody_hasMusic(player, player_getCostume())) {
        player->musicRequest = 1;
        PlayerBody_updateMusic(player);
    }
    HitList_deleteAll(D_00697CF8);
    PlayerBody_clearInput(player);
    return startCostume(player, COSTUME_NORMAL, true, 0.0f);
}

MonkeyBuster::~MonkeyBuster()
{
    BusterEntity_stop(costume, false);
}

/* Slides to a stop; in the air the player is thrown up a little. */
PlayerState *MonkeyBuster::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = 0x1040;
    player->action = ACTION_ATTACK;
    PlayerBody_startSlide(player, -156.0f);
    s32 air = PlayerBody_isInAir(player);
    inAir = air;
    if (air)
        PlayerBody_bounce(player, 30.0f);
    PlainMotionClip request;
    playerMotion_makeWhole(&request, motion);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &request, 0, 1.0f)->newest->tracks[0].once = 1;
    step = &MonkeyBuster::throwIt;
    return PlayerState_updateAll(this);
}

/* At frame 16 it leaves the hand: 1 unit beside, 13 above and 9 in front of the player, with a speed of 50. The player is
 * pushed back. From frame 50 on a jump can follow, else the end of the motion. */
PlayerState *MonkeyBuster::throwIt()
{
    PlayerBody *player = this->body;
    if (!thrown && PlayerBody_getMotionFrame(player) >= 16.0f) {
        /* matching device: one register for the number in both places. */
        register s32 one asm("s3") = 1;
        Vector from = transform(*(const Matrix *)PlayerBody_getModelMatrix(player), floats((u128)makeVec(1.0f, 13.0f, 9.0f, 1.0f)));
        BusterEntity_create(costume, from, (u128)player->mover.facing, kind, 50.0f, size);
        if (motionAfter) {
            PlainMotionClip request;
            playerMotion_makeWhole(&request, motionAfter);
            MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &request, 0, 1.0f)->newest->tracks[0].once = one;
        }
        asm("" : "+r"(one));
        PlayerBody_startPush(player, (Vector)player->mover.facing, easeOut, -5.0f, 0.3f);
        PlayerEffects_playSoundAtBody(&player->effects, "GmcPachiShoot");
        PlayerEffects_playSoundAtBody(&player->effects, "GmcWtFloatAmi");
        if (inAir)
            player->stateFlags &= ~0x40;
        thrown = one;
    }
    StateRequest request;
    request.flags = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE;
    request.frame = 50.0f;
    request.blendFrames = 16;
    return playerState_createFromInput(player, request);
}

/* Whatever ended the change: the menu closes, loading stops, colors and light end. */
Dress::~Dress()
{
    stageCommand_cancelDress();
    if (loading) {
        StaticDataBuffer_removeArchives(costumeDataBuffer);
        loading = false;
    }
    ModelNode *node = body->model->node;
    ModelNode_setMaterial((GadgetModel *)node, -1);
    boss_ColorFlash_stop(node->color);
    effects_setPaused(0);
}

void Dress::preDraw()
{
    screen_ignoreDelay();
}

/* Stands here in the game; nothing uses it. */
extern "C" { extern const f32 D_0070A140 = 4.0f; }

/* 50 units away, 24 above the player, looking at a point 18 above. The camera stays on its side of the player. */
void DressCamera::aim(FollowCamera *camera)
{
    /* matching device: the side stays in this register, and the order of the fields. */
    register f32 side asm("$f2") = camera->yaw.value;
    camera->yaw.time = 0.0f;
    camera->settings.distanceRate = 0.1f;
    camera->settings.lookRate = 0.1f;
    camera->settings.lookRate2 = 0.05f;
    camera->yaw.end = side;
    camera->yaw.start = side;
    camera->settings.heightRate2 = 0.05f;
    camera->yaw.duration = 0.0f;
    camera->settings.flags &= ~(CAMERA_FLAG_40 | CAMERA_FLAG_80);
    camera->settings.heightRate = 0.1f;
    camera->settings.lookHeight = 18.0f;
    camera->settings.height = 24.0f;
    camera->settings.distance = 50.0f;
}
