#ifndef GAME_MONKEYS_MONKEY_H
#define GAME_MONKEYS_MONKEY_H

#include "game/monkeys/model.h"
#include "game/monkeys/names.h"
#include "game/monkeys/process.h"

struct MonkeyEntity;

namespace monkey {

struct PathSequence;
struct Event;

extern "C" s32 monkey_parryMagic;    /* 0x12345678 */

/*
 * How a monkey gets out of a blow. The monkey makes this object when the player strikes at it (Process::startParry), the
 * player answers in it with the way that fits to the blow (CatchTarget_Monkey_answerParry), and both play the motions for it.
 */
enum ParryWay {
    PARRY_LEAPFROG = 2,         /* jumps over the player */
    PARRY_BACKFLIP = 3,         /* a somersault to behind the player */
    PARRY_SPIN = 4,
    PARRY_MISSILE = 5,          /* dives through between the legs */
    PARRY_SLIP = 6,
    PARRY_STUMBLE = 7,
    PARRY_COUNTER = 8,          /* spins and then strikes back */
    PARRY_COUNTER_MAD = 9       /* the same, stronger */
};

struct Parry {
    s32 magic;                  /* 0x00: monkey_parryMagic; 0 after the end */
    bool open;                  /* 0x04: the player has not answered yet */
    s32 way;                    /* 0x08: ParryWay, 0 until the player answers */
    simd::Vector target;        /* 0x10: where the monkey shall land; from the player */

    ~Parry() { magic = 0; }
};

/*
 * What a monkey gives to other objects that ask for its part "monkey": the net asks what it caught, the radar where a monkey
 * looks. DummyMonkeyEntity and the bosses that are monkeys give the same.
 */
struct MonkeyPart {
    MonkeyEntity *owner;

    MonkeyPart(MonkeyEntity *owner) : owner(owner) {}
    virtual const Profile *getProfile();
    virtual s32 getMood();
    virtual f32 getSightDistance();     /* how far it notices the player, as they move now */
    virtual f32 getSightAngle();        /* in radians */
    virtual void setHold(u128 name, const Matrix *matrix);
    virtual void threaten();            /* the player strikes at it */
    virtual Parry *startParry(s32 gadget);
    virtual void hold();                /* the net has it: it stops doing what it did */
    virtual void capture(s32 way, const Matrix *place); /* the player holds it up: it says goodbye and is gone */
};

struct Hits;
extern "C" {
void boss_HitHistory_construct(Hits *self);                     /* its constructor */
bool boss_HitHistory_isNew(const Hits *self, const Hit *hit); /* no hit in the list has the same serial */
}

/* Reads all of the hit before it writes. */
static inline void copyHit(Hit *to, const Hit *from)
{
    const s128 *in = (const s128 *)from;
    s128 a = in[0], b = in[1], c = in[2], d = in[3], e = in[4];
    s128 *out = (s128 *)to;
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
    out[4] = e;
}

/* The last eight hits, so that one blow counts once. */
struct Hits {
    Hit entry[8];
    s32 next;

    Hits() { boss_HitHistory_construct(this); }
};

}

/* A monkey as an object of the game world. What it does is decided by its process. */
struct MonkeyEntity : Entity {
    monkey::MonkeyPart part;    /* 0x58 */
    monkey::Body *body;         /* 0x60: 0 after the monkey is gone */
    monkey::Process *process;   /* 0x64: the first process, base_process in its table */
    void *hitTable;             /* 0x68: what each kind of hit does to a monkey */
    monkey::Hits hits;          /* 0x70 */

    MonkeyEntity(const simd::Octaword &name, const simd::Octaword &process, simd::Vector position, simd::Vector direction,
                 s32 mesh, const char *init, const char *idle, const char *escape);
    virtual ~MonkeyEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    void free();
};                              /* 0x300 */

namespace monkey {

extern "C" {
/*
 * Makes the monkey with this name (a row of monkeyprofile.exdb), unless the player has caught it already: then the result is
 * 0. mesh is the number of the surface that it walks on. init, idle and escape are names of path sequences (path_sequence.cpp)
 * for the first moments, for the time in which nothing happens and for its flight; 0 stands for "<name>_init", "<name>_idle"
 * and "<name>_esc", an empty text for none.
 */
MonkeyEntity *MonkeyEntity_create(const simd::Octaword &name, simd::Vector position, simd::Vector direction, s32 mesh,
                                  const char *init, const char *idle, const char *escape);
/* The same with another first process than that of its table. */
MonkeyEntity *MonkeyEntity_createWithProcess(const simd::Octaword &name, const simd::Octaword &process, simd::Vector position,
                                             simd::Vector direction, s32 mesh, const char *init, const char *idle,
                                             const char *escape);
/* The path sequence of a monkey for one of the three occasions: "init", "idle", "esc". */
PathSequence *monkeyPath_find(const char *occasion, const simd::Octaword &monkeyName, const char *name);
/* The process that gets out of a blow, as the player answers in parry. */
Process *monkeyProcess_createParry(Body *body, Parry *parry);
/* Empty: probably a check of magic that is not in the finished game. */
void monkeyParry_check(Parry *parry);

/* create_action.cpp */
/*
 * The first process of a monkey, by name: "default", "outlaw", "santa", ... An empty name stands for the column base_process
 * of its table. init, idle and escape are the path sequences for the three occasions, 0 for none.
 */
Process *monkeyProcess_createBase(const simd::Octaword &name, const Profile *profile, Body *body, PathSequence *init,
                                  PathSequence *idle, PathSequence *escape);
/* What a monkey does for an event of its table (attack.cpp). */
Process *monkeyProcess_createEvent(Body *body, Event *event);
/* The same by the columns event_type and action_config. */
Process *monkeyProcess_createAction(Body *body, const simd::Octaword &type, const simd::Octaword &config);
/* The monkey sees the girl among the two players and falls for her (option "charm"). */
Process *monkeyProcess_createCharmed(Body *body);

/* caught.cpp */
Process *monkeyProcess_createHeld(Body *body);
Process *monkeyProcess_createCaptured(Body *body, s32 way, const Matrix *place);
}

}

#endif
