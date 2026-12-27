#ifndef GAME_BOSSES_RED_PARTS_H
#define GAME_BOSSES_RED_PARTS_H

/*
 * What the red boss is made of: classes that all bosses have as members. They belong to the files common, lists and
 * camera; here they stand as the compiler of the game saw them, with constructors, destructors and tables of virtual
 * functions. Only the red boss includes this.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"

typedef VuFloats Vec;
using simd::Octaword;

extern "C" {
Octaword Octaword_fromText(const char *text);
void EntityHandle_destruct(void *handle);
void *EntityHandle_assign(void *handle, Entity *entity);
void boss_Stream_stop(struct boss_Stream *self);       /* stops the stream */
}

/* Points to an object and knows when it is gone. */
struct EntityHandle {
    Entity *entity;
    s32 serial;

    EntityHandle() : entity(0) {}
    ~EntityHandle() { EntityHandle_destruct(this); }
};

/* ---- Effects and sounds that belong to an object and start and stop with it -------------------------------------- */

struct boss_Attachment {
    char node[0x20];        /* 0x04: the point of the model where it is */
    const WorldMatrix *offset; /* 0x24 */
    f32 delay;              /* 0x28: seconds until the start */
    boss_bossBase *owner;   /* 0x2C */
    s32 place;              /* 0x30: how it follows the owner: 0 not at all, 8 at the point of the model */
    s32 ownerState;         /* 0x34 */
    bool usesOffset;        /* 0x38 */
    bool stopsWithIt;       /* 0x39 */
    bool runsWithoutOwner;  /* 0x3A */

    boss_Attachment();
    virtual void onStart();
    virtual void onStop();
    virtual void onUpdate(boss_bossBase *owner);
    virtual void onPreDraw(boss_bossBase *owner);
    virtual ~boss_Attachment() throw();
};

/* An effect, for example fx_bs5_exp1_m. */
struct boss_Effect : boss_Attachment {
    Octaword name;          /* 0x40 */
    u128 position;          /* 0x60 */
    u128 direction;         /* 0x70 */
    u128 scale;             /* 0x80 */
    u128 matrix[4];         /* 0x90 */
    s32 handle;             /* 0xD0: the running effect */
    s32 flags;              /* 0xD4: which of these values the running effect takes over */

    boss_Effect();
    virtual void onStart();
    virtual void onStop();
    virtual void onUpdate(boss_bossBase *owner);
    virtual void onPreDraw(boss_bossBase *owner);
    virtual ~boss_Effect() throw();
};

/* A sound or a voice. */
struct boss_Sound : boss_Attachment {
    Octaword name;          /* 0x40 */
    u128 position;          /* 0x60 */
    s32 id;                 /* 0x70 */
    f32 unknown_74;
    bool started;           /* 0x78 */
    bool atOwner;           /* 0x79: comes from the position of the owner; otherwise equally loud everywhere */
    bool shared;            /* 0x7A: a voice: of all sounds with this flag only one plays at a time */
    bool replaces;          /* 0x7B: a voice that ends the one before it instead of waiting */
    bool loops;             /* 0x7C */

    boss_Sound();
    virtual void onStart();
    virtual void onStop();
    virtual void onUpdate(boss_bossBase *owner);
    virtual void onPreDraw(boss_bossBase *owner);
    virtual ~boss_Sound() throw();
};

/* Shakes the picture up and down. */
struct boss_CameraShake : boss_Attachment {
    f32 height;             /* 0x3C: units */
    f32 swings;             /* 0x40 */
    f32 seconds;            /* 0x44 */
    f32 unknown_48;

    virtual void onStart();
    virtual void onStop();
    virtual void onUpdate(boss_bossBase *owner);
    virtual void onPreDraw(boss_bossBase *owner);
    virtual ~boss_CameraShake() throw() {}
};

/* ---- Events and streams ------------------------------------------------------------------------------------------ */

/* While it runs, the rest of the game waits. */
struct ModelEvent {
    virtual ~ModelEvent() throw() {}
    virtual void begin();
    virtual bool isRunning();
};

/* The event of a demo. */
struct boss_DemoEvent : ModelEvent {
    u128 place[4];          /* 0x10: where the player stands afterwards */
    bool hasPlace;          /* 0x50 */
    bool keepsPlayer;       /* 0x51 */
    bool runs;              /* 0x52 */

    boss_DemoEvent();
};

/* Music or speech that is read from the disc while it plays. */
struct boss_Stream {
    s32 number;             /* -1 for none */
    f32 time;               /* seconds since it began */

    boss_Stream() : number(-1), time(0.0f) {}
    ~boss_Stream() { boss_Stream_stop(this); }
};

/* Plays a motion of the stage without a model. */
struct boss_Motion {
    Octaword name;
    bool ended;             /* 0x20 */
    f32 time;               /* 0x24: seconds */

    boss_Motion();
};

/* Moves the camera along motions, one after the other. */
struct boss_Util_MotionCamera : Entity {
    u8 pad58[0x60 - 0x58];
    boss_Motion motion;     /* 0x60 */
    u128 place[4];          /* 0x90 */
    s32 track;              /* 0xD0 */
    bool ended;             /* 0xD4: the last motion is over */
    bool advanced;          /* 0xD5 */
    bool usesZoom;          /* 0xD6 */
    const char **motions;   /* 0xD8 */
    s32 count;              /* 0xDC */
    s32 index;              /* 0xE0 */

    boss_Util_MotionCamera(const char **motions, s32 count, const char *track);
    boss_Util_MotionCamera(const char *motion, const char *track);
    virtual ~boss_Util_MotionCamera() throw();
    virtual void update();
};

/* ---- Parts: the boss moves them on with each update -------------------------------------------------------------- */

/* A push that runs out: after a hit the boss slides back and slows down. */
struct boss_Push : boss_Part {
    f32 time;               /* 0x04: seconds left */
    Vec direction;          /* 0x10 */
    u128 step;              /* 0x20: the way of this frame */
    u128 turn[4];           /* 0x30 */
    f32 speed;              /* 0x70: units per second */

    boss_Push();
    virtual void update();
};

/* A number that moves to its target at a constant speed. */
struct boss_FloatSlide : boss_Part {
    f32 value;              /* 0x04 */
    f32 time;               /* 0x08: seconds left */
    f32 target;             /* 0x0C */
    f32 speed;              /* 0x10: per second */

    /* matching device: gets the owner and reaches its own fields through it, for the addresses in the constructor of the
     * owner. */
    boss_FloatSlide(struct boss_Red *owner);
    boss_FloatSlide(struct boss_Fart *owner);
    virtual void update();
};

/* The same for a position. */
struct boss_VectorSlide : boss_Part {
    u128 value;             /* 0x10 */
    f32 time;               /* 0x20: seconds left */
    u128 target;            /* 0x30 */
    u128 speed;             /* 0x40: per second */

    boss_VectorSlide();
    virtual void update();
};

/* The energy of a boss. It is kept under a name while the stage runs, so that a second attempt can go on with it. */
struct boss_Energy : boss_Part {
    f32 energy;             /* 0x04: below 0 the boss is beaten */
    f32 before;             /* 0x08: at the end of the last frame */
    f32 full;               /* 0x0C */
    const char *name;       /* 0x10 */
    bool isKept;            /* 0x14 */

    boss_Energy(struct boss_Red *owner);    /* matching device: as boss_FloatSlide */
    virtual void update();
    virtual ~boss_Energy() throw();
};

/* The colors that the model runs through after a hit. */
struct boss_ColorFlashBase {
    u128 color;             /* 0x10 */
    const void *colors;     /* 0x20: with their times; 0 if it does not flash */
    s32 loops;              /* 0x24 */
    f32 strength;           /* 0x28 */
    f32 rate;               /* 0x2C */
    s32 index;              /* 0x30 */
    s32 tick;               /* 0x34 */
    void *skeleton;         /* 0x38: of the model that changes its color */

    virtual void unknown_00();
};

struct boss_ColorFlash : boss_ColorFlashBase {
    boss_ColorFlash(struct boss_Red *owner); /* matching device: as boss_FloatSlide */
    virtual void unknown_00();
    ~boss_ColorFlash();
};

/* ---- Hits -------------------------------------------------------------------------------------------------------- */

/* The last eight hits that the boss took: the same blow touches it in several frames, but counts once. */
struct boss_HitHistory {
    Hit hit[8];
    s32 next;               /* 0x280: the place for the next hit */

    boss_HitHistory();

    void add(const Hit &newHit)
    {
        s32 now = next;
        s32 slot = next;
        next = now == 7 ? 0 : now + 1;
        hit[slot] = newHit;
    }
};

/* The hits that a boss deals in this frame: added by update, delivered by interact. */
struct boss_HitList {
    s32 count;
    bool hit;               /* 0x04: the player was hit */
    u8 request[8][0x80] __attribute__((aligned(16))); /* 0x10 */

    boss_HitList();
};

/* The shapes of a boss that others can hit in this frame. */
struct boss_ShapeList {
    s32 count;
    u8 shape[8][0x90] __attribute__((aligned(16)));   /* 0x10 */

    boss_ShapeList();
};

/* What a boss does when it is hit. */
struct boss_HitListener {
    virtual void onHitEffect();         /* 0x00: every hit */
    virtual void onDamage(f32 power);   /* 0x04: every hit */
    virtual void onSmallFlinch();       /* 0x08: power from 5 to 14 */
    virtual void onFlinch();            /* 0x0C: power from 5 to 14 */
    virtual void onInterrupt();         /* 0x10: every hit while flinches is on, except within a series */
    virtual void onKnockDown();         /* 0x14: power from 14, or a series of hits with 10 together */
    virtual void onStrongHit();         /* 0x18: power from 5, or such a series */
};

/* Collects what the hits of one frame do to a boss, and tells its listener. */
struct boss_HitReaction : boss_Part {
    bool damage, smallFlinch, hitEffect, interrupt, strongHit, flinch, knockDown;
    bool flinches;          /* 0x0B: off while an attack cannot be interrupted */
    bool addsUp;            /* 0x0C: hits close together count as one */
    f32 sum;                /* 0x10: power of the hits of this series */
    f32 power;              /* 0x14: of the last hit */
    f32 unknown_18;
    f32 seriesTime;         /* 0x1C: seconds until the series ends */

    boss_HitReaction();
    virtual void update();
};

/* What the monkey under the helmet is for the net and for the collection of monkeys. */
struct boss_MonkeyPart {
    virtual void *getProfile() = 0;         /* 0x00: its row of monkeyprofile.exdb */
    virtual s32 getMonkeyValue04() = 0;     /* 0x04 */
    virtual f32 getMonkeyValue08() = 0;     /* 0x08 */
    virtual f32 getMonkeyValue0C() = 0;     /* 0x0C */
    virtual void followNet(u128 key, const WorldMatrix *net) = 0; /* 0x10: the net moves the caught monkey */
    virtual void onMonkey14() = 0;          /* 0x14 */
    virtual s32 getMonkeyValue18() = 0;     /* 0x18 */
    virtual void onMonkey1C() = 0;          /* 0x1C */
    virtual void onCaught() = 0;            /* 0x20 */
};

/* Told when the player loses energy. */
struct boss_PlayerListener {
    virtual void onPlayerHurt();            /* 0x00 */
    virtual void onPlayerBeaten();          /* 0x04 */
};

/* The energy of the player in the last frame, to notice that it went down. */
struct boss_PlayerEnergy {
    f32 energy;

    boss_PlayerEnergy();
};

/* ---- What stands on the head ------------------------------------------------------------------------------------- */

/* The lamp on the helmet: blue, yellow below 66 % of the energy, red below 33 %. */
struct boss_Lamp {
    s32 color;
    s32 unknown_04;
    PuppetModel *model;     /* 0x08 */
    bool removed;           /* 0x0C */
    boss_Effect red;        /* 0x10 */
    boss_Effect yellow;     /* 0xF0 */
    boss_Effect blue;       /* 0x1D0 */

    boss_Lamp();
};

/* The stars over the head of the beaten boss. */
struct boss_DizzyStars {
    s32 unknown_00;
    bool shows;             /* 0x04 */
    f32 time;               /* 0x08: seconds since the effect was started */
    boss_Effect effect;     /* 0x10 */

    boss_DizzyStars();
};

#endif
