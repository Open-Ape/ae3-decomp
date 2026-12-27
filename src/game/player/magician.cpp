/*
 * The costume of the magician: the maracas and the genie. include/game/player/magician.h says what the magician can do and has the
 * attacks.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/magician.h"

/* normalize. matching device: the result takes the register of the vector. */
static inline Vector normalizeInPlace(Vector v)
{
    Vector r = dotVec(v, v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, r, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* ---- The maracas ---- */

void MagicianMaracas::attach()
{
    GadgetModel *right = model;
    GadgetModel *left = &second;
    PlayerBody_putOnJoint(player, right, JOINT_RIGHT_HAND);
    PlayerBody_putOnJoint(player, left, JOINT_LEFT_HAND);
    ModelNode_preDraw(left);
    placeEnds();
}

/* A bone of a model in the world. */
static inline u128 placeOfBone(ModelObject *object, const simd::Octaword &name)
{
    Animator *animator = object->animator;
    Matrix *bones = Animator_getModelMtxArray(animator);
    MatrixRows world;
    world.row[0] = (const u128 &)animator->matrix.row[0];
    world.row[1] = (const u128 &)animator->matrix.row[1];
    world.row[2] = (const u128 &)animator->matrix.row[2];
    world.row[3] = (const u128 &)animator->matrix.row[3];
    /* matching device: the base of the table is the first operand of the sum. */
    u128 bone = ((const Matrix *)((u32)bones + ((u32)Animator_findNode(animator, &name) << 6)))->row[3];
    return asPosition(bits(transform((const Matrix &)world, (Vector)bone)));
}

extern const Name32 MARACAS = {"jnt_maracas"};

/* The spheres with which the maracas hit have a radius of 10 units. */
void MagicianMaracas::placeEnds()
{
    /* matching device: the name and the spheres are copied as vectors. */
    struct NameRows { Vector low, high; };
    struct Ball { Vector center; f32 radius; };
    NameRows name = (const NameRows &)MARACAS;
    u128 right = placeOfBone(model->object, (const simd::Octaword &)name);
    u128 left = placeOfBone(second.object, (const simd::Octaword &)name);
    /* matching device: the second sphere is read first. */
    Ball *to = (Ball *)ends.spheres[1];
    Ball *from = (Ball *)ends.spheres[0];
    from->center = (Vector)right;
    from->radius = 10.0f;
    to->center = (Vector)left;
    to->radius = 10.0f;
}

extern const f32 danceReach = 100.0f;
/* Nothing that is known reads it. */
extern const f32 unknown_0070C5B8 = 10.0f;
extern const char SHAKE_SOUND[] __attribute__((aligned(8))) = "COM3_Maracas_Shake";
extern const char WAVE_SHOT[] __attribute__((aligned(8))) = "mgc_wave";

/* BulletEntity_mgc_wave_create, and hitAround, keepNear, squash, findTargets and onHit of the genie, are in files of their own: they
 * do not match yet when they are compiled together with the rest. */

void BulletEntity_mgc_wave::onHitWall(u128, Vector) {}

/* The magician has nothing that hangs. */
void MagicianCostume::attachCloth() {}

/* ---- The genie ---- */

s32 genieEntity_create(MagicianCostume *magician, u8 follows)
{
    s32 made = false;
    if (!theGenie) {
        theGenie = new genieEntity(magician, follows);
        made = true;
    }
    return made;
}

extern const Name16 DANCING = {"Dancing"};

PlayerState *MagicianDance_create(MagicianCostume *magician)
{
    return new MagicianDance(magician);
}

extern const Name16 STAND_SWING = {"StandSwing"};

PlayerState *MagicianStandSwing_create(MagicianCostume *magician)
{
    return new MagicianStandSwing(magician);
}

/* The size of the model of the genie: the class is aligned to 16 in the original, which its header leaves out. */
enum { GENIE_MODEL_SIZE = 0x70 };

static inline ModelHolder *makeModel(simd::Octaword &name, simd::Octaword &file)
{
    void *place = operator new(GENIE_MODEL_SIZE);
    new (&file) simd::Octaword(playerFile_make("pl", 0, COSTUME_MAGICIAN, "djinn"));
    new (&name) simd::Octaword(Octaword_fromText(""));
    return new (place) ModelHolder(file, name, 2);
}

/* `name` ("genie") and `file` are room for names. */
inline genieEntity::genieEntity(MagicianCostume *owner, simd::Octaword &name, simd::Octaword &file)
    : Entity("genie", sizeof(genieEntity), *new (&name) simd::Octaword(Octaword_fromText("genie")), ENTITY_PLAYER), link(this), magician(owner), model(makeModel(name, file)),
      updatesToSerial(0), mode(-1), musicStep(0), age(0.0f), idle(0.0f), updatesLeft(0), updatesToWave(0), visible(true),
      updated(false), unknown_3CA(false), steered(false), pulled(false), steerUpdates(0), hurtUpdates(0), danceEffect(-1), danceEffectSerial(-1), unknown_3DC(-1), unknown_3DE(-1), unknown_400(0),
      hitStop(0), squashUpdates(0), unknown_6A0(0), updatesToDance(0)
{
}

/* matching device: the compiler makes two copies of a constructor, and in retail the last lines of the second one call a function
 * for what the first one has in place. So both copies are functions here, as with Costume (costume_change.cpp). */
extern "C" void genieEntity_construct_base(genieEntity *genie, MagicianCostume *owner, u8 follows)
{
    NameSpace name, file;
    /* matching device: the genie stays in s0. */
    register genieEntity *self asm("s0") = genie;
    new (self) genieEntity(owner, name.get(), file.get());
    genie->appearAhead(follows);
    genie->landing = genie->where();
    (u8 &)genie->hasMusic = PlayerBody_hasMusic(owner->player, COSTUME_MAGICIAN);
}

extern "C" void genieEntity_construct(genieEntity *genie, MagicianCostume *owner, u8 follows)
{
    NameSpace name, file;
    register genieEntity *self asm("s0") = genie;
    new (self) genieEntity(owner, name.get(), file.get());
    genie->appearAhead(follows);
    genie->landing = Vector_withHeight(genie->mover.position.flat.value, genie->mover.position.height.value);
    (u8 &)genie->hasMusic = PlayerBody_hasMusic(owner->player, COSTUME_MAGICIAN);
}

MotionPlayer *genieEntity::getMotionLayer()
{
    return MotionPlayer_clearQueue(layersOf(model));
}

/* `repeats`: how often it plays, 0: without an end. If the motion plays already only its speed changes. The name is the end of the
 * name of the file ("pl_b_mgc_djinn_" + name). */
void genieEntity::playMotion(const char *name, s32 blendFrames, s32 repeats, f32 rate)
{
    simd::Octaword file = layersOf(model)->current->clip.name;
    if (!playerFile_hasPart(&file, 15, name)) {
        const char *whole = (const char *)playerFile_setPart(&file, 15, name, 1);
        PlainMotionClip motion;
        playerMotion_makeWhole(&motion, whole);
        MotionPlayer *started = MotionPlayer_queueMotion(getMotionLayer(), &motion, blendFrames, rate);
        if (repeats > 0)
            started->newest->tracks[0].once = repeats;
    } else {
        layersOf(model)->current->speed = rate;
    }
}

/* The genie comes. `atOnce`: beside the player, without a show. Else it jumps out of `from` to `to`, turns and grows for 0.6
 * seconds. In the first 30.5 frames it cannot hit. */
void genieEntity::appear(u8 atOnce, u128 from, u128 to, f32 height)
{
    PlainMotionClip waiting, first;
    PlainMotionPart part;
    PlainMotionClip second, tail;
    from = asPosition(from);
    to = asPosition(to);
    PlayerBody *player = magician->player;
    u128 direction;
    link.danceSeconds = -1.0f;
    if (atOnce) {
        mode = GENIE_FLOATS;
        playerMotion_makeWhole(&waiting, "pl_b_mgc_djinn_std");
        MotionPlayer_queueMotion(getMotionLayer(), &waiting, 0, 1.0f);
        direction = player->mover.facing;
        Vector here = asVector(placeOf(player));
        u128 point = bits(add(here, scale((Vector)direction, 25.0f)));
        u128 flat = Vector_withHeight(point, 0.0f);
        HOLD_TWEEN(mover.position.flat, flat);
        f32 up = getY(point);
        HOLD_TWEEN(mover.position.height, up);
        (u128 &)position = point;
    } else {
        mode = GENIE_APPEARS;
        Mover *moved = &mover;
        Vector ahead = (Vector)getCameraDirection();
        Vector zero = subtract(vf0, vf0);
        direction = bits(subtract(zero, ahead));
        MotionPart_constructFromFrame(&part, -1.0f, 25.0f);
        playerMotion_make(&first, "pl_b_mgc_djinn_app", &part);
        playerMotion_makeWhole(&second, "pl_b_mgc_djinn_app2");
        MotionPlayer *motions = MotionPlayer_queueMotion(getMotionLayer(), &first, 0, 1.0f);
        motions->newest->tracks[0].once = 1;
        motions = MotionPlayer_queueMotion(motions, &second, 3, 1.0f);
        motions->newest->tracks[0].once = 1;
        mover.scale.flat.value = makeVec(0.1f, 0.0f, 0.1f, 0.0f);
        VectorTween_start(&mover.scale.flat, makeVec(1.0f, 1.0f, 1.0f, 0.0f), easeOut, 0.5f);
        RUN_TRACK(mover.scale.height, 0.2f, 1.0f, 0.6f, easeInOutEarly);
        mover.turn.way = ANGLE_AS_GIVEN;
        RUN_TRACK(mover.turn, 360.0f * DEGREE, 0.0f, 0.7f, easeInOutEarly);
        u128 flat = Vector_withHeight(from, 0.0f);
        HOLD_TWEEN(mover.position.flat, flat);
        f32 up = simd_getY(from);
        HOLD_TWEEN(mover.position.height, up);
        (u128 &)position = from;
        PointTween_throwTo(moved, Vector_withHeight(mover.position.flat.value, mover.position.height.value), to, 0.6f, height);
        showAppearing();
    }
    playerMotion_makeWhole(&tail, "pl_b_mgc_djinn_nyoro");
    MotionPlayer_queueMotion(MotionPlayer_clearQueue(layersOf(model) + 1), &tail, 0, 1.0f);
    Heading_set(&mover.facing, direction);
    idle = 0.0f;
    visible = true;
    updatesToSerial = updatesOf(30.499998f);
}

extern const Name32 APPEAR_SOUND = {"COM3_MJ_Appear"};

/* A flash, a cloud, a sound; the picture shakes. */
void genieEntity::showAppearing()
{
    void *colors = model->model->colors;
    boss_ColorFlash_start(colors, colorFlash_getWhiteKeys(), 1.0f, 1.0f);
    screenDarkness_start(1.0f, 0.3f);
    EffectNumber effect;
    simd::Octaword name = Octaword_fromText("fx_pl_mgc_genie_appear");
    Vector point = (Vector)Vector_withHeight(mover.position.flat.value, mover.position.height.value);
    startEffectSized(&effect, &name, bits(add(point, (Vector)makeVec(0.0f, 6.0f, 0.0f, 0.0f))), makeVec(1.5f, 1.5f, 1.5f, 0.0f));
    name = APPEAR_SOUND.name;
    sound_play(&name);
    cameras_shake(0.4f, 2.0f, 0.8f, 0.0f);
}

extern const Name32 LEAVE_SOUND = {"COM3_MJ_Lost"};

/* It shrinks within 0.6 seconds and turns twice. It comes back after `seconds`. */
void genieEntity::leave(f32 seconds)
{
    if (mode == GENIE_LEAVES)
        return;
    mode = GENIE_LEAVES;
    returnTime = seconds;
    f32 none = 0.0f, one = 1.0f, time = 0.6f;
    playMotion("app", 6, 1, one);
    VectorTween_start(&mover.scale.flat, makeVec(none, none, none, none), easeIn, time);
    f32 turnTime = 0.5f;
    mover.scale.height.start = mover.scale.height.value;
    mover.scale.height.time = none;
    mover.turn.time = none;
    mover.scale.height.end = 1.5f;
    mover.scale.height.curve = easeIn;
    mover.scale.height.time = lesser(none, time);
    mover.turn.end = 720.0f * DEGREE;
    mover.turn.duration = turnTime;
    mover.turn.curve = easeIn;
    mover.scale.height.duration = time;
    mover.turn.value = none;
    mover.turn.start = none;
    void *colors = model->model->colors;
    mover.turn.time = lesser(none, turnTime);
    boss_ColorFlash_start(colors, colorFlash_getWhiteKeys(), one, 3.0f);
    if (!magician->player->stageCleared) {
        simd::Octaword sound = LEAVE_SOUND.name;
        sound_play(&sound);
    }
}

void genieEntity::remove()
{
    EffectHandle_remove((EffectHandle *)&danceEffect);
    EffectHandle_remove((EffectHandle *)&unknown_3DC);
    if (model) {
        delete model;
        model = 0;
    }
    HitList_deleteOfAttacker(D_00697CF8, this);
    Entity_kill(this);
}

extern const Name16 TARGET_POINT = {"target0"};

bool genieEntity::getMatrix(u128 point, Matrix *out)
{
    if (sameNameAsWord(point, TARGET_POINT.name)) {
        *out = target;
        return true;
    }
    return false;
}

/* The length of a vector. matching device: the t7 clobber keeps the addresses of the constants out of t7 in the whole function. */
static inline f32 lengthApart(Vector v)
{
    Vector sum = dotVec(v, v);
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(sum) : "t7");
    return __builtin_sqrtf(x);
}

/* A sum with four numbers. matching device: the upper half has its own register, which the result takes over. */
static inline u128 addApart(Vector v, f32 x, f32 y, f32 z, f32 w)
{
    Vector low, high, all;
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=&r"(high) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=&r"(all) : "0"(high), "r"(low));
    return bits(__builtin_mips5900_vadd(15, v, all, v));
}

/* Asks for other music. */
static inline void requestMusic(PlayerBody *player, s32 music)
{
    player->musicRequest = music;
    PlayerBody_updateMusic(player);
}

/* Puts the model where the genie is; it is not drawn when the camera is nearer than 15 units. The music of the dance runs as long as
 * the genie dances and stops while the game does (no update since the last call). */
void genieEntity::preDraw()
{
    MatrixRows back;
    Mover *moved = &mover;
    u64 shown = visible;
    GadgetModel *drawn = model->model;
    Vector eye = (Vector)cameras_getEye();
    Vector head = add((Vector)placeOfGenie(this), (Vector)makeVec(0.0f, 14.0f, 0.0f, 0.0f));
    if (lengthApart(subtract(eye, head)) < 15.0f)
        shown = false;
    ((void (*)(GadgetModel *, u64))(void (*)(GadgetModel *, bool))ModelNode_setShown)(drawn, shown);
    Mover_makeMatrix(moved, 0);
    ModelNode_setMatrix(drawn, (const Matrix *)&mover.matrix);
    SceneLayer *layer = SceneManager_getFirst(getSceneManager());
    u64 inView = (layer->views & drawn->object->views) != 0;
    drawn->shadowSize = (shown & inView) ? 8.0f : 0.0f;
    drawn->shadowDepth = 100.0f;
    ModelNode_getWorldJoint((Matrix *)&back, drawn, ModelNode_findJoint(drawn, "jnt_spin2"));
    (MatrixRows &)target = back;
    ModelNode_preDraw(drawn);
    place = placeOfGenie(this);
    PlayerBody *player = magician->player;
    if (mode == GENIE_DANCES) {
        if (hasMusic) {
            if (musicStep == 0) {
                requestMusic(player, 6);
                musicStep = 1;
            }
            if (musicStep == 1 && !updated) {
                requestMusic(player, 7);
                musicStep = 2;
            }
            if (musicStep == 2 && updated) {
                requestMusic(player, 8);
                musicStep = 1;
            }
        }
    } else if (mode != GENIE_POSES && hasMusic && musicStep) {
        requestMusic(player, 5);
        musicStep = 0;
    }
    Vector here = asVector(where());
    Vector way = asVector(withY(mover.velocity.flat.value, mover.velocity.height.value));
    Vector middle = add(here, way);
    collision_addSphere(4, addApart(middle, 0.0f, 16.0f, 0.0f, 0.0f), 13.0f, this, 0);
    updated = false;
    body.center = (const u128 &)target.row[3];
    body.radius = 15.0f;
}

/* In water or lava the genie goes away for half a second. Else it touches what is within 10 units of its head, and takes the entrance
 * at which it stands. */
void genieEntity::interact()
{
    if (mode != GENIE_APPEARS && mode != GENIE_LEAVES) {
        Vector chest = add((Vector)placeOfGenie(this), (Vector)makeVec(0.0f, 10.0f, 0.0f, 0.0f));
        Volume *volume = attrVolumes_find((u128)chest);
        if (volume && volume->kind < 5) {
            leave(0.5f);
            return;
        }
    }
    FoundShapes found;
    u128 head = bits(add((Vector)placeOfGenie(this), (Vector)makeVec(0.0f, 17.0f, 0.0f, 0.0f)));
    FoundObjects_constructInSphere(&found, head, 10.0f, 0, 1);
    for (s32 i = 0; i < found.count; ++i) {
        /* matching device: the offset is added before the base of the list. */
        FoundShape *shape = (FoundShape *)(i * sizeof(FoundShape) + (u32)found.items);
        shape->entity->onTouch(this, 0, shape->shape, head);
    }
    playerDebug_addSphere(2, head, 10.0f, 0);
    if (MajinPipe_takeInhale(&pipe, &warp))
        startWarp();
    EntityHitList_destruct(&found);
}

/* Moves the genie on: it leans to where the stick points, keeps 12 units away from the player and floats up steps. */
void genieEntity::update()
{
    PlayerBody *player = magician->player;
    updatesToDance--;
    updated = true;
    u128 there = placeOf(player);
    if (squashUpdates <= 0) {
        u128 stick = PlayerBody_getRightDirection(player);
        f32 ahead = dot((Vector)stick, (Vector)mover.facing);
        f32 aside = getX((Vector)stick);
        TURN_TRACK(mover.lean, aside * (20.0f * DEGREE), 0.7f, easeLinear);
        TURN_TRACK(mover.tilt, ahead * (20.0f * DEGREE), 0.5f, easeLinear);
        mover.pivot = makeVec(0.0f, 10.0f, -mover.tilt.value, 0.0f);
    }
    if (--squashUpdates == 0)
        Heading_stop(&mover.facing);
    if (squashUpdates <= 0) {
        Vector below = add((Vector)there, (Vector)makeVec(0.0f, -5.0f, 0.0f, 0.0f));
        if (PointTween_keepAway(&mover, (u128)below, 12.0f))
            PlayerBody_slowDown(magician->player, 0.8f);
    }
    if (hitStop > 0) {
        Mover_shake(&mover);
        if (--hitStop != 0)
            return;
    }
    ModelNode_update(model->model);
    Mover_update(&mover);
    MotionPlayer *motions = layersOf(model);
    if (mode == GENIE_LEAVES) {
        visible = !(mover.scale.height.duration <= mover.scale.height.time);
        if (MotionPlayer_isOver(motions)) {
            u128 nothing = withY((u128)0, 0.0f);
            HOLD_TWEEN(mover.scale.flat, nothing);
            f32 up = simd_getY(0);
            HOLD_TWEEN(mover.scale.height, up);
            if (returnTime >= 0.0f) {
                returnTime -= game_pictureTime;
                if (returnTime <= 0.0f)
                    appearAhead(false);
            }
        }
        return;
    }
    if (mode == GENIE_APPEARS) {
        if (MotionPlayer_isOver(motions) || (steered && age >= 0.35f))
            mode = GENIE_FLOATS;
    } else if (mode == GENIE_JUMPS_AWAY || mode == GENIE_IS_AWAY) {
        updateWarp();
    } else if (isDancing()) {
        updateDance();
    } else if (mode == GENIE_IS_HIT) {
        if (--hurtUpdates == 0)
            mode = GENIE_FLOATS;
    } else {
        f32 quiet = idle;
        link.danceSeconds = -1.0f;
        if (quiet >= 5.0f && !player->stageCleared)
            playMotion("cmd", 16, 0, 1.0f);
        else if (quiet > 0.0f)
            playMotion("std", 16, 0, 1.0f);
        idle += game_pictureTime;
    }
    fall();
    s32 atWall = false;
    if (!pulled || PlayerBody_getRightLength(player) != 0.0f)
        atWall = collide();
    if (player->air == AIR_NONE && player->action != ACTION_PULL_UP && player->action != ACTION_PUSH
        && player->action != ACTION_HANG) {
        u128 goal = placeOf(player);
        u128 here = placeOfGenie(this);
        Vector way = subtract((Vector)goal, (Vector)here);
        f32 rise = getY((u128)way);
        if (__builtin_fabsf(rise) > 50.0f)
            Mover_steerTo(&mover, player->ground.origin, 0.6f, 3.0f);
        if (rise > 4.0f && atWall) {
            f32 speed = mover.velocity.height.value * 0.7f + 0.8f;
            HOLD_TWEEN(mover.velocity.height, speed);
        }
    }
    if (player->controlled) {
        VectorTween_start(&mover.velocity.flat, 0, easeLinear, 0.0f);
        if (!(player->stageFlags & 0x40)) {
            playMotion("std", 16, 0, 1.0f);
            mode = GENIE_FLOATS;
        }
    }
    if (Tween_getPart(&mover.position.height, mover.position.height.time) == 1.0f) {
        u128 step = withY(mover.velocity.flat.value, mover.velocity.height.value);
        mover.position.flat.value = bits(add((Vector)mover.position.flat.value, asVector(withY(step, 0.0f))));
        u128 flat = Vector_withHeight(mover.position.flat.value, 0.0f);
        HOLD_TWEEN(mover.position.flat, flat);
        f32 up = mover.position.height.value + simd_getY(step);
        HOLD_TWEEN(mover.position.height, up);
    }
    keepNear();
    if (!isDancing() && EffectHandle_isAlive((EffectHandle *)&danceEffect)) {
        EffectHandle_remove((EffectHandle *)&danceEffect);
        screenDarkness_start(0.01f, 0.0f);
    }
    age += game_pictureTime;
}

/* A boss gets another damage. */
s32 GenieHit::accepts(Entity *target)
{
    if (target->kind == ENTITY_BOSS)
        power = costumeRow()->damageSpecial[1];
    return true;
}

/* How fast keepNear pulls the genie back to the player, and the angle (40 degrees) by which it leans meanwhile. */
extern const f32 PULL_SECONDS = 0.2f;
extern const f32 PULL_BRAKE = 0.9f;
extern const f32 PULL_LEAN = 40.0f * DEGREE;

/* The right stick moves the genie, up to 80 units per second. All 8.5 frames it can hit the same enemy again. Near the player each of
 * its hits shakes the picture sometimes. */
void genieEntity::steer()
{
    if (mode != GENIE_FLOATS && mode != GENIE_DANCES) {
        VectorTween_start(&mover.velocity.flat, 0, easeLinear, 0.5f);
        return;
    }
    PlayerBody *player = magician->player;
#ifdef VERSION_SCPS_15096
    if (steered && PlayerBody_hasInput(player, INPUT_AIM)) {
#else
    if (steered && PlayerBody_hasInput(player, INPUT_AIM) && player->action != 26 && player->action != 37
        && player->action != 27 && player->action != 38 && player->action != 28 && player->action != ACTION_RIDE
        && (void *)cameras_getCurrent() != (void *)scopeCamera_find()) {
#endif
        f32 pushed = PlayerBody_getRightLength(player);
        idle = 0.0f;
        u128 direction = PlayerBody_getRightDirection(player);
        f32 gain = 0.15f;
        f32 amount = pushed * gain;
        /* matching device: keep the gain and the length apart until the product is ready. */
        asm("" : "+f"(pushed) : "f"(gain));
        Vector factor = __builtin_mips5900_vpromotef(amount);
        Vector step = __builtin_mips5900_vmulbc(15, (Vector)direction, factor, 1, factor);
        asm("" : "+j"(step) : "f"(pushed));
        VectorTween_push(&mover.velocity.flat, (u128)step, game_pictureTime * 80.0f);
        Heading_turnTo(&mover.facing, direction, 360.0f * DEGREE);
        if (!isDancing() && !unknown_3CA)
            playMotion("atk", 6, 0, 1.0f);
        f32 rate = pulled ? 2.0f : 1.0f;
        layersOf(model)->current->speed = rate;
        if (mode == GENIE_FLOATS) {
            /* matching device: zero is tested for itself, which keeps both branches. */
            if (--updatesToSerial == 0 || updatesToSerial <= 0) {
                /* matching device: the next number stays in the register of the loaded one. */
                register s64 number asm("t7") = D_006A2F28;
                asm("" : "+r"(number));
                s64 mine = number;
                number++;
                D_006A2F28 = number;
                serial = mine;
                updatesToSerial = updatesOf(8.499998f);
                hitAround();
            }
        }
        u128 there = placeOf(player);
        asm("" : "+r"(there));
        f32 none = 0.0f;
        f32 height = mover.position.height.value;
        u128 here = Vector_withHeight(mover.position.flat.value, height);
        /* matching device: the zero stays in its register during the call. */
        asm("" : "+f"(none));
        Vector way = __builtin_mips5900_vsub(15, (Vector)there, (Vector)here, (Vector)here);
        f32 distance = length(asVector(withY((u128)way, none)));
        asm("" : "+f"(none) : "f"(distance));
        if (distance < 40.0f && Random_int(&gameRandom, 0, 10) == 1) {
            f32 zero = none;
            f32 farther = greater(distance - 10.0f, none);
            f32 nearness = 40.0f - farther;
            none = nearness * -0.009999999f;
            cameras_shake(none, 1.5f, 0.85f, zero);
            asm volatile("" : : "f"(none));
        }
        steerUpdates = updatesOf(12.499998f);
        return;
    }
    if (--steerUpdates == 0)
        steered = false;
    VectorTween_start(&mover.velocity.flat, 0, easeLinear, 0.5f);
}

/* The player begins to shake the maracas (`on`), or stops. */
void genieEntity::prepareDance(u8 on)
{
    if (on) {
        mode = GENIE_WAITS_TO_DANCE;
        playMotion("std", 6, 0, 2.5f);
    } else {
        mode = GENIE_FLOATS;
        playMotion("std", 10, 0, 1.0f);
    }
}

/* Each song has its own dance. */
void genieEntity::startDance()
{
    /* matching device: the four bytes of an effect are copied as one piece. */
    struct Whole { s32 number; } __attribute__((packed));
    Whole effect;
    simd::Octaword name;
    s32 now = mode;
    if (now == GENIE_WAITS_TO_DANCE) {
        const char *dance = "dnc4";
        mode = GENIE_DANCES;
        if (D_006499C0 != 2 && D_006499C0 != now) {
            if (D_006499C0 == 1)
                dance = "dnc3";
            else
                dance = "dnc1";
        }
        EffectHandle *mine = (EffectHandle *)&danceEffect;
        playMotion(dance, 6, 0, 1.2999998f);
        new (&name) simd::Octaword(Octaword_fromText("fx_pl_mgc_genie_dance"));
        effects_playAt((EffectNumber *)&effect, &name, Vector_withHeight(mover.position.flat.value, mover.position.height.value));
        *(Whole *)mine = effect;
        EffectAnchor *anchor = EffectHandle_following(mine);
        anchor->unknown_04 = 0;
        anchor->frames = -1;
        EffectHandle_following(mine)->position = &place;
        screenGhost_start(10.0f, 0.2f);
        link.danceSeconds = 0.0f;
    }
}

extern const Name32 WAVE_SOUND = {"COM3_HR_Dush_Jump1"};

/* The dance lasts 10 seconds; with music it goes by the clock of the music. */
void genieEntity::updateDance()
{
    idle = 0.0f;
    if (mode == GENIE_WAITS_TO_DANCE) {
        link.danceSeconds = -1.0f;
        PlayerBody *player = magician->player;
        u128 goal = placeOf(player);
        u128 here = placeOfGenie(this);
        Vector way = subtract((Vector)goal, (Vector)here);
        Vector direction = normalize((Vector)withY((u128)way, 0.0f));
        Heading_turnTo(&mover.facing, (u128)direction, 480.0f * DEGREE);
    } else if (mode == GENIE_DANCES) {
#ifdef VERSION_SCPS_15096
        if (hasMusic && !preference_disable_bgm)
#else
        if (hasMusic && !preference_disable_bgm && !playDemo_isRunning())
#endif
            link.danceSeconds = music_getGenieDanceTime() <? 10.0f;
        else
            link.danceSeconds = link.danceSeconds + game_pictureTime;
        if (link.danceSeconds >= 10.0f)
            endDance();
    } else if (mode == GENIE_POSES) {
        VectorTween_start(&mover.velocity.flat, 0, easeLinear, 0.1f);
        if (--updatesToWave == 0) {
            EffectNumber effect;
            {
                simd::Octaword name = Octaword_fromText("fx_pl_mgc_genie_dance_wave");
                effects_playAt(&effect, &name, placeOfGenie(this));
            }
            {
                simd::Octaword sound = WAVE_SOUND.name;
                sound_play(&sound);
            }
            cameras_shake(0.4f, 3.0f, 1.5f, 0.0f);
        }
        if (--updatesLeft == 0)
            prepareDance(false);
    }
}

/* The last pose: 60.5 frames, with a wave after 18.5. */
void genieEntity::endDance()
{
    mode = GENIE_POSES;
    updatesLeft = updatesOf(60.499996f);
    updatesToWave = updatesOf(18.499998f);
    link.danceSeconds = 10.0f;
    u32 song = D_006499C0;
    playMotion(song == 2 || song == 3 ? "app2" : "pose", 6, 1, 1.0f);
    screenDarkness_start(1.0f, 0.4f);
    screenGhost_start(0.5f, 0.4f);
    cameraPunch_start(0.2f, 2.0f, -3.0f);
}

extern const Name32 ENTER_SOUND = {"COM3_MJ_Lost"};

/* It jumps into the entrance within 0.4 seconds and becomes thin. */
void genieEntity::startWarp()
{
    struct {
        PlainMotionClip motion;
        u128 part;
        simd::Octaword sound;
    } made;
    Mover *moved = &mover;
    s32 now = mode;
    if (now == GENIE_FLOATS) {
        mode = GENIE_JUMPS_AWAY;
        f32 seconds = 0.4f;
        MotionPart_constructFromFrame((PlainMotionPart *)&made.part, -1.0f, 25.0f);
        playerMotion_make(&made.motion, "pl_b_mgc_djinn_app", (PlainMotionPart *)&made.part);
        MotionPlayer_queueMotion(getMotionLayer(), &made.motion, 5, 1.0f)->newest->tracks[0].once = now;
        __builtin_memcpy(&made.sound, &ENTER_SOUND, sizeof(made.sound));
        sound_play(&made.sound);
        u128 goal = warp.entrance;
        Vector here = (Vector)placeOfGenie(this);
        Vector way = __builtin_mips5900_vsub(15, (Vector)goal, here, here);
        u128 start = where();
        PointTween_throwTo(moved, start, goal, seconds, getY((u128)way) + 5.0f);
        u128 thin = makeVec(0.05f, 0.5f, 0.05f, 0.0f);
        VectorTween_start(&mover.scale.flat, thin, easeIn, seconds);
    }
}

void genieEntity::updateWarp()
{
    if (mode == GENIE_JUMPS_AWAY) {
        if (Tween_getPart(&mover.position.height, mover.position.height.time) >= 1.0f) {
            mode = GENIE_IS_AWAY;
            showAppearing();
            MajinPipe_sendWarpin(&pipe);
            visible = false;
        }
    } else if (mode == GENIE_IS_AWAY) {
        idle = 0.0f;
        if (MajinPipe_takeWarpout(&pipe)) {
            visible = true;
            appear(false, warp.exit, warp.exit, 3.0f);
        }
    }
}

extern const Name32 SQUASH_SOUND = {"COM3_MJ_Lost"};

/* 25 units in front of the camera's side of the player, or nearer if a wall is there. */
void genieEntity::appearAhead(u8 atOnce)
{
    PlayerBody *player = magician->player;
    Vector direction = (Vector)getCameraDirection();
    u128 here = placeOf(player);
    u128 goal = bits(add((Vector)here, scale(direction, 25.0f)));
    Vector up = (Vector)makeVec(0.0f, 6.0f, 0.0f, 0.0f);
    Vector from = add(add((Vector)here, up), scale(direction, 2.5f));
    Vector to = add((Vector)goal, up);
    LineHit wall;
    LineHit_constructThick(&wall, (u128)from, (u128)to, 0, 0, 0, 5.0f);
    if (wall.found) {
        goal = bits(subtract((Vector)wall.point, scale(direction, 10.0f)));
        goal = withY(goal, getY(here));
    }
    appear(atOnce, goal, goal, 2.0f);
}

void genieEntity::turnToPlayer(f32 speed)
{
    PlayerBody *player = magician->player;
    f32 height = mover.position.height.value;
    Vector goal = asVector(placeOf(player));
    Vector here = (Vector)Vector_withHeight(mover.position.flat.value, height);
    /* matching device: the difference takes the register of the place, and then s0. */
    asm("vsub.xyzw %0,%1,%0" : "+j"(here) : "j"(goal));
    register u128 way asm("s0") = (u128)here;
    asm("" : "+r"(way));
    Vector direction = normalizeInPlace((Vector)withY(way, 0.0f));
    /* matching device: the speed is handed over by reference, see valueOf. */
    Heading_turnTo(&mover.facing, (u128)direction, valueOf(speed));
}

/* Shortens the way of this update so that the genie stays 10 units away from walls. Returns whether there was one. */
s32 genieEntity::collide()
{
    u128 step = withY(mover.velocity.flat.value, mover.velocity.height.value);
    s32 atWall = Mover_collideWithWalls(&mover, &step, makeVecHighFirst(0.0f, 17.1f, 0.0f, 0.0f), 10.0f);
    u128 flat = withY(step, 0.0f);
    HOLD_TWEEN(mover.velocity.flat, flat);
    f32 up = simd_getY(step);
    HOLD_TWEEN(mover.velocity.height, up);
    return atWall;
}

/* What hits like fire: it drives the genie away (onHit). */
extern const Name16 FLAME = {"flame"};
extern const Name16 ENEMY_FLAME = {"enermy_flame"};
extern const Name16 BLAZE = {"blaze"};

/* The ground is looked for between 14 and 3.5 units above the place, with a sphere of 4 units. Without one the genie falls faster and
 * faster, up to 4 units per update. */
void genieEntity::fall()
{
    LineHit ground;
    f32 none = 0.0f;
    u128 here = where();
    Vector from = add((Vector)here, (Vector)makeVec(none, 14.0f, none, none));
    f32 limit = 4.0f;
    Vector to = add((Vector)here, (Vector)makeVec(none, 3.5f, none, none));
    LineHit_constructThick(&ground, (u128)from, (u128)to, 0, 0, 0, limit);
    if (ground.found) {
        if (mover.velocity.height.value <= none) {
            u128 point = asPosition(withY(here, getY(ground.point)));
            u128 flat = Vector_withHeight(point, none);
            /* matching device: the order of these lines. */
            mover.position.flat.value = flat;
            mover.position.flat.end = flat;
            mover.position.flat.start = flat;
            mover.position.flat.duration = none;
            mover.position.flat.time = none;
            f32 height = simd_getY(point);
            mover.position.height.value = height;
            mover.position.height.end = height;
            mover.position.height.duration = none;
            mover.position.height.time = none;
            (u128 &)position = point;
            mover.velocity.height.value = none;
            mover.velocity.height.end = none;
            mover.velocity.height.start = none;
            mover.velocity.height.duration = none;
            mover.position.height.start = height;
            landing = point;
            mover.velocity.height.time = none;
        }
    } else {
        f32 speed = ((mover.velocity.height.value + -0.1f) >? -4.0f) <? limit;
        mover.velocity.height.value = speed;
        mover.velocity.height.duration = none;
        mover.velocity.height.end = speed;
        mover.velocity.height.time = none;
        mover.velocity.height.start = speed;
    }
}

CostumeAction *MagicianCostume_create(PlayerBody *player)
{
    return new MagicianAction(player, new MagicianCostume(player));
}

genieEntity *getGenie() { return theGenie; }

/* Nothing that is known reads it. */
extern const f32 unknown_0070CA6C = 4.0f;
extern const Name16 GENIE = {"genie"};
extern const Name16 MAJIN_PIPE = {"MajinPipe"};
extern const Name16 ITEM_CATCHER = {"item_chatcher"};
extern const Name16 LIE_SWING = {"LieSwing"};
extern const Name16 JUMP_SWING = {"JumpSwing"};
