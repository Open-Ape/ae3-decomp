#ifndef GAME_PLAYER_TRAVEL_ACTIONS_H
#define GAME_PLAYER_TRAVEL_ACTIONS_H

/*
 * The costume of the ape (Super Monkey) and what the player does in it.
 *
 * The ape does not fight: it knocks at things ("Knock") and calls or dances ("Greet"). With it the player gets into the places
 * of the monkeys. The names Knock and Greet are the original ones.
 */

#include "game/player/costume_base.h"
#include "game/player/matrix.h"
#include "random_range.h"
#include "voice_line.h"

/* The one model of a costume. */
struct ModelList {
    ModelHolder *models[1];

    ModelList() NOT_INLINED;
    ~ModelList() NOT_INLINED;
};

/* A lamp hangs over the head of the ape; it is an effect ("fx_ape_LampBlue") that follows the head. */
struct ApeCostume : Costume {
    ModelList body;                 /* 0x30 */
    u8 spotFound;                   /* 0x34: showSpot */
    u8 unknown_35[3];
    f32 promptStrength;             /* 0x38: how far prompt 5 of the display has appeared, 0 to 1 */
    EffectHandle lamp;              /* 0x3C */

    ApeCostume(PlayerBody *owner);
    virtual ~ApeCostume();
    virtual void preDraw();

    void showSpot(u8 found);
};                                  /* 0x40 */

struct ApeAction : CostumeAction {
    ApeCostume *ape;                /* 0x38: the same as costume */

    ApeAction(PlayerBody *owner, ApeCostume *worn) : CostumeAction(owner, worn), ape((ApeCostume *)costume) {}
    virtual ~ApeAction();
    virtual void onPutOn();
    virtual PlayerState *chooseAttack();

    PlayerState *getAttack();
    void lookForSpot();
};                                  /* 0x40 */

/* A knock hurts like a swing; nothing else happens when it hits. */
struct ApeHit : GadgetHit {
    ApeHit(PlayerBody *player, s64 serial, f32 power, HitSphere *place) : GadgetHit(player, serial, power, 0, place, place) {}
    virtual void onHit(s32 result) {}
    virtual void virtual_20() {}
};

/* A knock with the fist: two hits, 1/7 of a second apart. */
struct ApeKnock : PlayerState {
    PlayerState *(ApeKnock::*step)();   /* 0x2C: begin, then knock */
    HitSphere fist;                     /* 0x40: where the last hit was */
    s32 hitsLeft;                       /* 0x60 */
    s32 updatesToHit;                   /* 0x64: counts down */

    inline ApeKnock(PlayerBody *owner);
    virtual ~ApeKnock();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *knock();
};                                  /* 0x70 */

/* The ape calls, or dances if the stick was pushed at least twice. It is an attack that hits nothing. */
struct ApeGreet : SwingAction {
    s32 updatesOfAction;            /* 0x168: for so long the player counts as greeting */
    s32 updatesLeft;                /* 0x16C: then something else may follow */
    bool dances;                    /* 0x170 */

    inline ApeGreet(PlayerBody *owner, bool dance);
    virtual ~ApeGreet();
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
};                                  /* 0x180 */

extern "C" {
PlayerState *ApeKnock_create(PlayerBody *player);
PlayerState *ApeGreet_create(PlayerBody *player, bool dance);
}

/* The rest of this file is the functions that the original had inside the classes. */

extern "C" {
void EffectPlacement_setMatrix(Matrix *place, const Matrix *);
s32 Model_createSimulations(ModelObject *);           /* what the model needs to blend colors, probably */
void StatusValues_setRadar(void *display, s32 prompt, f32 a, f32 b);
void *statusValues_get();                      /* the display */
void ApeCostume_showSpot(ApeCostume *, u8);
}

inline ModelList::ModelList()
{
    ModelHolder **model = models;
    s32 i = 0;
    do {
        s32 step = 1;
        *model = 0;
        i += step;
        model += step;
    } while (i == 0);
}

inline ModelList::~ModelList()
{
    s32 i = 1;
    do {
        s32 last = i - 1;
        ModelHolder **model = (ModelHolder **)((last << 2) + (u32)models);
        if (*model) {
            delete *model;
            *model = 0;
        }
        i = last;
    } while (i != 0);
}

inline ApeCostume::ApeCostume(PlayerBody *owner) : Costume(owner, 1), promptStrength(0.0f)
{
    simd::Octaword costumeName;
    playerFile_makePlayer(&costumeName, COSTUME_MONKEY, 0);
    simd::Octaword file = costumeName;
    body.models[0] = loadModel(&file);
    Model_createSimulations(body.models[0]->model->object);
    gadgets.items[0] = Hands_create(owner);
    PlayerBody_setHold(owner, 0);
    EffectNumber started;
    simd::Octaword effect = Octaword_fromText("fx_ape_LampBlue");
    /* matching device: the address of the name gets its register before the size is calculated. */
    register const simd::Octaword *name asm("a1") = &effect;
    effects_playScaled(&started, name, (VectorWords)(u128)0, (VectorWords)makeVec(3.0f, 3.0f, 3.0f, 0.0f));
    (EffectNumber &)lamp = started;
}

inline ApeCostume::~ApeCostume()
{
    EffectHandle_remove(&lamp);
}

/* The lamp hangs 9.5 units above the joint of the head; it is dark while the player is not drawn. */
inline void ApeCostume::preDraw()
{
    PlayerBody *player = this->player;
    Matrix place = product(*(Matrix *)&player->joints[2], translation((u128)makeVec(0.0f, 9.5f, -1.0f, 0.0f)));
    EffectPlacement_setMatrix(&EffectHandle_placement(&lamp)->place, &place);
    u128 color = player->visible ? (u128)makeVec(1.0f, 1.0f, 1.0f, 0.0f) : (u128)0;
    /* this effect has its color where others have their size */
    EffectHandle_placement(&lamp)->size = color;
}

inline ApeAction::~ApeAction() {}

inline void ApeAction::onPutOn()
{
    ape->selectGadget(0);
}

inline PlayerState *ApeAction::chooseAttack()
{
    lookForSpot();
    return getAttack();
}

/* The button for catching knocks. The right stick greets; pushed twice it is a dance. */
inline PlayerState *ApeAction::getAttack()
{
    PlayerState *next = 0;
    PlayerBody *player = this->body;
    if (!(player->stateFlags & STATE_NO_GADGET)) {
        if (PlayerBody_hasInput(player, INPUT_R3_PRESSED)) {
            next = ApeKnock_create(player);
        } else {
            if (ape->player->sticks->rightTurns >= 2)
                next = ApeGreet_create(player, true);
            else if (PlayerBody_wantsLieSwing(player) || PlayerBody_wantsJumpSwing(player) || PlayerBody_wantsStandSwing(player))
                next = ApeGreet_create(player, false);
        }
    }
    return next;
}

inline ApeKnock::~ApeKnock() {}

/* Slides to a stop; the first hit comes after 24 frames. */
inline PlayerState *ApeKnock::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = 0x3040;
    PlayerBody_startSlide(player, -156.0f);
    hitsLeft = 2;
    updatesToHit = updatesOf(24.499998f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "com_s_knock");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 3, 1.0f)->newest->tracks[0].once = 1;
    PlayerEffects_say(&player->effects, VOICE_LINE(45));
    step = &ApeKnock::knock;
    return PlayerState_updateAll(this);
}

/* What Greet and Knock share with the rest of the player. */
/* The same functions as in the player's own headers, with other types of the arguments. */
void PlayerEffects_playSoundAtBodyWithVolume(void *voice, const char *sound, f32 volume) asm("PlayerEffects_playSoundAtBodyWithVolume");

extern "C" {
f32 Random_nextFloat(void *random);             /* a random number from 0 to 1 */
const simd::Octaword *stage_getAreaName();      /* the name of this stage */
}

/* The names of the two actions. */
extern const Name16 KNOCK;
extern const Name16 GREET;

static inline s64 nextSerial() { return D_006A2F28++; }

inline ApeKnock::ApeKnock(PlayerBody *owner) : PlayerState(KNOCK.name, owner), step(&ApeKnock::begin)
{
    fist.center = 0;
    fist.radius = 0.0f;
    updatesToHit = 0;
}

/* Each hit is a sphere of 6 units, 3 units in front of the hand with the gadget and 2 above it. When there is something hard within reach a
 * star appears there, the picture shakes and it can be heard. The power is that of the costume in its table. From frame 40 on
 * the player can do something else. */
inline PlayerState *ApeKnock::knock()
{
    PlayerBody *player = this->body;
    if (hitsLeft > 0 && --updatesToHit == 0) {
        --hitsLeft;
        f32 reach = 6.0f;
        fist.radius = reach;
        /* matching device: read as a whole number, so that the numbers stored above may be stored later. */
        u128 facing = *(const u128 *)&player->mover.facing;
        f32 lead = 3.0f;
        Vector forward = (Vector)facing;
        /* matching device: the registers of the VU0, and the order of the calculations. */
        register Vector place asm("vf1");
        asm("" : "=j"(place) : "0"((Vector)((Matrix *)&player->joints[JOINT_RIGHT_HAND])->row[3]), "j"(lead) : "vf3", "vf4", "vf5");
        Vector lift = (Vector)makeVec(0.0f, 2.0f, 0.0f, 0.0f);
        Vector step = scale(forward, lead);
        place = add(place, lift);
        place = add(place, step);
        asm("" : "=j"(place), "=j"(forward) : "0"(place), "1"(forward) : "vf3");
        Vector start = place;
        LineHit line;
        register Vector to asm("vf3");
        asm("" : "=j"(to) : "0"(add(place, scale(forward, reach))));
        asm("" : "+j"(step) : "j"(to), "j"(forward) : "vf4");
        register Vector from asm("vf2");
        from = subtract(place, step);
        asm("" : "+j"(from), "+j"(place), "+j"(to) : "j"(step));
        asm("" : "+j"(from));
        *(Vector *)&fist.center = place;
        asm("" : "+j"(from));
        /* matching device: the points are given as vectors; as plain 16 bytes they would be moved before fist.center is stored. */
        typedef void FindHit(LineHit *, Vector from, Vector to, s32, s32, s32);
        ((FindHit *)LineHit_construct)(&line, from, to, 0, 0, 0);
        if (line.found) {
            EffectNumber effect;
            simd::Octaword name = Octaword_fromText("fx_com_reflect1");
            effects_playAlong(&effect, &name, start, (Vector)makeVec(0.75f, 0.75f, 0.75f, 0.0f), facing);
            cameras_shake(0.05f, 2.0f, 0.2f, 0.0f);
            PlayerEffects_playSound(&player->effects, "COM2_PC_FootStep_Wood");
            PlayerEffects_playSoundAtBodyWithVolume(&player->effects, "COM2_NonDmanage_MECHBO", 0.7f);
            if (hitsLeft == 0)
                player->action = (PlayerAction)5;
        }
        HitList *hits = D_00697CF8;
        f32 power = costumeRow()->damageStand[0];
        HitList_add(hits, new ApeHit(player, nextSerial(), power, &fist));
        updatesToHit = updatesOf(8.49999809f);
    }
    StateRequest next;
#ifdef VERSION_SCPS_15096
    next.flags = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
#else
    s32 ways = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_LIE;
    if (!PlayerBody_isInAir(player))
        ways = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
    next.flags = ways;
#endif
    next.frame = 40.0f;
    next.blendFrames = 6;
    return playerState_createFromInput(player, next);
}

inline ApeGreet::ApeGreet(PlayerBody *owner, bool dance)
    : SwingAction(GREET.name, owner), updatesOfAction(0), updatesLeft(0), dances(dance)
{
    swing.brake = 2.0f;
}

/* The pushes of the stick are used up. */
inline ApeGreet::~ApeGreet()
{
    StickInput *stick = body->sticks;
    stick->rightTime = 0;
    stick->rightTurns = 0;
}

static inline MotionTrack *newestOf(MotionPlayer *motions) { return motions->newest->tracks; }

/* The dance is three motions one after the other. A call is one motion with one of two voices. The action lasts one second, but
 * the player counts as greeting only for 20 or 8 frames. */
inline void ApeGreet::beginSwing()
{
    PlainMotionClip first, second, third, call;
    PlayerBody *player = this->body;
    player->lying = false;
    s32 frames = 20;
    if (!dances)
        frames = 8;
    player->lookParts = 3;
    updatesLeft = updatesOf(60.499996f);
    updatesOfAction = (s32)((frames + 0.499999f) * game_pictureRate * 0.016666666f);
    if (dances) {
        PlainMotionClip *b = &second;
        PlainMotionClip *c = &third;
        playerMotion_makeWhole(&first, "com_s_dance1");
        playerMotion_makeWhole(b, "com_s_dance2");
        playerMotion_makeWhole(c, "com_s_dance3");
        MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &first, 3, 1.0f);
        motions->newest->tracks[0].once = 1;
        MotionPlayer *next = MotionPlayer_queueMotion(motions, b, 0, 1.0f);
        next->newest->tracks[0].once = 1;
        motions = MotionPlayer_queueMotion(next, c, 0, 1.0f);
        motions->newest->tracks[0].once = 1;
        PlayerEffects_say(&player->effects, VOICE_LINE(42));
    } else {
        PlainMotionClip *d = &call;
        playerMotion_makeWhole(d, "com_s_call");
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), d, 3, 1.0f)->newest->tracks[0].once = 1;
        s32 line = Random_nextFloat(&gameRandom) < 0.7f ? VOICE_LINE(43) : VOICE_LINE(44);
        PlayerEffects_say(&player->effects, line);
    }
}

/* PlayerBody::action is 19, and near the end of the greeting 3 or, for the dance, 4. After one second something else can follow. */
inline PlayerState *ApeGreet::updateSwing()
{
    PlayerBody *player = this->body;
    s32 action = 19;
    s32 left = --updatesOfAction;
    if (left > 0) {
        s32 ends = left < updatesOf(4.4999986f);
        if ((u8)ends)
            action = dances ? 4 : 3;
    }
    PlayerState *result = 0;
    s32 rest = updatesLeft - 1;
    player->action = (PlayerAction)action;
    updatesLeft = rest;
    if (rest <= 0) {
        StateRequest next;
        s32 ways = player->lying ? REQUEST_REST_AT_END | REQUEST_JUMP : REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP;
        /* matching device: the choice is made before the request is filled in. */
        asm("" : "+r"(ways));
        next.flags = ways;
        next.frame = -1.0f;
        next.blendFrames = 12;
        result = playerState_createFromInput(player, next);
    }
    return result;
}

#endif
