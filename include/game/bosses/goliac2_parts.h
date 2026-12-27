#ifndef GAME_BOSSES_GOLIAC2_PARTS_H
#define GAME_BOSSES_GOLIAC2_PARTS_H

/*
 * What the classes of goliac2.h are made of: classes that all bosses have as members. They belong to the files common, lists
 * and camera; here they stand as the compiler of the game saw them, with constructors, destructors and tables of virtual
 * functions. Only goliac2.h includes this.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"

typedef VuFloats Vec;
using simd::Octaword;

extern "C" {
Octaword Octaword_fromText(const char *text);
void boss_Stream_stop(struct boss_Stream *self);       /* stops the stream */
void ClutBlender_destruct(void *blender) throw();          /* the destructor of ClutBlender */
}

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
    boss_Motion(const char *name);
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

/* ---- Flash and keys ---------------------------------------------------------------------------------------------- */

/* Colors that a model runs through after a hit. */
struct boss_ColorFlashBase {
    u128 color;             /* 0x10 */
    const void *colors;     /* 0x20: with their times; 0 if it does not flash */
    s32 loops;              /* 0x24 */
    f32 strength;           /* 0x28 */
    f32 rate;               /* 0x2C */
    s32 index;              /* 0x30 */
    s32 time;               /* 0x34 */

    boss_ColorFlashBase() : colors(0), loops(1), strength(1.0f), rate(1.0f), index(0), time(0) { (s128 &)color = 0; }
    virtual ~boss_ColorFlashBase() throw();
};

/* The same with the model that changes its color. */
struct boss_ColorFlash : boss_ColorFlashBase {
    void *skeleton;         /* 0x38 */

    boss_ColorFlash() : skeleton(0) {}
    virtual ~boss_ColorFlash() throw();
};

/* A key that winds something up: it turns and beats; after a hit it spins for a moment. */
struct boss_Spinner {
    s32 state;              /* 0: still, 1: turns slowly, 2: spins fast for 1.5 seconds */
    f32 angle;              /* radians */
    f32 scale;
    f32 pulse;              /* 0 to 1 */
    f32 time;               /* seconds */

    boss_Spinner(struct boss_WeakPointGoli2 *owner);
};

/* A texture of a model that fades through a list of palettes: lights and eyes that glow. */
struct boss_PaletteFade {
    u32 data[0x10];         /* 0x04: a ClutBlender */

    boss_PaletteFade();
    ~boss_PaletteFade() { ClutBlender_destruct(data + 1); }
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

/* ---- Models ---------------------------------------------------------------------------------------------------------- */

/* A motion of a model: boss_Puppet_play plays it by its first name. */
struct boss_MotionEntry {
    const char *name;
    const char *motion;     /* in the library of all motions */
    const char *next;       /* what follows it; 0 if nothing does */
    bool loops;
};

extern "C" void Puppet_destruct_base(PuppetModel *model) throw();     /* the destructor of a model */

/* A model with a table of motions; PuppetModel (boss_base.h) with more names. */
struct boss_Puppet : PuppetModel {
    u8 pad1C0[0x1F0 - 0x1C0];

    /* these stand between scale and matrix, and behind matrix */
    bool &castsShadow() { return *((bool *)this + 0xAC); }      /* probably */
    f32 &shadowSize() { return *(f32 *)((u8 *)this + 0xB0); }   /* probably */
    f32 &shadowHeight() { return *(f32 *)((u8 *)this + 0xB4); } /* probably */
    bool &unknown_A1() { return *((bool *)this + 0xA1); }
    bool &paused() { return *((bool *)this + 0x11D); }
    f32 &fadeSeconds() { return *(f32 *)((u8 *)this + 0x114); } /* from one motion to the next */
    f32 &pairWeight() { return *(f32 *)((u8 *)this + 0x1D0); }  /* of the second of two motions, 0 to 1 */
    bool &unknown_176() { return *((bool *)this + 0x176); }

    boss_Puppet(Entity *owner, const Octaword &name, const boss_MotionEntry *motions, s32 count);
    ~boss_Puppet() throw() { Puppet_destruct_base(this); }
};

#endif
