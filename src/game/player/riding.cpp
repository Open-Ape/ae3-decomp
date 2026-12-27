/* The player in a vehicle (riding.h). */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/riding.h"

/* Constructs an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

extern "C" {
extern void *gadgetButtons_instance;            /* the menu that puts gadgets on buttons */

void GadgetButtons_fadeTo(void *menu, f32 alpha, f32 speed);   /* it fades to this strength, 0 to 1 */
void VehicleEntity_setInsideView(RiddenVehicle *vehicle, bool inside);
void MotionPart_construct(PlainMotionPart *part);                   /* the whole motion with its normal speed */
void MotionClip_construct(PlainMotionClip *request, const simd::Octaword *name, const PlainMotionPart *part);
/* what happens in this part of a motion, probably its sounds */
void motionEvents_play(s32 motion, f32 time, f32 seconds, void *model, s32, s32, s32);
s32 PlayerBody_wantsJump(PlayerBody *player);                  /* a jump is wanted and allowed */
u128 simd_withW(u128 v, f32 w);                      /* the vector with another w */

/* The oars, each with one stick. */
f32 VehicleBoatInterface_getRightOarSpeed(Boat *boat);                          /* how fast the right oar is moved, -1 to 1 */
f32 VehicleBoatInterface_getLeftOarSpeed(Boat *boat);                          /* the left one */
void VehicleBoatInterface_setRightHand(Boat *boat, const AxisMatrix *hand); /* where one hand is */
void VehicleBoatInterface_setLeftHand(Boat *boat, const AxisMatrix *hand); /* and the other one */
void VehicleBoatInterface_setStrokeStrength(Boat *boat, f32 part);               /* how far the oars are in the water, probably; 0 to 1 */
}

/* The state of a player who sits in the vehicle vehicles_getLatest. `seat`: where, or 0. */
PlayerState *Riding_create(PlayerBody *player, const AxisMatrix *seat)
{
    return new Riding(player, seat);
}

/* The functions of Riding from here on stood inside the class in the original, that is in a header. */

extern const Name16 RIDING = {"Riding"};

inline Riding::Riding(PlayerBody *player, const AxisMatrix *place)
    : PlayerState(RIDING.name, player), step(&Riding::begin), vehicle(0), seat(place), camera(100)
{
    camera.state = this;
}

/* The gadget goes away, the menu of the gadgets fades to one half, and the motion for this vehicle begins. The boat has four
 * motions; they are only looked up here. */
PlayerState *Riding::begin()
{
    PlayerBody *player = body;
    simd::Octaword text;
    PlainMotionClip robotClip;
    simd::Octaword robotName;
    PlainMotionPart part, robotPart;
    PlainMotionClip tankClip;
    simd::Octaword tankName;
    PlainMotionClip carClip;
    simd::Octaword carName;
    void *menu = gadgetButtons_instance;
    player->stateFlags = 0x735F;
    GadgetButtons_fadeTo(menu, 0.5f, 0.08f);
    vehicle = (RiddenVehicle *)vehicles_getLatest();
    vehicle->enter();
    PlayerBody_closeGadgetSelect(player);
    player->action = ACTION_RIDE;
    player->lookParts = 0;
    MotionPlayer_clearQueue(PlayerBody_getMotion(player)->layers);
    PlayerBody_playStanding(player, 0);
    PlayerBody_hideGadget(player);
    switch (vehicle->kind) {
    case VEHICLE_TANK:
        new (&text) simd::Octaword(Octaword_fromText(!player_getCharacter() ? "pl_b_nrm_vcl_w_tnk" : "pl_g_nrm_vcl_w_tnk"));
        tankName = text;
        MotionPart_constructWithRate(&part, 0.0f);
        MotionClip_construct(&tankClip, &tankName, &part);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &tankClip, 5, 1.0f);
        break;
    case VEHICLE_ROBOT:
        new (&text) simd::Octaword(Octaword_fromText(!player_getCharacter() ? "pl_b_nrm_vcl_w_rob" : "pl_g_nrm_vcl_w_rob"));
        robotName = text;
        MotionPart_constructWithRate(&robotPart, 0.0f);
        MotionClip_construct(&robotClip, &robotName, &robotPart);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &robotClip, 5, 1.0f);
        break;
    case VEHICLE_BOAT:
        if (!player_getCharacter()) {
            new (&text) simd::Octaword(Octaword_fromText("pl_b_nrm_boa_w_std"));
            rowing[ROW_NOT] = text;
            new (&text) simd::Octaword(Octaword_fromText("pl_b_nrm_boa_w_wrow"));
            rowing[ROW_BOTH] = text;
            new (&text) simd::Octaword(Octaword_fromText("pl_b_nrm_boa_w_lrow"));
            rowing[ROW_LEFT] = text;
            new (&text) simd::Octaword(Octaword_fromText("pl_b_nrm_boa_w_rrow"));
            rowing[ROW_RIGHT] = text;
        } else {
            new (&text) simd::Octaword(Octaword_fromText("pl_g_nrm_boa_w_std"));
            rowing[ROW_NOT] = text;
            new (&text) simd::Octaword(Octaword_fromText("pl_g_nrm_boa_w_wrow"));
            rowing[ROW_BOTH] = text;
            new (&text) simd::Octaword(Octaword_fromText("pl_g_nrm_boa_w_lrow"));
            rowing[ROW_LEFT] = text;
            new (&text) simd::Octaword(Octaword_fromText("pl_g_nrm_boa_w_rrow"));
            rowing[ROW_RIGHT] = text;
        }
#ifndef VERSION_SCPS_15096
        if (!player_getCostume() && !player_getCharacter()) {
            SwingingPart *scarf = ((SwingingParts *)body->model->chains)->first;
            if (scarf)
                scarf->strength = 0.0f;
        }
#endif
        break;
    case VEHICLE_CAR:
        new (&text) simd::Octaword(Octaword_fromText(!player_getCharacter() ? "pl_b_nrm_vcl_w_car" : "pl_g_nrm_vcl_w_car"));
        carName = text;
        MotionPart_constructBetweenFrames(&part, 0.0f, 26.0f, 26.0f);
        MotionClip_construct(&carClip, &carName, &part);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &carClip, 5, 1.0f);
#ifndef VERSION_SCPS_15096
        if (player_getCostume() == COSTUME_NINJA) {
            SwingingPart *scarf = ((SwingingParts *)body->model->chains)->first;
            if (scarf)
                scarf->shown = false;
        }
#endif
        break;
    }
    step = &Riding::sit;
    return PlayerState_updateAll(this);
}

/* The player is visible on the seat. In the boat the motion of rowing[ROW_NOT] begins. */
PlayerState *Riding::sit()
{
    PlayerBody *player = body;
    time = 0.0f;
    if (vehicle->kind == VEHICLE_BOAT) {
        PlainMotionClip request;
        simd::Octaword name = rowing[ROW_NOT];
        PlainMotionPart unused, part;    /* matching device: there is room for two parts */
        MotionPart_construct(&part);
        MotionClip_construct(&request, &name, &part);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &request, 0, 0.2f);
    }
    step = &Riding::drive;
    return PlayerState_updateAll(this);
}

/* Is it another name? matching device: the parts are compared where they are, so that the first half stays in a register. */
static inline s32 sameHalfName(u128 a, u128 b)
{
    VectorWords equal = __builtin_mips5900_pceqw((VectorWords)a, (VectorWords)b);
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}
#define DIFFERS_FROM(a, b) ({ s32 same = sameHalfName((a).lo, (b).lo) && sameHalfName((a).hi, (b).hi); same ^ 1; })

static inline f32 signOf(f32 value) { return 0.0f < value ? 1.0f : -1.0f; }

static inline void playWhole(PlainMotionPart *part) { MotionPart_construct(part); }
static inline void playAll(PlainMotionPart *part, f32 rate) { MotionPart_constructWithRate(part, rate); }

/* The motion runs forward (1) or backwards (-1). */
static inline void setRate(PlainMotionPart *part, f32 rate) { part->rate = rate; }
#define PART_OF(motion) ((PlainMotionPart *)&(motion)->clip.part.start)

static inline void startRowing(PlayerBody *player, PlainMotionClip &clip, const simd::Octaword &name, const PlainMotionPart &part, s32 blend,
                               f32 speed)
{
    MotionClip_construct(&clip, &name, &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &clip, blend, speed);
}

/* What belongs to this frame of the rowing. */
static inline void playRowing(Riding *self)
{
    PlayerBody *player = self->body;
    MotionTrack *motion = playedMotion(player);
    motionEvents_play(motion->clip.number, motion->time, motion->speed * game_pictureTime, player->model->node->model, 3, 0, 0);
}

/* The speed ends at once, along the ground and upwards. */
#define STOP_MOVING(player) \
    do { \
        u128 rest = Vector_withHeight(0, 0.0f); \
        (player)->mover.velocity.flat.start = (player)->mover.velocity.flat.end = (player)->mover.velocity.flat.value = rest; \
        (player)->mover.velocity.flat.duration = 0.0f; \
        (player)->mover.velocity.flat.time = 0.0f; \
        f32 upwards = simd_getY(0); \
        (player)->mover.velocity.height.start = (player)->mover.velocity.height.end = (player)->mover.velocity.height.value = upwards; \
        (player)->mover.velocity.height.duration = 0.0f; \
        (player)->mover.velocity.height.time = 0.0f; \
    } while (0)

/* The player jumps out when the vehicle is destroyed, or after half a second with a jump button. */
inline PlayerState *Riding::getOut()
{
    register f32 now asm("$f1") = time;     /* matching device: the register, for hide */
    now += game_pictureTime;
    time = now;
    PlayerBody *player = body;
    GadgetButtons_fadeTo(gadgetButtons_instance, 0.5f, 0.08f);
    if (vehicle->life <= 0.0f || (0.5f < time && PlayerBody_wantsJump(player))) {
        f32 height = player->mover.position.height.value;
        u128 place = Vector_withHeight(player->mover.position.flat.value, height);
        player->ground.origin = simd_withW(place, 1.0f);
        return PlayerJump_create(player, AIR_JUMP, 1.0f, 0.0f);
    }
    return 0;
}

/* The ride. Tank: L2 goes inside. Boat: the motion follows the sticks: both oars, one of them, or none; when the sticks point
 * in opposite directions the last motion stays. */
PlayerState *Riding::drive()
{
    PlayerBody *player = body;
    STOP_MOVING(player);
    if (0.1f < time) {
        switch (vehicle->kind) {
        case VEHICLE_TANK:
            if (PlayerBody_hasInput(player, INPUT_SCOPE)) {
                step = &Riding::climbIn;
                return PlayerState_updateAll(this);
            }
            break;
        case VEHICLE_CAR:
            break;
        case VEHICLE_BOAT: {
            Boat *boat = vehicle->query(NAME16("vehicleBoatIF"));
            AxisMatrix one = player->joints[JOINT_LEFT_HAND + 1];
            AxisMatrix other = player->joints[JOINT_LEFT_HAND];
            if (boat) {
                VehicleBoatInterface_setStrokeStrength(boat, 1.0f);
                VehicleBoatInterface_setRightHand(boat, &one);
                VehicleBoatInterface_setLeftHand(boat, &other);
                simd::Octaword current = playedMotion(player)->clip.name;
                /* Each motion has its own copy of the name. */
                PlainMotionClip clip;
                simd::Octaword still;
                PlainMotionPart rowed, whole;
                simd::Octaword both, turnLeft, turnRight;
                f32 rightSpeed = VehicleBoatInterface_getRightOarSpeed(boat);
                f32 leftSpeed = VehicleBoatInterface_getLeftOarSpeed(boat);
                if (rightSpeed == 0.0f && leftSpeed == 0.0f) {
                    if (DIFFERS_FROM(current, rowing[ROW_NOT])) {
                        /* matching device: the address is taken first. */
                        const simd::Octaword *name = &still;
                        still = rowing[ROW_NOT];
                        playWhole(&whole);
                        MotionClip_construct(&clip, name, &whole);
                        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &clip, 120, 0.2f);
                    }
                    VehicleBoatInterface_setStrokeStrength(boat, 0.0f);
                } else if (0.0f < rightSpeed * leftSpeed) {
                    if (DIFFERS_FROM(current, rowing[ROW_BOTH])) {
                        both = rowing[ROW_BOTH];
                        playAll(&rowed, signOf(rightSpeed));
                        MotionClip_construct(&clip, &both, &rowed);
                        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &clip, 40, absolute(rightSpeed + leftSpeed) * 0.5f);
                    } else {
                        f32 now = absolute(playedMotion(player)->time);
                        MotionTrack *motion = playedMotion(player);
                        f32 part = now / motion->clip.part.end;
                        setRate(PART_OF(motion), signOf(rightSpeed));
                        f32 fromMiddle = part - 0.5f;
                        VehicleBoatInterface_setStrokeStrength(boat, (0.25f - fromMiddle * fromMiddle) * 4.0f);
                    }
                    playRowing(this);
                } else if (leftSpeed == 0.0f) {
                    if (DIFFERS_FROM(current, rowing[ROW_RIGHT])) {
                        turnLeft = rowing[ROW_RIGHT];
                        playAll(&rowed, signOf(rightSpeed));
                        startRowing(player, clip, turnLeft, rowed, 20, absolute(rightSpeed));
                    } else {
                        setRate(PART_OF(playedMotion(player)), signOf(rightSpeed));
                        playedMotion(player)->speed = absolute(rightSpeed);
                    }
                    playRowing(this);
                } else if (rightSpeed == 0.0f) {
                    if (DIFFERS_FROM(current, rowing[ROW_LEFT])) {
                        turnRight = rowing[ROW_LEFT];
                        playAll(&rowed, signOf(leftSpeed));
                        startRowing(player, clip, turnRight, rowed, 20, absolute(leftSpeed));
                    } else {
                        setRate(PART_OF(playedMotion(player)), signOf(leftSpeed));
                        playedMotion(player)->speed = absolute(leftSpeed);
                    }
                    playRowing(this);
                }
            }
            break;
        }
        }
    }
    return getOut();
}

/* Into the tank: the player is not visible any more.
 * matching device: here and below the flags of the player are written as numbers. */
PlayerState *Riding::climbIn()
{
    PlayerBody *player = body;
    VehicleEntity_setInsideView(vehicle, true);
    time = 0.0f;
    (u8 &)player->visible = false;
    step = &Riding::hide;
    return PlayerState_updateAll(this);
}

/* Inside the tank until L2 is pushed again. */
PlayerState *Riding::hide()
{
    PlayerBody *player = body;
    PlayerState *next;
    STOP_MOVING(player);
    (u8 &)player->visible = false;
    if (0.1f < time && PlayerBody_hasInput(player, INPUT_SCOPE)) {
        VehicleEntity_setInsideView(vehicle, false);
        (u8 &)player->visible = true;
        step = &Riding::sit;
        screenGhost_start(0.3f, 0.6f);
        next = PlayerState_updateAll(this);
    } else {
        next = getOut();
    }
    return next;
}

/* The menu of the gadgets and the gadget are back. The player cannot hold on to anything until he or she lands. */
inline Riding::~Riding()
{
    PlayerBody *player = body;
    f32 alpha = 1.0f, speed = 0.08f;
    void *menu = gadgetButtons_instance;
    GadgetButtons_fadeTo(menu, alpha, speed);
    PlayerBody_showGadget(player);
#ifndef VERSION_SCPS_15096
    if (player_getCostume() == COSTUME_NINJA) {
        SwingingPart *scarf = ((SwingingParts *)body->model->chains)->first;
        if (scarf)
            scarf->shown = true;
    }
    if (player_getCostume() == COSTUME_NORMAL && player_getCharacter() == 0) {
        SwingingPart *scarf = ((SwingingParts *)body->model->chains)->first;
        if (scarf)
            scarf->strength = 1.0f;
    }
#endif
    (u8 &)player->letGo = true;         /* matching device: written as a number */
    player->noHoldTime = -1.0f;
    if (vehicle) {
        VehicleEntity_setInsideView(vehicle, false);
        asm volatile("" : : "r"(this));     /* matching device: `this` stays in its register */
        vehicle->leave();
        player->visible = true;
    }
}

/* Puts the player on the seat, before the player is drawn and after the vehicle has moved. */
inline void Riding::putOnSeat()
{
    PlayerBody *player = body;
    if (seat) {
        player->mover.place = (AxisMatrix *)seat;
        player->mover.matrix = *seat;
    }
}

void Riding::interact() { putOnSeat(); }

void Riding::preDraw() { putOnSeat(); }

inline void RidingCamera::aim(FollowCamera *camera)
{
    if (state->vehicle->kind == VEHICLE_BOAT) {
        camera->settings.yaw = 3.141592264f;
        camera->settings.flags &= ~CAMERA_FLAG_40;
    }
}
