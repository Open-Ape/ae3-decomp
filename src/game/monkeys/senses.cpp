/*
 * What a monkey notices (senses.h), and the processes that depend on it: walking about while nothing happens, running from an enemy,
 * looking for one, going to a place, playing a fixed sequence. The two functions through which all processes are updated are here
 * as well.
 *
 * Five functions of the original file stand apart. The updates of IdleProcess and FleeProcess match only with -fforce-addr (senses/). Still
 * in small sources of their own in src/m2c and src/cpp, because they do not match yet when they are written with the classes of this
 * file: the constructor of Senses (twice, as the compiler makes it) and that of PathSequenceProcess.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/entity/parts.h"
#include "game/monkeys/debug_draw.h"
#include "game/monkeys/monkey.h"
#include "game/monkeys/senses.h"
#include "game/monkeys/world.h"
#include "game/player/settings.h"

using namespace simd;

extern "C" {
extern bool D_00696D04;             /* Mesal Gear is played at its higher difficulty (carry_gadget.cpp) */
extern bool preference_detailed_monkey;             /* the debug display shows lines */
s32 player_isGirlInStory();                /* the girl is played, and no flag of the savegame speaks against it */
Entity *rcCar_getCar();            /* the RC car, 0 if there is none */
Entity *getGenie();            /* the genie */
u128 entity_getNearestTargetPoint(Entity *genie, u128 place);      /* its point that is nearest to a place */
bool isPlayer(Entity *entity);
s32 mgsStage_getAlertState();                /* what the camera of Mesal Gear does; 2 and 3: it follows the player */
/* What lies between two places. */
struct Hit3D {
    u8 pad00[0x2C];
    bool blocked;
};
void LineHit_construct(Hit3D *out, u128 from, u128 to, s32 a, s32 b, s32 c);
/* A cone of sight. */
struct Cone {
    f32 angle;                  /* in radians */
    f32 cosine;                 /* of half the angle, -1 for the full circle */
    f32 distance;
    f32 height;                 /* how far up and down */
    f32 displacement;           /* the middle of the height, above the eyes */
    u8 strict;                  /* 1: more kinds of surfaces are in the way */
    bool testsLine;             /* walls are in the way; SightCone_construct sets it always */
};
void SightCone_construct(Cone *self, u8 strict, f32 angle, f32 distance, f32 height, f32 displacement);
s32 SightCone_canSeeAndDraw(Cone *self, u128 from, u128 direction, u128 thing, bool draws, s32 drawMode);
}

/* The noise that the player made last, and what a camera has seen, in the stages of Mesal Gear. */
struct Noise {
    u8 pad00[0x20];
    u128 place;
    s32 group;                      /* 0x30: like the action groups of the player, -1 for none */
};
struct CameraAlarm {
    u128 shown;
    u8 isShown;
    u128 place;
    u8 seesPlayer;
};
extern Noise D_00693E90;
extern CameraAlarm D_00693E50;

static const KeyText PLAYER = {"player"};

namespace monkey {

extern "C" {
extern s32 D_00696C98;              /* how deep the processes are nested */

Process *monkeyProcess_createSequence(Body *body, const Octaword &name)
{
    return new SequenceProcess(body, name);
}

Process *monkeyProcess_createPathSequence(Body *body, s32 byTrigger, bool blowup, PathSequence *init, PathSequence *idle,
                                          PathSequence *escape)
{
    return new PathSequenceProcess(body, byTrigger, blowup, init, idle, escape);
}

s32 monkeyProcess_update(Process *self, StopWish stop)
{
    D_00696C98++;
    s32 result = self->update(stop);
    D_00696C98--;
    return result;
}

s32 monkeyTask_update(Task *self, StopWish stop, bool soon, bool now)
{
    if (soon)
        stop.bits |= 1;
    if (now)
        stop.bits |= 2;
    self->result = (ProcessResult)monkeyProcess_update(self->process, stop);
    s32 ended = 0;
    if (self->result) {
        delete self->process;
        self->process = 0;
        ended = 1;
    }
    return ended;
}

Process *monkeyProcess_createGoTo(Body *body, u128 place, bool once, bool runs)
{
    return new GoToProcess(body, place, once, runs);
}

Process *monkeyProcess_createIdle(Body *body)
{
    return new IdleProcess(body);
}

Process *monkeyProcess_createFlee(Body *body)
{
    return new FleeProcess(body);
}

Process *monkeyProcess_createSearch(Body *body)
{
    return new SearchProcess(body);
}

static inline bool getPoint(Entity *entity, u128 point, Matrix *out) { return entity->getMatrix(point, out); }

Vector entity_getHeadPosition(Entity *entity)
{
    static const KeyText head = {"head"};
    Matrix matrix;
    Matrix_construct(&matrix);
    if (getPoint(entity, head, &matrix))
        return transform(matrix, vf0);
    Vector above = scale(up(), 4.0f);
    return sum(entity->position, above);
}

/* A car that drives is noticed like the player in action group 5, one that stands like group 3. */
s32 rcCar_getActionGroup(Entity *car)
{
    static const KeyText name = {"rccar"};
    RCCarPart *part = (RCCarPart *)car->query(name);
    return part->virtual_00() == 0 ? 3 : 5;
}

s32 player_isSuperMonkey()
{
    return playerStatus.costume == COSTUME_MONKEY;
}

s32 player_calmsMonkeys(u128 place)
{
    Entity *player = getPlayer();
    PlayerPart *part = (PlayerPart *)player->query(PLAYER);
    if (part->action() != 3 && part->action() != 4)
        return 0;
    Vector delta = sub(player->position, (Vector)place);
    return getX(dot(delta, delta)) < 10000.0f;
}

}

Senses::~Senses()
{
    Memory *old = memory;
    if (old) {
        EntityHandle_destruct(&old->enemy);
        delete old;
    }
}

extern "C" {

void senses_switchOn(Senses *self)
{
    self->memory->active = true;
}

void senses_switchOff(Senses *self)
{
    self->memory->active = false;
}

s32 senses_getAlarm(const Senses *self)
{
    return self->memory->alarm;
}

bool senses_seesEnemy(const Senses *self)
{
    return self->memory->seesEnemy;
}

Entity *senses_getEnemy(const Senses *self)
{
    return self->memory->enemy.entity;
}

u128 senses_getTarget(const Senses *self)
{
    return *(const u128 *)&self->memory->place;
}

void senses_reset(Senses *self, s32 alarm)
{
    Memory *memory = self->memory;
    memory->girl = 0;
    memory->isSuspicious = false;
    memory->searches = 0;
    memory->lostTime = 0;
    memory->seesFriend = false;
    memory->seesDance = false;
    memory->seesGadget = false;
    memory->alarm = alarm;
}

s32 senses_getSearches(const Senses *self)
{
    return self->memory->searches;
}

bool senses_isSuspicious(const Senses *self)
{
    return self->memory->isSuspicious;
}

void senses_giveUpSearch(Senses *self)
{
    Memory *memory = self->memory;
    memory->isSuspicious = false;
    memory->lostTime = -1.0f;
    memory->searches = memory->searches + 1;
}

void senses_suspect(Senses *self, u128 place)
{
    EntityHandle_assign(&self->memory->enemy, 0);
    Memory *memory = self->memory;
    *(u128 *)&memory->place = place;
    memory->isSuspicious = true;
}

bool senses_seesFriend(const Senses *self)
{
    return self->memory->seesFriend;
}

bool senses_seesDance(const Senses *self)
{
    return self->memory->seesDance;
}

bool senses_seesGadget(const Senses *self)
{
    return self->memory->seesGadget;
}

Entity *senses_getGirl(const Senses *self)
{
    return self->memory->girl;
}

void senses_setHides(Senses *self, s32 hides)
{
    self->memory->hides = hides;
}

f32 senses_getSightDistance(const Senses *self)
{
    Entity *player = getPlayer();
    PlayerPart *part = (PlayerPart *)player->query(PLAYER);
    return memory_getSightDistance(self->memory, part->actionGroup());
}

f32 senses_getSightAngle(const Senses *self)
{
    CONSTANT_FILLER_WORD;
    return self->memory->profile->vis_angle * 0.01745329f;
}

/* By reference, so that the call does not end the calling function with a jump. */
static inline void passTime(Memory *memory, u128 from, const u128 &direction) { memory_passTime(memory, from, direction); }

/* A point 4 above another: the middle of something small. */
static inline Vector above(Vector place)
{
    Vector height = scale(up(), 4.0f);
    return sum(place, height);
}

void senses_update(Senses *self, u128 from, u128 direction)
{
    if (!self->memory->active)
        return;
    Memory *memory = self->memory;
    memory->seesEnemy = false;
    memory->seesFriend = false;
    memory->girl = 0;
    memory_watchPlayer(memory, from, direction);
    Memory *current = self->memory;
    Entity *car = rcCar_getCar();
    if (car)
        memory_watch(current, from, direction, car, bits(above(car->position)), rcCar_getActionGroup(car));
    memory_watchGenie(self->memory, from, direction);
    Memory *watcher = self->memory;
    bool *seesGadget = &watcher->seesGadget;
    *seesGadget = droppedGadget_exists() &&
                  memory_isInSight(watcher, from, direction, bits(above(droppedGadget_getCurrentPlace())), 9, true, 0, false);
    if (stage_isSnakeGame())
        memory_watchMgs(self->memory, from, direction);
    passTime(self->memory, from, direction);
}

}

s32 SequenceProcess::update(StopWish stop)
{
    if (!started) {
        Model *model = body->model;
        started = true;
        PathSequencePlayer_start(&player, model, name);
    }
    return PathSequencePlayer_update(&player) ? PROCESS_RUNS : PROCESS_DONE;
}

/* Lives as usual until it is let go. */
s32 PathSequenceProcess::wait(StopWish stop)
{
    if (!task.process)
        task.start(monkeyProcess_createNormal(body, 0, idle, escape, NORMAL_WAITS));
    if (byTrigger == 1)
        released = TriggerWatch_isOn(&watch);
    s32 ended = monkeyTask_update(&task, stop, false, released);
    if (released) {
        if (!ended)
            task.start(0);
        change(&PathSequenceProcess::playSequence);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 PathSequenceProcess::playSequence(StopWish stop)
{
    Body *body = this->body;

    if (!task.process)
        task.start(monkeyProcess_createSequence(body, sequence));
    if (monkeyTask_update(&task, stop, false, false)) {
        monkeyBody_findTriangle(body, 0);
        change(&PathSequenceProcess::live);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 PathSequenceProcess::live(StopWish stop)
{
    if (!task.process) {
        Process *next;
        if (blowup)
            next = monkeyProcess_createBlowup(body, 0, 0, true);
        else
            next = monkeyProcess_createNormal(body, 0, 0, 0, NORMAL_WAITS);
        task.start(next);
    }
    monkeyTask_update(&task, stop, false, false);
    return PROCESS_RUNS;
}

/* emptyNameAsm4 of name_compare.h without its fixed place in the order. */
static inline s32 isEmptyHalf(u128 half)
{
    s32 result;
    asm("pceqw %0,%1,$0\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(half));
    return result;
}

/* A hit lets it go, and switches a trigger of the stage. */
s32 PathSequenceProcess::onHit(Entity *source, const Hit *hit)
{
    static const Step first = &PathSequenceProcess::wait;
    if (isAt(first)) {
        if (byTrigger || released)
            return HIT_UNDECIDED;
        released = true;
        const Octaword *name = &trigger;
        s32 isEmpty = isEmptyHalf(trigger.lo) && isEmptyHalf(trigger.hi);
        if (!(u8)isEmpty)
            trigger_set(*name);
        return HIT_TAKEN;
    }
    return task.onHit(source, hit);
}

/* To a random place near the one where the enemy was; again and again. */
s32 SearchProcess::update(StopWish stop)
{
    Body *body = this->body;
    u16 **triangle = body->triangle;
    if (!triangle)
        return PROCESS_RUNS;
    if (!task.process) {
        u128 position = *(u128 *)&body->model->position;
        if (WANTS_STOP(stop))
            return PROCESS_STOPPED;
        /* matching device: the registers of the original. */
        register u128 place asm("s1") = senses_getTarget(body->senses);
        Vector direction = randomDirectionInSpace();
        f32 distance = randomNumber(0.0f, 20.0f);
        register Vector product asm("vf1");
        asm("vmulx.xyzw %0,%1,%2x" : "=j"(product) : "j"(direction), "j"(distance));
        Vector offset = product;
        register Vector centre asm("vf1") = (Vector)place;
        asm("vadd.xyzw %0,%1,%0" : "+j"(offset) : "j"(centre));     /* now the place near it */
        Ground ground;
        u128 goal = MonkeyGround_findAtHeights(&ground, (u128)offset, position);
        way.set(new Route(triangle, position, body->unknown_2C, goal, 1, 100.0f));
        task.start(monkeyProcess_createWalkTo(body, way.route, (Vector)goal, true));
    }
    return monkeyProcess_update(task.process, stop);
}

FleeProcess::FleeProcess(Body *body) : StepProcess<FleeProcess>(body)
{
    begin(&FleeProcess::run);
    event = 0;
}

/* Runs away from the enemy. On the way it may have an event that is due: then it stops for that. */
s32 FleeProcess::run(StopWish stop)
{
    Body *body = this->body;
    Senses *senses = body->senses;

    if (!task.process) {
        u128 position = *(u128 *)&body->model->position;
        u128 enemy = senses_getTarget(senses);
        way.set(new Route(body->triangle, position, body->unknown_2C, enemy, 0, 100.0f));
        task.start(monkeyProcess_createWalk(body, way.route, true));
    }
    if (body->place == PLACE_LAND)
        event = monkeyBody_getEvent(body);
    if (monkeyTask_update(&task, stop, event != 0, false)) {
        way.clear();
        if (body->place != PLACE_LAND)
            event = 0;
        if (event)
            change(&FleeProcess::act);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 FleeProcess::act(StopWish stop)
{
    Body *body = this->body;

    if (!task.process)
        task.start(monkeyProcess_createEvent(body, event));
    if (monkeyTask_update(&task, stop, false, false)) {
        monkeyEvent_restart(event, 0);
        change(&FleeProcess::run);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

GoToProcess::GoToProcess(Body *body, u128 place, bool once, bool runs) : task(Task::LATER), way(Task::LATER)
{
    void *mesh = body->mesh;
    /* matching device: the body is written only after the mesh has been read. */
    asm("" : "+r"(mesh), "=m"(this->body));
    this->body = body;
    task.process = 0;
    task.result = PROCESS_RUNS;
    goalTriangle = NavGraph_findTriangle(mesh, place);
    this->once = once;
    this->runs = runs;
    way.route = 0;
    Ground ground;
    *(u128 *)&goal = MonkeyGround_findAtHeights(&ground, place, *(u128 *)&body->model->position);
}

s32 GoToProcess::update(StopWish stop)
{
    Body *body = this->body;
    u16 **triangle = body->triangle;

    if (triangle) {
        if (!goalTriangle)
            return PROCESS_RUNS;
        if (!task.process) {
            if (WANTS_STOP(stop))
                return PROCESS_STOPPED;
            if (once && triangle == goalTriangle)
                return PROCESS_DONE;
            way.set(new Route(triangle, *(u128 *)&body->model->position, body->unknown_2C, NavTriangle_getCentre(goalTriangle), 1,
                              100.0f));
            Route *route = way.route;
            task.start(monkeyProcess_createWalkTo(body, route, goal, runs));
        }
        if (monkeyTask_update(&task, stop, false, false)) {
            if (task.result == PROCESS_DONE)
                return PROCESS_DONE;
            return monkeyProcess_update(this, stop);
        }
    }
    return PROCESS_RUNS;
}

/* A monkey that carries a gadget has one idle motion for that, others have up to two. */
IdleProcess::IdleProcess(Body *body) : StepProcess<IdleProcess>(body, &IdleProcess::walk)
{
    const MotionConfig *config = body->motions;
    const Profile *profile = body->profile;
    if (body->place != PLACE_LAND) {
        count = 0;
        return;
    }
    if (body->gadget) {
        if ((u8)isEmptyName(config->mecha_idle_anim.lo, config->mecha_idle_anim.hi) == 0) {
            count = 1;
            motions[0].set(readAgain(config->mecha_idle_anim.lo), config->mecha_idle_anim.hi);
            return;
        }
    }
    count = 0;
    u128 first = profile->idle_anim0.lo;
    if ((u8)isEmptyName(first, profile->idle_anim0.hi) == 0) {
        count = 1;
        motions[0].set(first, profile->idle_anim0.hi);
        u128 second = profile->idle_anim1.lo;
        if ((u8)isEmptyName(second, profile->idle_anim1.hi) == 0) {
            motions[1].set(second, profile->idle_anim1.hi);
            count = 2;
        }
    }
}

/* Walks towards what is in front of it. After idle_interval_min to idle_interval_max seconds it stops; a monkey that waits for a
 * gadget only 1 to 5 seconds. */
s32 IdleProcess::walk(StopWish stop)
{
    Body *body = this->body;

    if (!task.process) {
        const Profile *profile = body->profile;
        const MotionConfig *config = body->motions;
        s32 waitsForGadget = sameNameAsm3(motions[0].lo, config->mecha_idle_anim.lo) &&
                             sameNameAsm3(motions[0].hi, config->mecha_idle_anim.hi);
        if ((u8)waitsForGadget)
            remaining = randomNumber(1.0f, 5.0f);
        else
            remaining = randomNumber(profile->idle_interval_min, profile->idle_interval_max);
        Body *current = this->body;
        u128 position = *(u128 *)&current->model->position;
        Vector ahead = scale(current->model->direction, 160.0f);
        Vector goal = sum((Vector)position, ahead);
        routeSlot_set(&way.route, new Route(current->triangle, position, current->unknown_2C, (u128)goal, 1, 80.0f));
        task.start(monkeyProcess_createWalk(body, way.route, false));
    }
    if (monkeyTask_update(&task, stop, false, false)) {
        way.clear();
        if (count && remaining < 0.0f)
            change(&IdleProcess::halt);
        return monkeyProcess_update(this, stop);
    }
    remaining -= game_pictureTime;
    return PROCESS_RUNS;
}

s32 IdleProcess::halt(StopWish stop)
{
    Body *body = this->body;

    if (!task.process)
        task.start(monkeyProcess_createMotion(body, body->motions->walk_stop_anim, 1.0f, 0.23f));
    if (monkeyTask_update(&task, stop, false, false)) {
        change(&IdleProcess::playMotion);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 IdleProcess::playMotion(StopWish stop)
{
    Body *body = this->body;

    if (!task.process)
        task.start(monkeyProcess_createMotion(body, motions[Random_int(gameRandom, 0, count)], 1.0f, 0.0f));
    if (monkeyTask_update(&task, stop, false, false)) {
        change(&IdleProcess::startWalking);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

s32 IdleProcess::startWalking(StopWish stop)
{
    Body *body = this->body;

    if (!task.process)
        task.start(monkeyProcess_createMotion(body, body->motions->walk_start_anim, 1.0f, 0.0f));
    if (monkeyTask_update(&task, stop, false, false)) {
        change(&IdleProcess::walk);
        return monkeyProcess_update(this, stop);
    }
    return PROCESS_RUNS;
}

extern "C" {

void routeSlot_set(Route **slot, Route *route)
{
    Route *old = *slot;
    if (route != old) {
        delete old;
        *slot = route;
    }
}

/* At the higher difficulty of Mesal Gear everything from step 3 on is noticed as far as step 8. */
f32 memory_getSightDistance(const Memory *self, s32 action)
{
    if (D_00696D04 != 0) {
        if (action >= 3)
            action = getWord(maximum(8, action));
    }
    const Profile *profile = self->profile;
    f32 distance = profile->vis_dist[3];
    switch (action) {
    case 0: distance = profile->vis_dist[0]; break;
    case 1: distance = profile->vis_dist[1]; break;
    case 2: distance = profile->vis_dist[2]; break;
    case 3:
        /* matching device: the compiler may not take the value that it has read above. The word gives the constants below the
         * places of the original. */
        static const s32 filler = 0;
        asm("" : : "i"(&filler) : "memory");
        distance = profile->vis_dist[3];
        break;
    case 4: distance = profile->vis_dist[4]; break;
    case 5: distance = profile->vis_dist[5]; break;
    case 6: distance = profile->vis_dist[6]; break;
    case 7: distance = profile->vis_dist[7]; break;
    case 8: distance = profile->vis_dist[8]; break;
    case 9: distance = profile->vis_dist[9]; break;
    }
    return distance * self->distanceFactor;
}

s32 memory_isInSight(Memory *self, u128 from, u128 direction, u128 thing, s32 action, bool allAround, u8 strict, bool draws)
{
    Cone cone;
    if (self->hides != 1) {
        f32 distance = memory_getSightDistance(self, action);
        f32 angle = 6.5973444f;     /* more than a full circle */
        if (!allAround)
            angle = self->profile->vis_angle * 0.01745329f;
        f32 height = (self->profile->vis_height * 0.5f) <? distance;
        SightCone_construct(&cone, strict, angle, distance, height, self->profile->vis_displace);
        return SightCone_canSeeAndDraw(&cone, from, direction, thing, draws, 1);
    }
    return 0;
}

}

static inline f32 squaredDistance(u128 a, u128 b)
{
    Vector d = __builtin_mips5900_vsub(15, (Vector)a, (Vector)b, (Vector)b);
    return Vector_dot(d, d);
}

static inline bool drawsSight() { return preference_monkey_debug && !preference_hideAll; }

/* Notices a thing that is nearer than vis_abs_dist or in the cone. */
static inline s32 notice(Memory *self, u128 from, u128 direction, Entity *thing, u128 place, s32 action, bool allAround)
{
    f32 distance = squaredDistance(place, from);
    f32 always = self->profile->vis_abs_dist;
    s32 seen = distance < always * always;
    if (!seen)
        seen = memory_isInSight(self, from, direction, place, action, allAround, 0, drawsSight());
    if (seen)
        memory_remember(self, from, thing, place);
    return seen;
}

/* Hears a loud action within alert_dist. */
static inline bool hear(Memory *self, u128 from, Entity *thing, u128 place, s32 action)
{
    if (action < 5 || self->hides == 1)
        return false;
    f32 distance = squaredDistance(place, from);
    f32 limit = self->profile->alert_dist;
    s32 far = limit * limit < distance;
    if ((u8)far)
        return false;
    memory_remember(self, from, thing, place);
    return true;
}

static inline void raiseAlarm(Memory *self)
{
    self->alarm = 1;
    self->isSuspicious = false;
    self->searches = 0;
    self->lostTime = 0;
    self->seesFriend = false;
    self->seesDance = false;
    self->seesGadget = false;
    self->girl = 0;
}

extern "C" {

/* It looks in front of it. Without an alarm, loud things all around make it suspicious. With an alarm it looks all around in the stages of
 * Mesal Gear, everywhere else only once, when it has given up a search. */
void memory_watch(Memory *self, u128 from, u128 direction, Entity *thing, u128 place, s32 action)
{
    if (self->alarm == 0) {
        if ((u8)notice(self, from, direction, thing, place, action, false)) {
            raiseAlarm(self);
        } else {
            bool &suspicious = self->isSuspicious;
            suspicious |= hear(self, from, thing, place, action);
        }
    } else {
        bool allAround = self->lostTime < 0.0f || stage_isSnakeGame();
        if ((u8)notice(self, from, direction, thing, place, action, allAround))
            raiseAlarm(self);
    }
}

static inline bool isFree(const Hit3D &hit) { return !hit.blocked; }

/* The player, or the nearest of the doubles of the ninja. */
void memory_watchPlayer(Memory *self, u128 from, u128 direction)
{
    static const KeyText mainPlayer = {"main_player"};
    Entity *player = getPlayer();
    PlayerPart *part = (PlayerPart *)player->query(PLAYER);
    MainPlayerPart *mainPart = (MainPlayerPart *)player->query(mainPlayer);
    s32 action = part->actionGroup();
    s32 isMonkey = player_isSuperMonkey();
    bool isGirl = false;
    if (self->canFallInLove)
        isGirl = !isMonkey;
    bool hides = self->hides == 1;
    u128 place;
    if (isGirl || hides || !mainPart || !(mainPart->nearestTarget(from, &place) & 0xFF)) {
        place = bits(entity_getHeadPosition(player));
        if (isMonkey) {
            if (player_calmsMonkeys(from)) {
                self->isSuspicious = false;
                self->seesFriend = true;
                self->friendTime = 5.0f;
            }
            if (self->friendTime > 0.0f) {
                self->friendTime -= game_pictureTime;
                return;
            }
            if (self->alarm == 0) {
                /* A Super Monkey is only noticed like someone who stands still. */
                if ((u8)notice(self, from, direction, player, place, 0, false)) {
                    raiseAlarm(self);
                } else {
                    bool &suspicious = self->isSuspicious;
                    suspicious |= hear(self, from, player, place, action);
                }
                return;
            }
        }
        if (isGirl) {
            if (memory_isInSight(self, from, direction, place, action, false, 1, false)) {
                self->girl = player;
            } else {
                bool &suspicious = self->isSuspicious;
                suspicious |= hear(self, from, player, place, action);
            }
            return;
        }
    }
    memory_watch(self, from, direction, player, place, action);
}

/* The dance of the genie dancer; or it is something that a monkey runs from. */
void memory_watchGenie(Memory *self, u128 from, u128 direction)
{
    static const KeyText name = {"genie"};
    Hit3D hit;
    Entity *genie = getGenie();
    self->seesDance = false;
    if (genie) {
        GeniePart *part = (GeniePart *)genie->query(name);
        u128 place = entity_getNearestTargetPoint(genie, from);
        if (part->radius > 0.0f && (u8)part->contains(from)) {
            LineHit_construct(&hit, from, place, 0, 3, 0);
            if (isFree(hit)) {
                self->seesDance = true;
                return;
            }
        }
        memory_watch(self, from, direction, genie, place, 5);
    }
}

}

/* Takes a place as that of the enemy, if it is nearer than the one that is known. */
static inline void takePlace(Memory *self, u128 from, u128 place)
{
    EntityHandle *enemy = &self->enemy;
    if (EntityHandle_isValid(enemy) && self->seesEnemy) {
        f32 distance = squaredDistance(place, from);
        f32 other = squaredDistance(*(u128 *)&self->place, from);
        s32 nearer = distance < other;
        if (!(nearer & 0xFF))
            return;
    }
    EntityHandle_assign(enemy, 0);
    *(u128 *)&self->place = place;
    self->seesEnemy = true;
}

extern "C" {

/* In the stages of Mesal Gear: tells the others where the player is, or learns it from a camera or from a noise. */
void memory_watchMgs(Memory *self, u128 from, u128 direction)
{
    Noise *noise = &D_00693E90;
    CameraAlarm *camera = &D_00693E50;
    if (self->seesEnemy) {
        if (self->alarm == 1 && isPlayer(self->enemy.entity)) {
            camera->shown = *(u128 *)&self->place;
            camera->isShown = 1;
        }
        return;
    }
    if (mgsStage_getAlertState() == 2 || mgsStage_getAlertState() == 3) {
        if (camera->seesPlayer) {
            EntityHandle_assign(&self->enemy, getPlayer());
            *(u128 *)&self->place = camera->place;
        }
    } else if (noise->group >= 0) {
        f32 distance = __builtin_sqrtf(squaredDistance(from, noise->place));
        s32 heard = distance < memory_getSightDistance(self, noise->group);
        if (heard & 0xFF) {
            takePlace(self, from, noise->place);
            self->isSuspicious = true;
        }
    }
}

/* matching device: an object whose destructor does nothing. Because of it the last call of the function stays a call. */
struct Scope {
    ~Scope() {}
};

static inline bool drawsLines() { return preference_monkey_debug && preference_detailed_monkey && !preference_hideAll; }

/* Counts the time since it has lost the enemy; after vis_esc_interval seconds it goes to look for them. The debug display shows
 * a red line to the place that it remembers. */
void memory_passTime(Memory *self, u128 from, u128 direction)
{
    Scope scope;
    if (self->alarm == 1 && !self->isSuspicious) {
        if (self->lostTime < 0.0f)
            self->lostTime = 0.0f;
        self->lostTime += game_pictureTime;
        self->isSuspicious = self->lostTime >= self->profile->vis_esc_interval;
    }
    if (drawsLines()) {
        u128 to = *(u128 *)&self->place;
        u128 red = makeVector(1.0f, 0.0f, 0.0f, 0.5f);
        DbgDraw_addLine(&getDebugDraw(), from, red, to, red);
    }
}

void memory_remember(Memory *self, u128 from, Entity *thing, u128 place)
{
    EntityHandle *enemy = &self->enemy;
    if (EntityHandle_isValid(enemy)) {
        if (self->seesEnemy) {
            f32 distance = squaredDistance(place, from);
            f32 other = squaredDistance(*(u128 *)&self->place, from);
            s32 nearer = distance < other;
            if (!(nearer & 0xFF))
                return;
        }
    }
    EntityHandle_assign(enemy, thing);
    *(u128 *)&self->place = place;
    self->seesEnemy = true;
}

}

}
