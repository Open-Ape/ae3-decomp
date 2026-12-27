#ifndef GAME_MONKEYS_SENSES_H
#define GAME_MONKEYS_SENSES_H

#include "game/monkeys/model.h"
#include "game/monkeys/walk.h"

namespace monkey {

/* The front of a path sequence: the names that belong to it. */
struct NameList {
    u8 pad00[0x48];
    simd::Octaword *names;
    s32 count;
};

/*
 * What a monkey notices. In each frame senses_update looks for the player, the RC car, the genie, and a gadget that lies on the
 * ground. A monkey notices something
 *
 *   - nearer than vis_abs_dist always;
 *   - inside a cone in front of it, vis_angle degrees wide, up to a distance that depends on what the player does: vis_dist has ten
 *     distances, from standing still (0) to the loudest actions (9);
 *   - if it is one of the loud actions (5 to 9), nearer than alert_dist in all directions: then it only becomes suspicious, turns
 *     the lamp yellow and goes to look.
 *
 * As a Super Monkey the player is noticed as if they stood still, whatever they do, as long as the monkey has no alarm; with two
 * actions they even calm monkeys that flee (player_calmsMonkeys). The genie of the dancer makes monkeys dance. The numbers are columns of
 * monkeyprofile.exdb.
 */
struct Memory {
    const Profile *profile;     /* 0x00 */
    f32 distanceFactor;         /* 0x04: 0.875 instead of 1 when the girl is played (player_isGirlInStory) */
    bool canFallInLove;         /* 0x08: option "charm", and the player is the girl */
    bool active;                /* 0x09: false: it notices nothing new */
    s32 hides;                  /* 0x0C: 1: it sees nothing, only what is very near */
    s32 alarm;                  /* 0x10: 1: it has noticed an enemy */
    EntityHandle enemy;         /* 0x14 */
    simd::Vector place;         /* 0x20: where the enemy was seen last */
    bool seesEnemy;             /* 0x30: in this frame */
    bool isSuspicious;          /* 0x31: it heard something, or has lost the enemy for too long: it goes to look */
    s32 searches;               /* 0x34: how often it has looked for the enemy without finding it */
    f32 lostTime;               /* 0x38: seconds since it saw the enemy last; -1: it has just given up a search */
    bool seesFriend;            /* 0x3C: in this frame the player calms it */
    f32 friendTime;             /* 0x40: for so many seconds more it does not notice the Super Monkey at all */
    bool seesDance;             /* 0x44: the genie is near */
    bool seesGadget;            /* 0x45: the net or the club of the player lies on the ground */
    Entity *girl;               /* 0x48: whom it has fallen for */
};                              /* 0x50 */

struct Senses {
    Memory *memory;

    Senses(const Profile *profile, bool canFallInLove);
    ~Senses();
};

extern "C" {
/* Looks round once: from is the place of the eyes, direction where they look. */
void senses_update(Senses *self, u128 from, u128 direction);

void senses_switchOn(Senses *self);
void senses_switchOff(Senses *self);
/* Forgets everything, and begins with or without an alarm. */
void senses_reset(Senses *self, s32 alarm);
bool senses_seesEnemy(const Senses *self);
/* It looked for the enemy and did not find it: counts, and is no longer suspicious. */
void senses_giveUpSearch(Senses *self);
s32 senses_getSearches(const Senses *self);
bool senses_seesGadget(const Senses *self);
void senses_setHides(Senses *self, s32 hides);

/* The distance at which it notices an action of the player, 0 to 9. */
f32 memory_getSightDistance(const Memory *self, s32 action);
/* True if a thing is in the cone and nothing is in the way. allAround: the cone is the full circle. strict: 1: more kinds of surfaces
 * are in the way (what the girl and the genie are looked for with). draws: with the debug display on, draws the cone. */
s32 memory_isInSight(Memory *self, u128 from, u128 direction, u128 thing, s32 action, bool allAround, u8 strict, bool draws);
/* A thing that can be an enemy is somewhere: notices it, or becomes suspicious. */
void memory_watch(Memory *self, u128 from, u128 direction, Entity *thing, u128 place, s32 action);
void memory_watchPlayer(Memory *self, u128 from, u128 direction);
void memory_watchGenie(Memory *self, u128 from, u128 direction);
void memory_watchMgs(Memory *self, u128 from, u128 direction);
void memory_passTime(Memory *self, u128 from, u128 direction);
/* Takes the thing as its enemy, if it is nearer than the present one. */
void memory_remember(Memory *self, u128 from, Entity *thing, u128 place);

/* The place of the head of an object, or 4 above its feet. */
simd::Vector entity_getHeadPosition(Entity *entity);
s32 rcCar_getActionGroup(Entity *car);
s32 player_isSuperMonkey();
/* The player does action 3 or 4 within 100 of a place. For a Super Monkey this means: monkeys forget their alarm. */
s32 player_calmsMonkeys(u128 place);

void routeSlot_set(Route **slot, Route *route);

/* A way from one place to another over the mesh. flees: away from the goal instead of to it. */
void AreaPath_construct(Route *self, u16 **triangle, u128 from, s32 key, u128 goal, s32 approaches, f32 distance);
void AreaPath_destruct(Route *self);        /* its destructor */
u128 NavTriangle_getCentre(u16 **triangle);             /* the middle of a triangle */
u128 MonkeyGround_findAtHeights(Ground *out, u128 place, u128 from);     /* the ground at a place, seen from another */

/* Goes to a place. once: it ends there; without it the monkey goes back whenever it is pushed away. */
Process *monkeyProcess_createGoTo(Body *body, u128 place, bool once, bool runs);
Process *monkeyProcess_createIdle(Body *body);
Process *monkeyProcess_createFlee(Body *body);
Process *monkeyProcess_createSearch(Body *body);
}

inline Route::Route(u16 **const &triangle, u128 from, s32 key, u128 goal, s32 approaches, f32 distance)
{
    AreaPath_construct(this, triangle, from, key, goal, approaches, distance);
}
inline Route::~Route() { AreaPath_destruct(this); }

/* The route that a process follows. */
struct RouteSlot {
    Route *route;

    RouteSlot() : route(0) {}
    explicit RouteSlot(Task::Later) {}
    ~RouteSlot() { delete route; }

    void set(Route *next)
    {
        Route *old = route;
        if (next != old) {
            delete old;
            route = next;
        }
    }
    void clear()
    {
        Route *old = route;
        if (old) {
            delete old;
            route = 0;
        }
    }
};

/* Plays one path sequence to its end. Meanwhile nothing else happens to the monkey: hits have no effect. */
struct SequenceProcess : Process {
    Body *body;                 /* 0x04 */
    simd::Octaword name;        /* 0x10 */
    SequencePlayer player;      /* 0x30 */
    bool started;               /* 0x34 */

    SequenceProcess(Body *body, const simd::Octaword &name) : body(body), name(name), started(false) {}
    virtual s32 onHit(Entity *, const Hit *) { return HIT_WITHOUT_EFFECT; }
    virtual void interact() {}
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish stop);
};

/*
 * The first process of the stages of its life that begin with a path sequence: it plays the sequence of the names that it has
 * got, until a trigger is set (byTrigger) or it is hit. Then it is a normal monkey, or it is blown away.
 */
struct PathSequenceProcess : StepProcess<PathSequenceProcess> {
    Task task;                  /* 0x10 */
    s32 byTrigger;              /* 0x18 */
    u8 blowup;                  /* 0x1C: 1: it is blown away then */
    PathSequence *idle, *escape; /* 0x20 */
    simd::Octaword sequence;    /* 0x30: played when it is let go */
    simd::Octaword trigger;     /* 0x50: set when it is hit */
    TriggerWatch watch;         /* 0x70 */
    bool released;              /* 0x74 */

    PathSequenceProcess(Body *body, s32 byTrigger, u8 blowup, PathSequence *init, PathSequence *idle, PathSequence *escape);
    virtual s32 onHit(Entity *source, const Hit *hit);
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32 gadget, Parry *undecided) { return task.startParry(gadget, undecided); }
    virtual s32 update(StopWish stop) { return updateStep<PathSequenceProcess>(step, this, task, stop); }

    s32 wait(StopWish stop);
    s32 playSequence(StopWish stop);
    s32 live(StopWish stop);
};

/* Runs away from the enemy, and does on the way what its table has for that (esc_event0, ...). */
struct FleeProcess : StepProcess<FleeProcess> {
    Task task;                  /* 0x10 */
    RouteSlot way;              /* 0x18 */
    Event *event;               /* 0x1C: what it does next */

    FleeProcess(Body *body);
    virtual s32 onHit(Entity *source, const Hit *hit) { return task.onHit(source, hit); }
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32 gadget, Parry *undecided) { return task.startParry(gadget, undecided); }
    virtual s32 update(StopWish stop);

    s32 run(StopWish stop);
    s32 act(StopWish stop);
};

/* Looks for an enemy: runs to random places within 20 of where it saw the enemy last. */
struct SearchProcess : Process {
    Body *body;                 /* 0x04 */
    Task task;                  /* 0x08 */
    RouteSlot way;              /* 0x10 */

    SearchProcess(Body *body) : body(body) {}

    virtual s32 onHit(Entity *source, const Hit *hit) { return task.onHit(source, hit); }
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32 gadget, Parry *undecided) { return task.startParry(gadget, undecided); }
    virtual s32 update(StopWish stop);
};

/* Nothing happens: it walks about, stops after a while, plays one of its idle motions and walks on. */
struct IdleProcess : StepProcess<IdleProcess> {
    Task task;                  /* 0x10 */
    LaterName motions[3];       /* 0x20: idle_anim0, idle_anim1, or the one for a gadget in its hand */
    s32 count;                  /* 0x80 */
    f32 remaining;              /* 0x84: seconds until it stops the next time */
    RouteSlot way;              /* 0x88 */

    IdleProcess(Body *body);
    virtual s32 onHit(Entity *source, const Hit *hit) { return task.onHit(source, hit); }
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish stop);

    s32 walk(StopWish stop);
    s32 halt(StopWish stop);
    s32 playMotion(StopWish stop);
    s32 startWalking(StopWish stop);
};

/* Goes to a place, from triangle to triangle. */
struct GoToProcess : Process {
    Body *body;                 /* 0x04 */
    Task task;                  /* 0x08 */
    simd::Vector goal;          /* 0x10 */
    u16 **goalTriangle;         /* 0x20 */
    bool once;                  /* 0x24: it ends when it is on the triangle of the goal */
    bool runs;                  /* 0x25 */
    RouteSlot way;              /* 0x28 */

    GoToProcess(Body *body, u128 place, bool once, bool runs);
    virtual s32 onHit(Entity *source, const Hit *hit) { return task.onHit(source, hit); }
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32 gadget, Parry *undecided) { return task.startParry(gadget, undecided); }
    virtual s32 update(StopWish stop);
};

}

#endif
