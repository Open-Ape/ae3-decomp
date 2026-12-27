#ifndef GAME_BOSSES_WHITE_PARTS_H
#define GAME_BOSSES_WHITE_PARTS_H

/*
 * What the white boss is made of: classes that all bosses have as members. They belong to the files common, lists and camera; here
 * they stand as the compiler of the game saw them, with constructors, destructors and tables of virtual functions. Only
 * white.h includes this.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"

typedef VuFloats Vec;
using simd::Octaword;

/* A matrix as a member: its empty constructor is a function that is called. */
struct MatrixMember : WorldMatrix {
    MatrixMember() { Matrix_construct(this); }
};

/* ---- The model of a boss ----------------------------------------------------------------------------------------------- */

/* One motion of a model. The names in the first column are what the code of the boss plays. */
struct boss_MotionEntry {
    const char *name;       /* 0x00: "Taiki" */
    const char *motion;     /* 0x04: in the library of all motions: "bos_drg_taiki1_d_m" */
    const char *next;       /* 0x08: name of the motion that follows; 0 to stay */
    bool loops;             /* 0x0C */
};

/* A model with a skeleton and a table of motions: PuppetModel (boss_base.h) with the fields that the white boss uses. */
struct boss_Puppet {
    u8 pad00[0x50];
    u128 heading;           /* 0x50: where it looks */
    u8 pad60[0x80 - 0x60];
    u128 scale;             /* 0x80 */
    u8 pad90[0xAC - 0x90];
    bool castsShadow;       /* 0xAC: probably */
    u8 padAD[0xF0 - 0xAD];
    bool loops;             /* 0xF0: the motion that plays */
    u8 padF1;
    bool unknown_F2;        /* 0xF2: true for both parts of the dragon */
    u8 padF3[0x114 - 0xF3];
    f32 fadeSeconds;        /* 0x114: of the change to the next motion */
    u8 pad118[0x11D - 0x118];
    bool paused;            /* 0x11D: the motion stands still */
    u8 pad11E[0x180 - 0x11E];
    WorldMatrix matrix;     /* 0x180 */
    u8 pad1C0[0x1D0 - 0x1C0];
    f32 pairWeight;         /* 0x1D0: share of the second of two motions that play together, 0 to 1 */
    u8 pad1D4[0x1F0 - 0x1D4];

    boss_Puppet(Entity *owner, const Octaword &model, const boss_MotionEntry *motions, s32 count);
    boss_Puppet(Entity *owner, u128 position, u128 direction, const Octaword &model, const boss_MotionEntry *motions, s32 count);
};

/* The model of a boss under its longer name. */
static inline boss_Puppet *puppetOf(const boss_bossBase *object) { return (boss_Puppet *)object->model; }

/* ---- Effects and sounds that belong to an object and start and stop with it ------------------------------------------ */

struct boss_Attachment {
    char node[0x20];        /* 0x04: the point of the model where it is */
    WorldMatrix *offset;    /* 0x24: from there, if usesOffset is set */
    f32 delay;              /* 0x28: seconds until the start */
    boss_bossBase *owner;   /* 0x2C */
    s32 place;              /* 0x30: how it follows the owner: 0 not at all, 1 its position, 8 at the point of the model */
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

/* A running effect; both numbers are -1 for none. */
struct EffectHandle {
    s16 number, generation;

    enum Unset { UNSET };
    EffectHandle() : number(-1), generation(-1) {}
    EffectHandle(Unset) {}
    explicit EffectHandle(s32 both) : number(both), generation(both) {}
    EffectHandle(const EffectHandle &other) : number(other.number), generation(other.generation) {}
};

/* An effect, for example fx_bs1_DrgBreath. */
struct boss_Effect : boss_Attachment {
    Octaword name;          /* 0x40 */
    u128 position;          /* 0x60 */
    u128 direction;         /* 0x70 */
    u128 scale;             /* 0x80 */
    u128 matrix[4];         /* 0x90 */
    EffectHandle handle;    /* 0xD0: the running effect */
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

/* ---- Events --------------------------------------------------------------------------------------------------------------- */

/* While it runs, the rest of the game waits. */
struct ModelEvent {
    virtual ~ModelEvent() throw() {}
    virtual void begin();
    virtual bool isRunning();
};

/* The event of a demo. The dragon constructs one and never begins it. */
struct boss_DemoEvent : ModelEvent {
    u128 place[4];          /* 0x10: where the player stands afterwards */
    bool hasPlace;          /* 0x50 */
    bool keepsPlayer;       /* 0x51 */
    bool runs;              /* 0x52 */

    boss_DemoEvent();
};

/* ---- Energy and hits ----------------------------------------------------------------------------------------------------- */

/* The energy of a boss. It is kept under a name while the stage runs, so that a second attempt can go on with it. */
struct boss_Energy : boss_Part {
    f32 energy;             /* 0x04: at 0 the boss is beaten */
    f32 before;             /* 0x08: at the end of the last frame */
    f32 full;               /* 0x0C */
    const char *name;       /* 0x10 */
    bool isKept;            /* 0x14 */

    boss_Energy(struct boss_Dragon *owner);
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
    boss_ColorFlash(struct boss_Dragon *owner);
    virtual void unknown_00();
    ~boss_ColorFlash();
};

/* The last eight hits: the same blow touches a boss in several frames, but counts once. */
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

/* What a monkey is for the net and for the collection of monkeys. */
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

/* The stars over the head of a stunned monkey. */
struct boss_DizzyStars {
    s32 unknown_00;
    bool shows;             /* 0x04 */
    f32 time;               /* 0x08: seconds since the effect was started */
    boss_Effect effect;     /* 0x10 */

    boss_DizzyStars();
};

/* ---- Things that move or change by themselves ----------------------------------------------------------------------------- */

/* Mixes two palettes. */
struct ClutBlender {
    s32 unknown_00;
    struct { s32 number; void *data; } palette[2]; /* 0x04 */
    s32 current;            /* 0x14 */
    s32 texture;            /* 0x18 */

    ~ClutBlender();
};

/* Fades a texture to and fro through a list of palettes. */
struct boss_PaletteFade {
    void *skeleton;         /* 0x00 */
    ClutBlender blender;    /* 0x04 */
    u8 pad20[4];
    f32 position;           /* 0x24 */
    f32 period;             /* 0x28: seconds */
    f32 time;               /* 0x2C */
    const char **palettes;  /* 0x30 */
    s32 count;              /* 0x34 */
    bool active;            /* 0x38 */
    s32 mode;               /* 0x3C */

    boss_PaletteFade();
};

/* Turns something about its axis and lets it swell in the same rhythm (Pulse_update moves it on). */
struct boss_Spin {
    s32 state;              /* 0x00: 0 stands, 1 turns slowly, 2 turns fast for 1.5 seconds */
    f32 angle;              /* 0x04: radians */
    f32 scale;              /* 0x08 */
    f32 pulse;              /* 0x0C */
    f32 time;               /* 0x10: seconds */

    boss_Spin(struct boss_WindUpKey *owner);
};

/* Pushes another object and removes itself afterwards (boss::Drag). */
struct boss_Drag : Entity {
    struct { Entity *object; s32 generation; } target; /* 0x58 */
    s32 mode;               /* 0x60: 0 moves the target by velocity, which gets smaller */
    f32 time;               /* 0x64: seconds left */
    u8 pad68[8];
    simd::Vector velocity;  /* 0x70: units per second */
    simd::Vector destination; /* 0x80 */

    boss_Drag(Entity *target, s32 mode, f32 time);
    virtual ~boss_Drag() throw();
    virtual void preDraw();
    virtual void interact();
};

#endif
