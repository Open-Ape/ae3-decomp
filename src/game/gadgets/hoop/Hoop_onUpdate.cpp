/*
 * What the Dash Hoop does in every frame while it is in the hand. The rest of it is in src/game/gadgets/hoop.cpp.
 *
 * matching device: a file of its own, because Hoop::updateSway needs -fforce-addr (build.flags): the address of the angle is
 * formed before the test in wrapAngle. Hoop::onUpdate matches with and without it; it is here because the constants of the two
 * functions lie side by side in the original.
 */

#define HOOP_CLASSES_ONLY
#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/hoop.h"

/* One less, but not below 0. matching device: in the one instruction that the EE has for the larger of two numbers. */
static inline s32 countDown(s32 number)
{
    s32 left;
    number--;
    __asm__("pmaxw %0,%1,%2" : "=r"(left) : "r"(number), "0"(0));
    __asm__("sll %0,%1,0" : "=r"(number) : "r"(left));
    return number;
}

/* While the stick does not move the player (STATE_NO_GADGET), the hoop does not follow it either. The Japanese version has no such
 * test. */
#ifdef VERSION_SCPS_15096
#define FOLLOWS_STICK(player) 1
#else
#define FOLLOWS_STICK(player) (!((player)->stateFlags & STATE_NO_GADGET))
#endif

/* Counts down; true when the end is reached. The Japanese version tests it in another way. */
#ifdef VERSION_SCPS_15096
#define RUNS_EMPTY(updates) ((updates) > 0 && --(updates) == 0)
#else
#define RUNS_EMPTY(updates) (--(updates) <= 0)
#endif

static const Name32 HOOP_READY_SOUND = {"GmcHoopReady_LP"};

/* Starts an effect that stays with the model and moves with it until it is removed. */
static inline void startGlow(EffectHandle &glow, GadgetModel *model, const char *effect)
{
    const Matrix *place = ModelNode_getMatrix(model);
    EffectHandle_remove(&glow);
    EffectNumber number;
    simd::Octaword name = Octaword_fromText(effect);
    effects_playAt(&number, &name, place->row[3]);
    (EffectNumber &)glow = number;
    EffectAnchor *anchor = EffectHandle_following(&glow);
    anchor->frames = -1;
    anchor->unknown_04 = 0;
    EffectHandle_following(&glow)->matrix = place;
    EffectHandle_setDepthShift(&glow, 0.5f);
}

/* Starts the flash when the hoop gets full. */
static inline void startFlash(EffectNumber *flash, const u128 &place)
{
    simd::Octaword name = Octaword_fromText("fx_pl_com_hoop1");
    effects_playScaled(flash, &name, (VectorWords)place, (VectorWords)makeVecHighFirst(1.5f, 1.5f, 1.5f, 0.0f));
}

/* One frame with the hoop in the hand: moves it, fills it when the stick has been turned often enough, and lets the energy of a
 * full one run out. */
void Hoop::onUpdate()
{
    PlayerBody *owner = player;
    if (owner->controlled) {
        if (updatesLeft > 0) {
            extraUpdates = 0;
            updatesLeft = 1;
        }
    }
    bool free = !owner->controlled && !owner->lying;
    s32 visible = ModelHolder_isShown(this);
    updateSway();

    bobAngle = remainder(bobAngle + 5.0f * DEGREE, 2.0f * PI);
    f32 bob = fastSin(bobAngle) * 0.6f;
    u128 lean = 0;
    if (FOLLOWS_STICK(owner)) {
        u128 pushed = PlayerBody_getRightDirection(owner);
        Vector way = scale((Vector)pushed, 3.0f);
        lean = (u128)way;
    }
    offset = withY(lean, bob);

    if (updatesLeft == 0) {
        if (free && pauseUpdates == 0 && StickCounter_getLevel(&stick) >= 0) {
            Hoop *hoop = theHoop;
            /* matching device: one more use, which decides the register. */
            asm("" : "+r"(hoop));
            hoop->fill();
            const u128 *place = &ModelNode_getMatrix(model)->row[3];
            EffectNumber flash;
            startFlash(&flash, *place);
            EffectAnchor *anchor = EffectHandle_following(&flash);
            anchor->frames = -1;
            anchor->unknown_04 = 0;
            EffectHandle_following(&flash)->position = place;
            startGlow(readyGlow, model, "fx_pl_com_hoop2");
            hoop_stopDashSound();
            hoop_startReadySound(addressOf(NameCopy(HOOP_READY_SOUND)));
        }
    } else {
        if (extraUpdates > 0 && stick.turns > 0) {
            extraUpdates = countDown(extraUpdates);
        } else if (RUNS_EMPTY(updatesLeft)) {
            theHoop->stop();
            theHoop->pauseUpdates = (s32)(playerSettings->hoopDisabledTime * game_pictureRate);
        }
        bobAngle = 0.0f;
        sway.turn = -0.5235987f;    /* -30 degrees */
    }
    pauseUpdates = countDown(pauseUpdates);

    if (visible) {
        if (!EffectHandle_isAlive(&glow))
            startGlow(glow, model, "fx_pl_com_hoop0");
    } else if (EffectHandle_isAlive(&glow)) {
        EffectHandle_remove(&glow);
    }
}

/* Moves the hoop on by one frame, called by Hoop::onUpdate. When the waist goes up or down, that pushes the tilt; more than 6
 * units in one frame count as 6. */
void Hoop::updateSway()
{
    f32 height = sway.height, turn = sway.turn;
    f32 push = greater(height - sway.lastHeight, -6.0f);
    push = lesser(push, 6.0f);
    sway.angle = wrapAngle(sway.angle + turn);

    sway.tilt += sway.tiltSpeed * game_pictureTime;
    push *= 0.2f;
    sway.turn = turn * 0.9f;
    sway.lastHeight = height;
    sway.tiltSpeed -= sway.tilt * 25.0f;
    sway.tilt += push;
    sway.tiltSpeed -= sway.tiltSpeed * 0.2f;
}
