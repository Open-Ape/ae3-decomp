/*
 * The tables of a monkey (profile.h), its walk along a way, and its weapons: gun, stun gun, machine gun, grenades, stones,
 * missiles and banana skins. Each weapon is a process that aims, plays the motions of its row in monkeyweapon.exdb and creates
 * the shot when the motion reaches its mark.
 *
 * Thirteen functions of the original file still stand apart, each in a source of its own in src/m2c, src/cpp or src/vu0 that has the
 * name of the function: monkeyBody_runsFast, monkeyBody_isMoving and WalkProcess::update match only with an option of their
 * own, and in the others two or three instructions change places when they are written with the classes of this file:
 * matrix_fromPositionAndDirection, monkeyProcess_createBanana, the constructors of WalkProcess, ShootProcess and StoneProcess, MissileProcess::launch,
 * MachineGunProcess::fire, GrenadeProcess::throwIt and StoneProcess::throwIt.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/entity/parts.h"
#include "game/monkeys/monkey.h"
#include "game/monkeys/walk.h"
#include "game/monkeys/weapons.h"
#include "game/monkeys/world.h"

using namespace simd;

/* Lanes of a vector as numbers. */
typedef s32 VectorWords __attribute__((vector_size(16)));
typedef long long VectorHalves __attribute__((vector_size(16)));

/* The surface of water: whether there is water, and how high. */
struct WaterSurface {
    s32 isWater;
    f32 height;
};

namespace monkey {

extern "C" {
WaterSurface *attrVolumes_find(u128 place);

/* The tables: the class of each table, its loader, its search by name, and its rows by number. */
struct Table;
Table *configPool_findTable(const char *file, void *tableClass);
void *ExdbMonkeyProfile_getTypeName();
const Profile *ExdbMonkeyProfile_findRow(Table *table, const Octaword &name);
const Profile *ExdbMonkeyProfile_getRow(Table *table, s32 row);
void *ExdbMonkeyMotionConfig_getTypeName();
const MotionConfig *ExdbMonkeyMotionConfig_findRow(Table *table, const Octaword &name);
const MotionConfig *ExdbMonkeyMotionConfig_getRow(Table *table, s32 row);
void *ExdbMonkeyAttackConfig_getTypeName();
const AttackConfig *ExdbMonkeyAttackConfig_findRow(Table *table, const Octaword &name);
const AttackConfig *ExdbMonkeyAttackConfig_getRow(Table *table, s32 row);
void *ExdbMonkeyEventConfig_getTypeName();
const EventConfig *ExdbMonkeyEventConfig_findRow(Table *table, const Octaword &name);
const EventConfig *ExdbMonkeyEventConfig_getRow(Table *table, s32 row);
void *ExdbMonkeyGuardConfig_getTypeName();
const GuardConfig *ExdbMonkeyGuardConfig_findRow(Table *table, const Octaword &name);
const GuardConfig *ExdbMonkeyGuardConfig_getRow(Table *table, s32 row);
void *ExdbMonkeyJumpConfig_getTypeName();
const JumpConfig *ExdbMonkeyJumpConfig_findRow(Table *table, const Octaword &name);
const JumpConfig *ExdbMonkeyJumpConfig_getRow(Table *table, s32 row);
void *ExdbMonkeyWeaponConfig_getTypeName();
const WeaponConfig *ExdbMonkeyWeaponConfig_findRow(Table *table, const Octaword &name);
const WeaponConfig *ExdbMonkeyWeaponConfig_getRow(Table *table, s32 row);

Process *monkeyProcess_createWalk(Body *body, Route *route, u8 runs)
{
    return new WalkProcess(body, route, runs);
}

Process *monkeyProcess_createWalkTo(Body *body, Route *route, Vector goal, u8 runs)
{
    return new WalkProcess(body, route, goal, runs);
}

/* Not while the player dies. The action 15 is ACTION_DIE of game/player/player_body.h. */
s32 player_isAlive()
{
    static const KeyText name = {"player"};
    PlayerPart *part = (PlayerPart *)getPlayer()->query(name);
    return part->action() != 15;
}

/* On land, and the genie of the dancer is near (senses.cpp). */
s32 monkeyBody_seesDance(Body *body)
{
    s32 result = 0;
    if (body->place == PLACE_LAND)
        result = senses_seesDance(body->senses);
    return result;
}

s32 monkeyBody_seesFriend(Body *body)
{
    s32 result = 0;
    if (body->place == PLACE_LAND)
        result = senses_seesFriend(body->senses);
    return result;
}

s32 monkey_isWater(u128 place)
{
    WaterSurface *surface = attrVolumes_find(place);
    s32 result = 0;
    if (surface)
        result = surface->isWater == 1;
    return result;
}

/* The height of the water at a place, or the height of the place itself. */
f32 monkey_getWaterHeight(u128 place)
{
    WaterSurface *surface = attrVolumes_find(place);
    return surface ? surface->height : getY(place);
}

const Profile *monkeyProfile_find(const Octaword &name)
{
    Table *table = configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName());
    Octaword key = name;
    const Profile *row = ExdbMonkeyProfile_findRow(table, key);
    if (row)
        return row;
    return ExdbMonkeyProfile_getRow(table, 0);
}

const MotionConfig *monkeyMotion_find(const Octaword &name)
{
    Table *table = configPool_findTable("monkeymotion.exdb", ExdbMonkeyMotionConfig_getTypeName());
    Octaword key = name;
    const MotionConfig *row = ExdbMonkeyMotionConfig_findRow(table, key);
    if (row)
        return row;
    return ExdbMonkeyMotionConfig_getRow(table, 0);
}

const AttackConfig *monkeyAttack_find(const Octaword &name)
{
    Table *table = configPool_findTable("monkeyattack.exdb", ExdbMonkeyAttackConfig_getTypeName());
    Octaword key = name;
    const AttackConfig *row = ExdbMonkeyAttackConfig_findRow(table, key);
    if (row)
        return row;
    return ExdbMonkeyAttackConfig_getRow(table, 0);
}

const EventConfig *monkeyEvent_find(const Octaword &name)
{
    Table *table = configPool_findTable("monkeyevent.exdb", ExdbMonkeyEventConfig_getTypeName());
    Octaword key = name;
    const EventConfig *row = ExdbMonkeyEventConfig_findRow(table, key);
    if (row)
        return row;
    return ExdbMonkeyEventConfig_getRow(table, 0);
}

const GuardConfig *monkeyGuard_find(const Octaword &name)
{
    Table *table = configPool_findTable("monkeyguard.exdb", ExdbMonkeyGuardConfig_getTypeName());
    Octaword key = name;
    const GuardConfig *row = ExdbMonkeyGuardConfig_findRow(table, key);
    if (row)
        return row;
    return ExdbMonkeyGuardConfig_getRow(table, 0);
}

const JumpConfig *monkeyJump_find(const Octaword &name)
{
    Table *table = configPool_findTable("monkeyjump.exdb", ExdbMonkeyJumpConfig_getTypeName());
    Octaword key = name;
    const JumpConfig *row = ExdbMonkeyJumpConfig_findRow(table, key);
    if (row)
        return row;
    return ExdbMonkeyJumpConfig_getRow(table, 0);
}

const WeaponConfig *monkeyWeapon_find(const Octaword &name)
{
    Table *table = configPool_findTable("monkeyweapon.exdb", ExdbMonkeyWeaponConfig_getTypeName());
    Octaword key = name;
    const WeaponConfig *row = ExdbMonkeyWeaponConfig_findRow(table, key);
    if (row)
        return row;
    return ExdbMonkeyWeaponConfig_getRow(table, 0);
}

/* How fast it moves, in units per second: swim_vel in water, walk_vel, or when it runs the present speed plus run_accel until
 * run_vel is reached. */
f32 monkeyBody_getSpeed(Body *body, bool runs)
{
    const Profile *profile = body->profile;
    if (body->place == PLACE_WATER)
        return profile->swim_vel;
    if (runs) {
        Vector v = body->velocity;
        f32 speed = __builtin_sqrtf(getX(dot(v, v))) + profile->run_accel;
        return speed <? profile->run_vel;
    }
    return profile->walk_vel;
}

/* The motion for that. */
const Octaword *monkeyBody_getMoveMotion(Body *body, bool runs)
{
    const MotionConfig *motions = body->motions;
    if (body->place == PLACE_WATER)
        return &motions->swim_anim;
    if (runs) {
        if (body->gadget)
            return &motions->run_mecha_anim;
        return &motions->run_anim;
    }
    return &motions->walk_anim;
}

/* The direction, turned to any side by a random angle of at most angle radians. */
u128 monkey_scatter(u128 direction, f32 angle)
{
    Matrix work[4];
    Vector random = randomDirectionInSpace();
    Vector v = (Vector)direction;
    /* matching device: the register of the original. */
    register Vector axis asm("vf1") = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(v, random), random, v);
    register Vector square asm("vf3") = __builtin_mips5900_vmul(15, axis, axis, axis);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1));
    Vector normal = __builtin_mips5900_vmulf(15, axis, inverse, axis);
    f32 half = randomNumber(0.0f, angle);
    Matrix_construct(&work[1]);
    half *= 0.5f;
    normal = __builtin_mips5900_vmulf(15, normal, fastSin(half), normal);
    s128 quaternion = simd_withW((s128)normal, fastCos(half));
    Matrix_construct(&work[3]);
    Matrix *turn = Matrix_fromQuaternion(&work[3], (Vector)quaternion);
    register Vector input asm("vf3") = v;
    Vector a = (Vector)(work[2].row[0] = turn->row[0]);
    Vector b = (Vector)(work[2].row[1] = turn->row[1]);
    Vector c = (Vector)turn->row[2];
    Vector t = __builtin_mips5900_vmulbc(15, a, input, 1, a);
    t = __builtin_mips5900_vmaddbc(15, t, b, input, 2, t);
    return (u128)__builtin_mips5900_vmaddbc(15, t, c, input, 4, t);
}

/* By reference, so that the call does not end the calling function with a jump. */
static inline void suspect(Senses *senses, const u128 &place) { senses_suspect(senses, place); }

/* A hit from somewhere: a monkey that has not noticed the player yet looks to where the hit came from. */
void monkeyBody_noticeHit(Body *body, const Hit *hit)
{
    Senses *senses = body->senses;
    if (!senses_getAlarm(senses) && !senses_isSuspicious(senses)) {
        Model *model = body->model;
        u128 direction = *(const u128 *)&hit->direction;
        Vector from = sameNameAsm2(direction, 0) ? model->direction : normalize((Vector)direction);
        Vector place = sub(model->position, scale(from, 50.0f));
        suspect(senses, (const u128 &)place);
    }
}

static inline void playSound(const Octaword &sound, u128 position)
{
    Octaword name = sound;
    sound_playAt(&name, position, 64, 64, 0, 0, 0, 1.0f);
}

/* The sounds of a monkey that is hit. */
void monkey_playHurtSounds(u128 position)
{
    static const NameText siren = {"COM2_Saru_Damage_Siren"}, voice = {"SaruV0003"};
    playSound(siren, position);
    playSound(voice, position);
}

/* An exclamation mark above the head: it has seen the player. In the stages of Mesal Gear it is a different one. */
void monkeyBody_showExclamation(Body *body)
{
    if (stage_isSnakeGame()) {
        Matrix lamp = Puppet_markMatrixByName(body->model, NAME("mark_lamp"));
        attentionMark_showExclamation(&lamp, &body->entity->name);
        sound_playAt(&(const Octaword &)NAME("SaruV0001"), lamp.row[3], 64, 64, 0, 0, 0, 1.0f);
    } else {
        monkeyBody_showEmotionWithSound(body, NAME("fx_ape_emotion_exclamation"), NAME("SaruV0001"));
    }
}

/* A question mark: it has heard something or lost sight of the player. */
void monkeyBody_showQuestion(Body *body)
{
    if (stage_isSnakeGame()) {
        Matrix lamp = Puppet_markMatrixByName(body->model, NAME("mark_lamp"));
        attentionMark_showQuestion(&lamp, &body->entity->name);
        sound_playAt(&(const Octaword &)NAME("SaruV0005"), lamp.row[3], 64, 64, 0, 0, 0, 1.0f);
    } else {
        monkeyBody_showEmotionWithSound(body, NAME("fx_ape_emotion_question"), NAME("SaruV0005"));
    }
}

/* What a GeneratorEntity gets when it is made, as far as it is set here. */
struct GeneratorSettings {
    u8 pad00[0x20];
    Octaword third;                 /* 0x20 */
    Octaword kind;                  /* 0x40: "Monkey": what it generates */
    u8 pad60[0x90 - 0x60];
    bool enabled;                   /* 0x90 */
    u8 pad91[0xA0 - 0x91];
    Octaword first, second;         /* 0xA0 */
    u8 padE0[0x170 - 0xE0];
    Octaword kindAgain;             /* 0x170 */
};

/* A generator of monkeys; it copies the three names into its settings. */
void monkey_createGenerator(const Octaword &first, const Octaword &second, const Octaword &third)
{
    static const NameText kind = {"Monkey"};
    GeneratorSettings settings;
    GeneratorEntitySettings_construct(&settings);
    settings.kindAgain = kind;
    settings.kind = kind;
    settings.first = first;
    settings.second = second;
    settings.third = third;
    settings.enabled = true;
    GeneratorEntity_create(&settings);
}

/* 1 if two names are the same; keeps a copy of the second one. */
static inline u8 sameWithCopy(const Octaword &name, const Octaword &other, volatile Octaword &copy)
{
    u8 result = 0;
    u128 lo = other.lo;
    u128 hi = other.hi;
    Words equal = __builtin_mips5900_pceqw((Words)name.lo, (Words)lo);
    Halfwords packed;
    /* matching device: these two keep the copy behind the comparison. */
    asm("" : "+r"(lo) : "r"(equal));
    copy.lo = lo;
    packed = __builtin_mips5900_ppach((Halfwords)(u128)0, (Halfwords)equal);
    asm("" : "+r"(hi) : "r"(packed));
    copy.hi = hi;
    if (allEqual(packed)) {
        equal = __builtin_mips5900_pceqw((Words)name.hi, (Words)hi);
        packed = __builtin_mips5900_ppach((Halfwords)(u128)0, (Halfwords)equal);
        result = allEqual(packed) != 0;
    }
    return result;
}

/* The point of the model from which it shoots is on something in its hand. Then it aims with arm and neck. */
s32 monkeyWeapon_isInHand(const Octaword &mark)
{
    static const NameText muzzle = {"mark_muzzle"}, hand = {"mark_rhand"}, machineGun = {"mark_mgun"};
    volatile Octaword keys[3];
    s32 found = 0;
    if (sameWithCopy(mark, muzzle, keys[0]) || sameWithCopy(mark, hand, keys[1]) || sameWithCopy(mark, machineGun, keys[2]))
        found = 1;
    return found;
}

/* The monkey is near enough to be animated, and shots may move now. */
s32 monkeyBody_canShoot(Body *body)
{
    s32 result = 0;
    if (Puppet_isOnScreen(body->model, false))
        result = entities_isKindStopped(ENTITY_SHOT) == 0;
    return result;
}

Process *monkeyProcess_createShoot(Body *body, const WeaponConfig *config)
{
    return new ShootProcess(body, config, false);
}

Process *monkeyProcess_createParalyzer(Body *body, const WeaponConfig *config)
{
    return new ShootProcess(body, config, true);
}

Process *monkeyProcess_createMachineGun(Body *body, const WeaponConfig *config)
{
    return new MachineGunProcess(body, config);
}

Process *monkeyProcess_createGrenade(Body *body, const WeaponConfig *config)
{
    return new GrenadeProcess(body, config);
}

Process *monkeyProcess_createStone(Body *body, const WeaponConfig *config)
{
    return new StoneProcess(body, config);
}

Process *monkeyProcess_createMissile(Body *body, const WeaponConfig *config)
{
    return new MissileProcess(body, config);
}

}

/* A walk. The constructors and the update are in src/m2c and src/cpp under their names (monkey_WalkProcess_construct, ...). */

s32 WalkProcess::onHit(Entity *source, const Hit *hit)
{
    return body->place == PLACE_LAND ? task.onHit(source, hit) : HIT_WITHOUT_EFFECT;
}

inline bool WalkProcess::isThere()
{
    if (hasGoal && length(sub(goal, body->model->position)) < 2.0f)
        return true;
    return false;
}

/* The next triangle of the route does not touch this one. */
inline bool WalkProcess::hasGapAhead()
{
    if (leavesTriangle) {
        u16 **from = body->triangle;
        return NavTriangle_getLinkKind(from, AreaPath_getExit(route, 0)) == 2;
    }
    return false;
}

typedef Vector (*FindEdge)(u16 **triangle, u128 from, Vector to);   /* NavTriangle_clip with a number for the place */

/* Has nothing to do, or chooses the first step. */
void WalkProcess::chooseStep()
{
    if (isThere()) {
        change(0);
    } else if (hasGapAhead()) {
        /* A jump to a random point of the next triangle. */
        u16 **next = route->triangles[1];
        triangle = next;
        target = randomPoint(NavTriangle_getCorner(next, 0), NavTriangle_getCorner(next, 1), NavTriangle_getCorner(next, 2));
        change(&WalkProcess::jumpAcross);
    } else {
        Model *model = body->model;
        u128 position = *(u128 *)&model->position;
        Vector edge = ((FindEdge)NavTriangle_clip)(body->triangle, position,
                                                add((Vector)position, scale(model->direction, 25.0f)));
        Vector middle = scale(add((Vector)position, edge), 0.5f);
        u128 from = (u128)middle;
        corner = middle;
        chooseTarget(from);
        change(&WalkProcess::followCurve);
    }
}

/* It wants to be somewhere else than at the end of this stretch, or is there. */
inline bool WalkProcess::isAtGoal() { return !hasGoal || EQ128((u128)target, (u128)goal); }

/* The debug display is switched on. */
static inline bool isDebugShown() { return preference_monkey_debug && !preference_hideAll; }

static inline bool isNear(Vector a, Vector b, f32 distance)
{
    Vector d = flat(sub(a, b));
    if (__builtin_sqrtf(getX(dot(d, d))) < distance)
        return true;
    return false;
}

/* normalize with a register of its own for the result. */
static inline Vector normalizeCopy(Vector v)
{
    Vector d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, d, 1)), d);
    return d;
}

/* Goes round the corner in a curve. It brakes if the target lies behind the corner or is very near. */
s32 WalkProcess::followCurve(StopWish stop)
{
    Body *body = this->body;
    Model *model = body->model;
    u16 **here = body->triangle;
    u128 position = (u128)model->position;

    if (!task.process) {
        Vector ahead = normalizeCopy(flat(sub(target, corner)));
        if (getX(dot(ahead, model->direction)) < -0.707000017f) {
            change(&WalkProcess::brake);
            return monkeyProcess_update(this, stop);
        }
        u128 end;
        if (leavesTriangle) {
            Vector edge = NavTriangle_clip(here, corner, target);
            end = (u128)edge;
        } else {
            end = (u128)target;
        }
        if (isNear((Vector)end, (Vector)position, 2.0f)) {
            change(&WalkProcess::brake);
            return monkeyProcess_update(this, stop);
        }
        Curve curve(position, (u128)corner, end);
        task.start(monkeyProcess_createCurve(body, &curve, true, runs));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        if (task.result == PROCESS_DONE) {
            if (leavesTriangle)
                change(&WalkProcess::goStraight);
            else
                return isAtGoal() ? PROCESS_DONE : PROCESS_STOPPED;
        } else {
            change(&WalkProcess::brake);
        }
        return monkeyProcess_update(this, stop);
    }
    if (isDebugShown()) {
        NavTriangle_draw(body->triangle, m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.2f), 0);
        CONSTANT_FILLER;
    }
    return PROCESS_RUNS;
}

/* Stops, if it runs fast. */
s32 WalkProcess::brake(StopWish stop)
{
    Body *body = this->body;

    if (!task.process) {
        if (monkeyBody_runsFast(body)) {
            task.start(monkeyProcess_createBrake(body));
        } else {
            change(&WalkProcess::turn);
            return monkeyProcess_update(this, stop);
        }
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        change(&WalkProcess::turn);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 WalkProcess::turn(StopWish stop)
{
    Task *task = &this->task;
    Body *body = this->body;

    if (!task->process) {
        u128 position = *(u128 *)&body->model->position;
        if (leavesTriangle)
            chooseTarget(position);
        this->task.start(monkeyProcess_createTurn(body, sub(target, (Vector)position), runs));
    }
    if (monkeyTask_update(task, stop, false, false)) {
        change(&WalkProcess::goStraight);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 WalkProcess::goStraight(StopWish stop)
{
    Body *body = this->body;

    if (!task.process)
        task.start(monkeyProcess_createStraight(body, target, runs));
    if (monkeyTask_update(&task, stop, false, false)) {
        if (isAtGoal())
            return task.result;
        return PROCESS_STOPPED;
    }
    return PROCESS_RUNS;
}

/* To a triangle that does not touch the present one. */
s32 WalkProcess::jumpAcross(StopWish stop)
{
    Body *body = this->body;

    if (!task.process)
        task.start(monkeyProcess_createHop(body, target, triangle, runs));
    if (monkeyTask_update(&task, stop, false, false)) {
        if (isAtGoal())
            return task.result;
        return PROCESS_STOPPED;
    }
    return PROCESS_RUNS;
}

/* The farthest triangle of the route in which a point can be reached from here in a straight line, and that point. */
void WalkProcess::chooseTarget(u128 from)
{
    u16 **reached[2];
    u16 **first = body->triangle;

    if (leavesTriangle) {
        if (triangle) {
            /* The present target will do if nothing is in the way. */
            navTriangle_followLine(first, (Vector)from, target, &reached[0]);
            if (reached[0] == triangle)
                return;
        }
        triangle = route->triangles[1];
        *(u128 *)&target = bits(choosePoint(triangle));
        for (s32 i = 2; i < route->count; ++i) {
            u16 **next = route->triangles[i];
            Vector point = choosePoint(next);
            navTriangle_followLine(first, (Vector)from, point, &reached[1]);
            if (next != reached[1])
                break;
            triangle = next;
            *(u128 *)&target = (u128)point;
        }
    } else {
        triangle = first;
        target = choosePoint(first);
    }
}

/* A point in a triangle: the goal if it lies there, else one on the way to the goal, or any point if there is no goal. */
Vector WalkProcess::choosePoint(u16 **triangle)
{
    Vector point;
    if (hasGoal) {
        if ((u8)NavTriangle_contains(triangle, (u128)goal, 0.1f))
            point = goal;
        else
            point = monkey_choosePointBetween(triangle, body->model->position, goal);
    } else {
        point = randomPoint(NavTriangle_getCorner(triangle, 0), NavTriangle_getCorner(triangle, 1), NavTriangle_getCorner(triangle, 2));
    }
    return point;
}

/* Of six random points in a triangle the one that lies best on the way from one place to another. */
Vector monkey_choosePointBetween(u16 **triangle, Vector from, Vector to)
{
    Vector a = (Vector)NavTriangle_getCorner(triangle, 0);
    Vector b = (Vector)NavTriangle_getCorner(triangle, 1);
    Vector c = (Vector)NavTriangle_getCorner(triangle, 2);
    Vector ahead = randomPointIn(a, b, c);
    u128 best = (u128)ahead;
    Vector point = ahead;
    ahead = sub(to, ahead);
    f32 most = Vector_dot(normalize(sub(point, from)), normalize(ahead));
    for (s32 i = 0; i < 5; i++) {
        Vector next = randomPointIn(a, b, c);
        u128 kept = (u128)next;
        ahead = sub(to, next);
        f32 value = Vector_dot(normalize(sub(next, from)), normalize(ahead));
        if (most < value) {
            most = value;
            best = kept;
        }
    }
    return (Vector)best;
}

/* The weapons (weapons.h). */

/* Lets the model play a motion of the row, unless it plays it already. */
static inline void playMotion(Model *model, const Octaword &motion, s32 loops, f32 start)
{
    if (Puppet_setMotion(model, &motion, loops, 0, start))
        Puppet_applyMotions(model);
}

/* Makes the name of a shot empty: shots have none. */
static inline void clear(Octaword &name)
{
    ((NameWords *)&name)->lo = 0;
    ((NameWords *)&name)->hi = 0;
}

s32 MissileProcess::update(StopWish stop)
{
    s32 result = updateStep<MissileProcess>(step, this, task, stop);
    if (result)
        body->attacks = false;
    return result;
}

/* Drops as many skins as the column iteration says, behind the monkey. */
s32 BananaProcess::update(StopWish)
{
    Body *body = this->body;
    Model *model = body->model;
    Matrix mark = Puppet_markMatrixByName(model, config->weapon_mark);
    u128 position = bits(transform(mark, vf0));

    for (s32 i = 0; i < config->iteration; ++i) {
        Octaword name;
        Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
        Vector behind = sub(zero, model->direction);
        name.hi = name.lo = 0;
        BananaTrap_create(&name, &config->weapon_name, (Vector)position, behind, body->entity);
    }
    return PROCESS_DONE;
}

/* Turns to the player, and then aims at the place where the player is. */
s32 ShootProcess::turn(StopWish stop)
{
    Body *body = this->body;
    Senses *senses = body->senses;
    Model *model = body->model;

    if (!task.process) {
        Vector place = (Vector)senses_getTarget(senses);
        task.start(monkeyProcess_createTurn(body, sub(place, model->position), true));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        body->attacks = true;
        u128 place = senses_getTarget(senses);
        *(u128 *)&target = place;
        Puppet_setDirection(model, sub((Vector)place, model->position));
        change(&ShootProcess::shoot);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

/*
 * One motion at the speed anim_rate. Between its first two marks the shots go off, "iteration" of them, each up to
 * shoot_spread degrees beside the target. A weapon in the hand follows the target with arm and neck.
 */
s32 ShootProcess::shoot(StopWish)
{
    f32 zero = 0.0f;
    Body *body = this->body;
    Model *model = body->model;

    if (time < zero) {
        playMotion(model, config->anim_loop, 1, zero);
        length = Puppet_getMotionLength(model, 0, 0);
        Puppet_setRate(model, 0, config->anim_rate);
        time = zero;
    }
    time += game_pictureTime * config->anim_rate;
    if (length <= time)
        return PROCESS_DONE;

    u128 facing = *(u128 *)&model->direction;
    AimPose pose = MonkeyAimPose_construct(model, *(u128 *)&target, facing, 1.0f);
    s32 inHand = monkeyWeapon_isInHand(config->weapon_mark);
    if (inHand) {
        static const NameText armName = {"jnt_armR1"}, neckName = {"jnt_neck"};
        Octaword joint;
        joint = armName;
        monkeyBody_turnJoint(body, joint, &pose.arm);
        joint = neckName;
        monkeyBody_turnJoint(body, joint, &pose.neck);
    }
    if (marks.times[1] > time) {
        if (shots < config->iteration * (time - marks.times[0]) / (marks.times[1] - marks.times[0])) {
            if (monkeyBody_canShoot(body)) {
                Matrix mark = Puppet_markMatrixByName(model, config->weapon_mark);
                u128 position = mark.row[3];
                u128 direction = monkey_scatter(inHand ? pose.direction : mark.row[2], config->shoot_spread * 0.0174532905f);
                if (stuns) {
                    Octaword name;
                    Entity *entity = body->entity;
                    clear(name);
                    Paralyzer_create(&name, &config->weapon_name, position, direction, entity);
                } else {
                    Octaword name;
                    Entity *entity = body->entity;
                    clear(name);
                    Bullet_create(&name, &config->weapon_name, position, direction, entity);
                }
            }
            shots++;
        }
    }
    return PROCESS_RUNS;
}

s32 ShootProcess::update(StopWish stop)
{
    s32 result = updateStep<ShootProcess>(step, this, task, stop);
    if (result)
        body->attacks = false;
    return result;
}

/* Turns to the player, and then aims at the place where the player is. */
s32 MachineGunProcess::turn(StopWish stop)
{
    Body *body = this->body;
    Senses *senses = body->senses;
    Model *model = body->model;

    if (!task.process) {
        Vector place = (Vector)senses_getTarget(senses);
        task.start(monkeyProcess_createTurn(body, sub(place, model->position), true));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        body->attacks = true;
        u128 place = senses_getTarget(senses);
        *(u128 *)&target = place;
        Puppet_setDirection(model, sub((Vector)place, model->position));
        change(&MachineGunProcess::raise);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

typedef void (*TurnJoint)(Body *body, Octaword joint, const Matrix *turn);  /* gets a copy of the name */

/* Turns arm and neck to the target. A macro, because each function has its own copy of the names. */
#define AIM(pose) \
    static const NameText armName = {"jnt_armR1"}, neckName = {"jnt_neck"}; \
    Octaword joint; \
    joint = armName; \
    ((TurnJoint)monkeyBody_turnJoint)(body, joint, &(pose).arm); \
    joint = neckName; \
    ((TurnJoint)monkeyBody_turnJoint)(body, joint, &(pose).neck)

/* Raises the gun, during the motion anim_begin. */
s32 MachineGunProcess::raise(StopWish stop)
{
    f32 zero = 0.0f;
    Body *body = this->body;
    Model *model = body->model;

    if (time < zero) {
        playMotion(model, config->anim_begin, 0, zero);
        length = Puppet_getMotionLength(model, 0, 0);
        time = zero;
    }
    time += game_pictureTime;
    if (length <= time) {
        change(&MachineGunProcess::fire);
        time = -1.0f;
        return monkeyProcess_update(this, stop);
    }
    AimPose pose = MonkeyAimPose_construct(model, *(u128 *)&target, *(u128 *)&model->direction, time / length);
    AIM(pose);
    return PROCESS_RUNS;
}

/* Lowers the gun a little and raises it again. In the stages of Mesal Gear this is the end. */
s32 MachineGunProcess::reload(StopWish stop)
{
    f32 zero = 0.0f;
    Body *body = this->body;
    Model *model = body->model;

    if (time < zero) {
        playMotion(model, config->anim_reload, 0, zero);
        length = Puppet_getMotionLength(model, 0, 0);
        time = zero;
    }
    time += game_pictureTime;
    if (length <= time) {
        if (stage_isSnakeGame())
            return PROCESS_DONE;
        change(&MachineGunProcess::turn);
        time = -1.0f;
        return monkeyProcess_update(this, stop);
    }
    AimPose pose = MonkeyAimPose_construct(model, *(u128 *)&target, *(u128 *)&model->direction,
                                 __builtin_fabsf(1.0f - (time + time) / length));
    AIM(pose);
    return PROCESS_RUNS;
}

s32 MachineGunProcess::lower(StopWish)
{
    f32 zero = 0.0f;
    Body *body = this->body;
    Model *model = body->model;

    if (time < zero) {
        playMotion(model, config->anim_end, 0, zero);
        length = Puppet_getMotionLength(model, 0, 0);
        time = zero;
    }
    time += game_pictureTime;
    if (length <= time)
        return PROCESS_DONE;
    AimPose pose = MonkeyAimPose_construct(model, *(u128 *)&target, *(u128 *)&model->direction, 1.0f - time / length);
    AIM(pose);
    return PROCESS_RUNS;
}

s32 MachineGunProcess::update(StopWish stop)
{
    s32 result = updateStep<MachineGunProcess>(step, this, task, stop);
    if (result)
        body->attacks = false;
    return result;
}

/* Turns to the player, and then aims at the place where the player is. */
s32 GrenadeProcess::turn(StopWish stop)
{
    Body *body = this->body;
    Senses *senses = body->senses;
    Model *model = body->model;

    if (!task.process) {
        Vector place = (Vector)senses_getTarget(senses);
        task.start(monkeyProcess_createTurn(body, sub(place, model->position), true));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        body->attacks = true;
        u128 place = senses_getTarget(senses);
        *(u128 *)&target = place;
        Puppet_setDirection(model, sub((Vector)place, model->position));
        change(&GrenadeProcess::throwIt);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 GrenadeProcess::update(StopWish stop)
{
    s32 result = updateStep<GrenadeProcess>(step, this, task, stop);
    if (result)
        body->attacks = false;
    return result;
}

static inline u8 hasNoBegin(const WeaponConfig *config)
{
    return sameNameAsm3(config->anim_begin.lo, 0) && sameNameAsm3(config->anim_begin.hi, 0);
}

s32 StoneProcess::turn(StopWish stop)
{
    Body *body = this->body;
    Model *model = body->model;

    if (!task.process) {
        Vector place = (Vector)senses_getTarget(body->senses);
        target = place;
        task.start(monkeyProcess_createTurn(body, sub(place, model->position), true));
        CONSTANT_FILLER;
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        body->attacks = true;
        if (hasNoBegin(config))
            change(&StoneProcess::throwIt);
        else
            change(&StoneProcess::pickUp);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 StoneProcess::pickUp(StopWish stop)
{
    Body *body = this->body;

    if (!task.process)
        task.start(monkeyProcess_createMotion(body, config->anim_begin, 1.0f, 0.0f));
    if (monkeyTask_update(&task, stop, false, false)) {
        change(&StoneProcess::throwIt);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 StoneProcess::update(StopWish stop)
{
    s32 result = updateStep<StoneProcess>(step, this, task, stop);
    if (result)
        body->attacks = false;
    return result;
}

}
