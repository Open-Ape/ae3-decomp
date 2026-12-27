/*
 * The RC Car: the remote control in the player's hand, and the car. include/game/gadgets/rc_car.h and
 * include/game/gadgets/rc_car_entity.h have the classes and the functions that the original had inside them.
 * docs/game/gadgets/rc_car.md describes how the car starts, drives and ends.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/rc_car.h"
#include "m2c_ee_packed.h"

/* The remote control is taken into the hand: if there is no car one starts at once, but not while the quick choice of a
 * gadget is open (then rcCar_use waits for the stick), while the gadget cannot be seen, in the first quarter of a second
 * after a ride or while the pause menu is open (both probably). */
void RCCarRemote::onSelect()
{
    PlayerBody_setHold(player, 1);
    if (!car && player->gadgetShown && !Costume_isMenuOpen(player->costume) && player->unknown_838 >= 0.25f && !pauseMenu_isOpen())
        startCar();
}

/* The remote control is put away. The car stays in the world and rolls to a stop. */
void RCCarRemote::onDeselect()
{
    EffectHandle_remove(&antennaEffect);
    EffectHandle_remove(&waveEffect);
    if (car)
        car->stopMotor(false);
}

/* A point moved by a matrix whose rows are given. matching device: transformPoint would take the address of the matrix. */
static inline Vector movePoint(Vector right, Vector up, Vector forward, Vector place, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, right, v, 1, right);
    r = __builtin_mips5900_vmaddbc(15, r, up, v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, forward, v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, place, vf0, 8, r);
}

/* Puts the remote control into the hand before it is drawn, and calculates for the two effects where the tip of the antenna is
 * and where the car is from there. */
void RCCarRemote::attach()
{
    GadgetModel *remote = model;
    PlayerBody_putOnJoint(player, remote, JOINT_RIGHT_HAND);
    PlayerBody *owner = player;
#define HAND(number) ((Vector)((const Matrix *)&owner->joints[JOINT_RIGHT_HAND])->row[number])
    Vector tip = (Vector)makeVecHighFirst(-5.5f, -2.25f, 12.0f, 0.0f);
    tip = movePoint(HAND(0), HAND(1), HAND(2), HAND(3), tip);
#undef HAND
    antenna = (u128)tip;
    if (car) {
        Vector way = subtract(add(car->position, (Vector)makeVecHighFirst(0.0f, 3.0f, 0.0f, 0.0f)), tip);
        Vector direction = normalize(way);
        toCar = (u128)direction;
        f32 stretch = lesser(length(way) * 0.1f, 4.0f);
        waveSize = makeVecHighFirst(1.0f, stretch, 1.0f, 0.0f);
    }
}

/* Starts an effect that follows the values in its EffectAnchor from now on. */
static inline void startEffect(EffectHandle &handle, const char *name, const u128 &position)
{
    EffectNumber started;
    simd::Octaword effect = Octaword_fromText(name);
    effects_playAt(&started, &effect, position);
    (EffectNumber &)handle = started;
}

/* While there is a car and the remote control can be seen, two effects show the radio waves. */
void RCCarRemote::onUpdate()
{
    --updatesToStart;
    if (car && ModelHolder_isShown(this)) {
        if (!EffectHandle_isAlive(&waveEffect)) {
            if (!EffectHandle_isAlive(&antennaEffect)) {
                startEffect(antennaEffect, "fx_pl_com_rcc_propo", 0);
                EffectAnchor *anchor = EffectHandle_following(&antennaEffect);
                anchor->unknown_04 = 0;
                anchor->frames = -1;
                EffectHandle_following(&antennaEffect)->position = &antenna;
            }
            startEffect(waveEffect, "fx_pl_com_rcc_wave", 0);
            EffectAnchor *anchor = EffectHandle_following(&waveEffect);
            anchor->unknown_04 = 0;
            anchor->frames = -1;
            EffectHandle_following(&waveEffect)->position = &antenna;
            EffectHandle_following(&waveEffect)->direction = &toCar;
            EffectHandle_following(&waveEffect)->size = &waveSize;
        }
    } else {
        EffectHandle_remove(&antennaEffect);
        EffectHandle_remove(&waveEffect);
    }
}

/* A point so many units above another one. */
static inline u128 pointAbove(u128 place, f32 distance)
{
    Vector point = add((Vector)place, (Vector)m2c_ee_vec4_bits(0.0f, distance, 0.0f, 0.0f));
    return (u128)point;
}

/* Puts the model, the start of the trail and two spheres to where the car is now: one of 4 units in which others hit it, and one
 * of 6 units with which it rams. */
void RCCarEntity::preDraw()
{
    Mover_makeMatrix(place.mover(), 0);
    /* matching device: the model through a pointer of its own. */
    GadgetModel *model = &this->model;
    ModelNode_setShown(model, visible);
    ModelNode_setMatrix(model, &place.matrix);
    SceneLayer *layer = SceneManager_getFirst(getSceneManager());
    u64 inView = (layer->views & model->object->views) != 0;
    model->shadowSize = (visible & inView) ? 4.0f : 0.0f;
    model->shadowDepth = 100.0f;
    ModelNode_preDraw(model);

    u128 here = withY(place.position.value, place.height.value);
    (u128 &)position = here;
    trailPosition = (Vector)pointAbove(here, 0.5f);
    trailDirection = place.matrix.row[2];
    collision_addSphere(4, pointAbove(here, 2.0f), 4.0f, this, 0);

    HitSphere sphere;
    sphere.center = withY(place.position.value, place.height.value);
    sphere.radius = 6.0f;
    (HitSphere &)body = sphere;
}

/* Once per frame while the game runs: the car explodes in a dangerous place (not in the first 0.2 seconds), touches the objects
 * within 3 units, which presses buttons (ButtonEntity_onTouch), and while it is driven it rams in every 8th frame. */
void RCCarEntity::interact()
{
    if (time >= 0.2f) {
        Volume *volume = attrVolumes_find((u128)position);
        if (volume && volume->kind < 6) {   /* kinds from 6 on do nothing to the car */
            destroy(true);
            return;
        }
    }

    FoundShapes found;
    FoundObjects_constructInSphere(&found, (u128)position, 3.0f, this, 1);
    for (s32 i = 0; i < found.count; ++i)
        found.items[i].entity->onTouch(this, 0, found.items[i].shape, (u128)position);
    if (ramming && --updatesToHit <= 0) {
        updatesToHit = 8;
        serial = newSerial();
        ram();
    }
    EntityHitList_destruct(&found);
}

/* One frame of the car: the trail, the speed (from the stick, or it rolls to a stop), the way between walls and over the
 * ground, and the tilt of the model. */
void RCCarEntity::update()
{
    ramming = false;
    f32 seconds = game_pictureTime;
    time += seconds;
    if (!airborne) {
        if (!pushed) {
            if (!EffectHandle_isAlive(&trail)) {
                startEffect(trail, "fx_pl_com_rcc_trail", (const u128 &)position);
                EffectAnchor *anchor = EffectHandle_following(&trail);
                anchor->frames = -1;
                anchor->unknown_04 = 0;
                EffectHandle_following(&trail)->position = (const u128 *)&trailPosition;
                EffectHandle_following(&trail)->direction = &trailDirection;
            }
        } else if (EffectHandle_isAlive(&trail)) {
            EffectHandle_remove(&trail);
        }
    } else if (EffectHandle_isAlive(&trail)) {
        EffectHandle_remove(&trail);
    }
    Mover_update(place.mover());
    if (remote->selected && time >= 0.2f)
        drive();
    else
        coast();

    Vector way = scale((Vector)withY(place.velocity.value, place.velocityY.value), seconds);
    u128 step = (u128)way;
    /* matching device: the address of the step is calculated once. */
    u128 *left = &step;
    slideAlongWalls(left);
    updateGround(left);
    slideAlongWalls(left);
    u128 moved = step;
    Vector there = add((Vector)place.position.value, (Vector)withY(moved, 0.0f));
    place.position.value = (u128)there;
    HOLD_TWEEN(place.position, Vector_withHeight(place.position.value, 0.0f));
    f32 height = place.height.value + getY((Vector)moved);
    HOLD_TWEEN(place.height, height);

    f32 tilt = wrapAngle(getX(dotVec((Vector)place.heading.direction, (Vector)groundNormal))
                         + getY((Vector)step) * (-10.0f * DEGREE));
    /* The model leans with the slope, and in the air by 10 degrees for each unit of the way up or down in this frame. It gets
     * there within 0.05 seconds. */
#define TILT place.heading.turns.pitch
    TILT.start = TILT.value;
    TILT.end = tilt;
    TILT.curve = easeOut;
    TILT.duration = 0.05f;
    place.pivot = makeVec(0.0f, 0.0f, 1.0f, 0.0f);
    TILT.time = 0.0f;
    TILT.time = lesser(0.0f, 0.05f);
#undef TILT
    pushed = false;
}

/* Moving ground carries the car along: PlatformEntity_onTouch asks for the part "force" and calls this. */
void RCCarEntity::moveBy(const Matrix *move)
{
    Mover_moveWith(place.mover(), move);
    pushed = true;
}

/* The right stick steers: the car speeds up to where the stick points and turns there with 960 degrees per second. While it
 * is more than 8 degrees off, the speed falls in each frame, the more the less the stick is pushed. With the stick at rest it
 * coasts, also while the player hides and in states with STATE_NO_GADGET, except in the view through the scope. Called
 * every frame while the remote control is in the hand, but not in the first 0.2 seconds of the car. */
void RCCarEntity::drive()
{
    PlayerBody *player = remote->player;
    if (!theRCCarRemote)
        return;
    if (stunUpdates > 0) {
        --stunUpdates;
        return;
    }

    /* How fast each kind of car is: what is added to the speed in each frame with the stick at its end, and the greatest speed;
     * units per second. */
    f32 acceleration, fastest;
    if (carKind == RCCAR_KIND_2) {
        acceleration = 16.0f;
        fastest = 115.0f;
    } else if (carKind == RCCAR_KIND_3) {
        acceleration = 10.0f;
        fastest = 60.0f;
    } else {
        acceleration = 12.6f;
        fastest = 84.0f;
    }

    bool throughScope = cameras_getCurrent() == scopeCamera_find();
    if (PlayerBody_hasInput(player, INPUT_AIM) && player->action != ACTION_HIDE &&
        (throughScope || !(player->stateFlags & STATE_NO_GADGET))) {
        PlayerBody_closeGadgetSelect(player);
        u128 stick = PlayerBody_getRightDirection(player);
        wanted = stick;
        Heading_turnTo(&place.heading.direction, stick, 960.0f * DEGREE);
        u128 way = wanted;
        f32 amount = PlayerBody_getRightLength(player) * acceleration;
        Vector change = scale((Vector)way, amount);
        VectorTween_push(&place.velocity, (u128)change, fastest);
        ramming = true;
        playMotor();
        if (surface && Random_nextFloat(&gameRandom) < 0.25f) {
            const char *effect = (const char *)&surface->effect;
            if (effect && *effect) {
                EffectNumber started;
                simd::Octaword name = surface->effect;
                u128 here = place.position.value;
                /* matching device: the first half of the name is read before the place is taken apart. */
                asm("" : "+r"(here));
                effects_playAt(&started, &name, withY(here, place.height.value));
            }
        }
    } else {
        coast();
        place.heading.yaw.duration = 0.0f;
        place.heading.yaw.start = place.heading.yaw.end = place.heading.yaw.value;
        place.heading.yaw.time = 0.0f;
    }

    static const f32 offCourse = fastCos(8.0f * DEGREE);
    if (getX(dotVec((Vector)wanted, (Vector)place.heading.direction)) < offCourse) {
        /* Between 0.4 and 0.8. */
        f32 brake = lesser(greater(PlayerBody_getRightLength(player), 0.5f), 1.0f) * 0.8f;
        VectorTween_scale(&place.velocity, makeVec(brake, 1.0f, brake, 0.0f));
    }
    fast = length((Vector)place.velocity.value) >= fastest * 0.5f;
}

/* Nobody drives: each frame takes a quarter of the speed away, and the motor stops. */
void RCCarEntity::coast()
{
    VectorTween_scale(&place.velocity, makeVec(0.75f, 1.0f, 0.75f, valueOf(0.0f)));
    stopMotor(true);
}

static const Name32 SHOT = {"COM3_Rifle_Shoot"};

static inline bool exists(const Entity *entity)
{
    return (u32)entity->state < ENTITY_DEAD;
}

/* The end of the car, with an explosion or without one. */
void RCCarEntity::destroy(bool explodes)
{
    if (exists(this)) {
        if (explodes) {
            const char *explosion;
            if (carKind == RCCAR_KIND_3) {
                sound_playAt(NameCopy(SHOT), (u128)position, 0x40, 0x40, 0, 0, 0, 1.0f);
                cameras_shake(0.4f, 4.0f, 0.7f, 0.0f);
                explosion = "rccar3_explosion";
            } else {
                cameras_shake(0.2f, 2.0f, 0.4f, 0.0f);
                explosion = "rccar_explosion";
            }
            startExplosion(explosion, currentPlayer, (u128)position, asBits(unitY()));
        }
        visible = false;
        ModelNode_setShown(&model, false);
        remote->car = 0;
        HitList_deleteOfAttacker(D_00697CF8, this);
        stopMotor(false);
        Entity_kill(this);
    }
}

/* Hits everything within 6 units except the player, once. The damage is in the table gmechaconfig.exdb, row "rcc". */
void RCCarEntity::ram()
{
    RCCarHit *hit = new RCCarHit(this, serial, PlayerSettings_findMachine(playerSettings, "rcc")->damage1, game_pictureTime, &body);
    HitList *hits = D_00697CF8;
    HitList_add(hits, hit);
}

/* Every hit destroys the car, except one of its own. */
s32 RCCarEntity::onHit(Entity *source, s32 shape, const Hit *hit)
{
    if (source == this)
        return 0;
    destroy(true);
    return 1;
}

/* Gives out its own parts "rccar" and "force". For "item_chatcher", which collects items, it answers with that of the player: what
 * the car touches the player gets. */
void *RCCarEntity::query(u128 name)
{
    if (m2c_ee_eq128(name, NAME16("rccar")))
        return &part;
    if (m2c_ee_eq128(name, NAME16("item_chatcher")))
        return getPlayer()->query(NAME16("item_chatcher"));
    return m2c_ee_ne128(name, NAME16("force")) ? 0 : &force;
}

static const Name32 WATER = {"water"};

/* Looks for the ground from 3 units above to 0.5 units above the place of the car (from higher up if it falls faster). On the
 * ground the car stands on it, explodes in water, and goes along if the ground moves. Otherwise it falls, 12 units per second
 * faster in each frame, up to 1200. step is the way of this frame; its height is set to 0 on the ground. */
void RCCarEntity::updateGround(u128 *step)
{
    /* matching device: used at the end only; the rest goes through this. */
    Placement *place = &this->place;
    u128 here = withY(this->place.position.value, this->place.height.value);
    f32 reach = 3.0f;
    f32 fall = this->place.velocityY.value * game_pictureTime;
    if (fall <= -reach)
        reach = -fall;
    u8 unused = 0;
    s32 color = 5;
    Vector foot = (Vector)here;
    /* matching device: these three keep the order in which the two ends of the line are calculated. */
    asm("" : "+r"(unused), "+r"(color));
    u128 up = withY(0, reach);
    u128 low = withY(0, 0.5f);
    Vector lowOffset = (Vector)low;
    asm("" : "+j"(lowOffset), "+r"(up) : "r"(low));
    Vector lower = __builtin_mips5900_vadd(15, foot, lowOffset, lowOffset);
    asm("" : "+j"(foot) : "r"((u128)lower));
    Vector upper = add(foot, (Vector)up);
    playerDebug_addLine(color, (u128)upper, (u128)lower, unused);
    LineHit hit;
    LineHit_constructThick(&hit, (u128)upper, (u128)lower, 0, 0, 0, 1.0f);
    if (hit.found) {
        airborne = false;
        const Surface *ground = getWallAttribute(hit.index);
        simd::Octaword water = WATER.name;
        if (sameName(ground->name, water)) {
            destroy(true);
        } else if (this->place.velocityY.value <= 0.0f) {
            surface = getWallAttribute(hit.index);
            u128 normal = hit.normal;
            if (getY((Vector)normal) > 0.5f) {
                f32 height = getY((Vector)hit.point);
                HOLD_TWEEN(this->place.height, height);
                groundNormal = normal;
            }
            *step = withY(*step, 0.0f);
            HOLD_TWEEN(this->place.velocityY, 0.0f);
            if (hit.owner) {
                Matrix move;
                if ((u8)hit.owner->getMatrix(NAME16("drag"), &move))
                    Mover_moveWith(place->mover(), &move);
            }
        }
    } else {
        this->place.velocityY.duration = 0.0f;
        this->place.velocityY.time = 0.0f;
        surface = 0;
        airborne = true;
        f32 speed = limited(this->place.velocityY.value + -12.0f, 1200.0f);
        this->place.velocityY.start = this->place.velocityY.end = this->place.velocityY.value = speed;
    }
}

/* Shortens the step at walls: tested is a sphere of 1.5 units, 3.48 above the ground. */
void RCCarEntity::slideAlongWalls(u128 *step)
{
    Mover_collideWithWalls(&place, step, makeVec(0.0f, 3.48f, 0.0f, valueOf(0.0f)), 1.5f);
}

/* The sound of the motor starts or follows the car. */
void RCCarEntity::playMotor()
{
    if (!motorRuns) {
        PlayerEffects_startLoopAt(&remote->player->effects, "Mech_RadiYonku_Run", (u128)position, 0);
        motorRuns = true;
    }
    PlayerEffects_moveLoop(&remote->player->effects, (u128)position, 0);
}

static const Name32 STOP = {"Mech_RadiYonku_Stop"};

/* Ends the sound of the motor, if it runs. */
void RCCarEntity::stopMotor(bool audible)
{
    if (motorRuns) {
        PlayerEffects_stopLoop(&remote->player->effects, 0);
        motorRuns = false;
        if (audible)
            sound_playAt(NameCopy(STOP), (u128)position, 0x40, 0x40, 0, 0, 0, 1.0f);
    }
}

/* The player's clothes make their remote control. */
RCCarRemote *RCCarRemote_create(PlayerBody *player)
{
    return new RCCarRemote(player);
}

/* Asked every frame while the remote control is in the hand. R3 starts a new car; in the quick choice of a gadget the right stick
 * does it as well if there is none. Nothing happens while the player hides. The answer is always 0: the player goes
 * on as before. */
PlayerState *rcCar_use(const PlayerState *state)
{
    PlayerBody *player = state->body;
    RCCarRemote *remote = theRCCarRemote;
    if (remote && player->action != ACTION_HIDE) {
        bool stick = false;
        if (!rcCar_getCar() && Costume_isMenuOpen(((const GadgetUser *)state)->costume))
            stick = PlayerBody_hasInput(player, INPUT_AIM) != 0;
        s32 button = PlayerBody_hasInput(player, INPUT_R3_ALONE);
        if (stick || button) {
            PlayerBody_closeGadgetSelect(player);
            remote->startCar();
        }
    }
    return 0;
}

/* The car that is in the world, or 0. */
RCCarEntity *rcCar_getCar()
{
    return theRCCarRemote ? theRCCarRemote->car : 0;
}

/* Is this object the car? */
s32 rcCar_isCar(const Entity *entity)
{
    s32 same = 0;
    if (theRCCarRemote) {
        RCCarEntity *car = theRCCarRemote->car;
        if (car)
            same = car == entity;
    }
    return same;
}

/* Chooses the kind of car and loads its model in the background. Does nothing while there is a car. */
void rcCar_setKind(s32 kind)
{
    if (rcCar_getCar())
        return;
    D_006499AC = kind;
    FileSlot *file = rcCarDataBuffer;
    StaticDataBuffer_load(file, playerCar_getModelName(), 0);
}

/* The car has hit something: for 6 frames (of 60 per second) it does not obey the stick. */
void RCCarHit::onHit(s32 result)
{
    car->stunUpdates = updatesOf(6.4999986f);
}
