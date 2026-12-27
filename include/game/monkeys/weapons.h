#ifndef GAME_MONKEYS_WEAPONS_H
#define GAME_MONKEYS_WEAPONS_H

#include "game/monkeys/world.h"

/*
 * The processes with which a monkey uses a weapon. All begin by turning to the player and remember where the player is then:
 * they shoot at that place, not at the player. While they run, Body::attacks is set. Each has a row of monkeyweapon.exdb.
 */
namespace monkey {

/* What the processes of this file pass on in the same way. */
#define PASS_ON_TO_TASK \
    virtual s32 onHit(Entity *source, const Hit *hit) { return task.onHit(source, hit); } \
    virtual void interact() { task.interact(); } \
    virtual Parry *startParry(s32 gadget, Parry *undecided) { return task.startParry(gadget, undecided); }

/* A gun ("shoot") or a stun gun ("paralyzer"): one motion, in which the shots are spread over the time between two marks. */
struct ShootProcess : StepProcess<ShootProcess> {
    Task task;                  /* 0x10 */
    const WeaponConfig *config; /* 0x18 */
    u8 stuns;                   /* 0x1C */
    MotionMarks marks;          /* 0x20: 0: the first shot, 1: the last one */
    simd::Vector target;        /* 0x50 */
    f32 length;                 /* 0x60: of the motion, seconds */
    f32 time;                   /* 0x64: -1 before it begins */
    s32 shots;                  /* 0x68: made so far */

    ShootProcess(Body *body, const WeaponConfig *config, s32 stuns);
    PASS_ON_TO_TASK
    virtual s32 update(StopWish stop);

    s32 turn(StopWish stop);
    s32 shoot(StopWish stop);
};

/* A machine gun ("mgun"): raises it, fires while it swings from side to side, reloads and begins again. */
struct MachineGunProcess : StepProcess<MachineGunProcess> {
    Task task;                  /* 0x10 */
    const WeaponConfig *config; /* 0x18 */
    simd::Vector target;        /* 0x20 */
    f32 length;                 /* 0x30 */
    f32 time;                   /* 0x34 */
    s32 rounds;                 /* 0x38: how often it still fires (column iteration) */
    s32 shots;                  /* 0x3C: in this round */

    inline MachineGunProcess(Body *body, const WeaponConfig *config) NOT_INLINED;
    PASS_ON_TO_TASK
    virtual s32 update(StopWish stop);

    s32 turn(StopWish stop);
    s32 raise(StopWish stop);
    s32 fire(StopWish stop);
    s32 reload(StopWish stop);
    s32 lower(StopWish stop);
};

/* A grenade ("grenade"): one motion, the throw at its first mark. */
struct GrenadeProcess : StepProcess<GrenadeProcess> {
    Task task;                  /* 0x10 */
    const WeaponConfig *config; /* 0x18 */
    simd::Vector target;        /* 0x20 */
    f32 length;                 /* 0x30 */
    f32 throwTime;              /* 0x34 */
    f32 time;                   /* 0x38 */

    inline GrenadeProcess(Body *body, const WeaponConfig *config) NOT_INLINED;
    PASS_ON_TO_TASK
    virtual s32 update(StopWish stop);

    s32 turn(StopWish stop);
    s32 throwIt(StopWish stop);
};

/* A stone ("stone"): it can bend down for it first (column anim_begin). */
struct StoneProcess : StepProcess<StoneProcess> {
    Task task;                  /* 0x10 */
    const WeaponConfig *config; /* 0x18 */
    simd::Vector target;        /* 0x20 */
    f32 length;                 /* 0x30 */
    f32 throwTime;              /* 0x34 */
    f32 time;                   /* 0x38 */

    StoneProcess(Body *body, const WeaponConfig *config);
    PASS_ON_TO_TASK
    virtual s32 update(StopWish stop);

    s32 turn(StopWish stop);
    s32 pickUp(StopWish stop);
    s32 throwIt(StopWish stop);
};

/* Missiles that fly upwards and look for the player ("missile"): as many as the column iteration says, during one motion. */
struct MissileProcess : StepProcess<MissileProcess> {
    Task task;                  /* 0x10 */
    const WeaponConfig *config; /* 0x18 */
    f32 firstTime, interval;    /* 0x1C */
    f32 length;                 /* 0x24 */
    f32 time;                   /* 0x28 */
    s32 shots;                  /* 0x2C */

    MissileProcess(Body *body, const WeaponConfig *config) : StepProcess<MissileProcess>(body), task(0)
    {
        begin(&MissileProcess::launch);
        task.result = PROCESS_RUNS;
        this->config = config;
        time = -1.0f;
        shots = 0;
    }
    PASS_ON_TO_TASK
    virtual s32 update(StopWish stop);

    s32 launch(StopWish stop);
};

/* A banana skin behind it ("banana"): done in one frame. */
struct BananaProcess : Process {
    Body *body;                 /* 0x04 */
    const WeaponConfig *config; /* 0x08 */

    virtual s32 onHit(Entity *, const Hit *) { return HIT_UNDECIDED; }
    virtual void interact() {}
    virtual Parry *startParry(s32, Parry *undecided) { return undecided; }
    virtual s32 update(StopWish stop);
};

inline MachineGunProcess::MachineGunProcess(Body *body, const WeaponConfig *config) : StepProcess<MachineGunProcess>(body)
{
    begin(&MachineGunProcess::turn);
    this->config = config;
    time = -1.0f;
    rounds = (s32)config->iteration;
    shots = 0;
}

inline GrenadeProcess::GrenadeProcess(Body *body, const WeaponConfig *config) : StepProcess<GrenadeProcess>(body)
{
    begin(&GrenadeProcess::turn);
    this->config = config;
    time = -1.0f;
}

}

#endif
