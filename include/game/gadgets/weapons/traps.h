#ifndef GAME_GADGETS_WEAPONS_TRAPS_H
#define GAME_GADGETS_WEAPONS_TRAPS_H

/*
 * The five weapons that are no plain shots: ShockWave (a ring that grows along the ground), BananaTrap (a banana skin that
 * waits for the player), Paralyzer (four hearts that stop the player), ReturnBullet (follows its target and can be thrown
 * back) and Exploade (a blast). The class names are the original ones.
 */

#include "game/gadgets/weapons/common.h"

/* ---- What only these weapons need ---- */

/* The last eight hits that an object took. A blow that comes again in the next frame has the same serial and is found here, so
 * it counts only once. In a new history all eight are empty hits with serials of their own. */
struct HitHistory {
    enum { LENGTH = 8 };

    Hit hits[LENGTH];
    s32 next;                       /* 0x280: the oldest one, which the next hit replaces */

    HitHistory();
};                                  /* 0x290 */

/* A Hit with all its values. */
struct NewHit : Hit {
    NewHit(u128 way, u128 place, f32 damage, u128 attribute, s64 number)
    {
        (u128 &)direction = way;
        (u128 &)position = place;
        power = damage;
        kind = attribute;
        serial = number;
    }
};

/* matching device: Octaword_fromText with this type for the result. */
#define textOf(text) (((TextCopy (*)(const char *))Octaword_fromText)(text))

/* A place in a list of touched shapes. */
template <typename Item>
struct ShapeIterator {
    Item *current;

    explicit ShapeIterator(Item *const &item) : current(item) {}
    Item *const &base() const { return current; }
    ShapeIterator &operator++() { ++current; return *this; }
    ShapeIterator operator+(const s32 &count) const { return ShapeIterator(current + count); }
    Item &operator*() const { return *current; }
};

template <typename Item>
inline bool operator!=(const ShapeIterator<Item> &a, const ShapeIterator<Item> &b) { return a.base() != b.base(); }

template <typename Item>
inline s32 operator-(const ShapeIterator<Item> &a, const ShapeIterator<Item> &b) { return a.base() - b.base(); }

/* The memory of such a list. */
struct ShapeMemory {
    ShapeHit *first, *last, *limit;

    static inline void freeItems(ShapeHit *items, u32 count) NOT_INLINED;
};

/* A list of touched shapes that grows as needed. In the original it is a std::vector<ShapeHit>; the functions here do what
 * those of the library do and are kept apart from each other in the same way. */
struct ShapeHits : ShapeMemory {
    typedef ShapeIterator<ShapeHit> Iterator;
    typedef ShapeIterator<const ShapeHit> ConstIterator;
    /* matching device: the library tells its variants apart by an empty argument. */
    struct Tag {};

    Iterator begin() { return Iterator(first); }
    Iterator end() { return Iterator(last); }
    ConstIterator begin() const { return ConstIterator(first); }
    ConstIterator end() const { return ConstIterator(last); }
    u32 size() const { return u32(end() - begin()); }
    const ShapeHit &operator[](u32 index) const { return *(begin() + index); }
    inline void push_back(const ShapeHit &item) NOT_INLINED;
    /* Puts an item in front of another one; when the list is full, everything moves to a place of twice the size. Compiled with
     * the library, src/lib/libstdcxx-3.2. */
    void insert(Iterator place, const ShapeHit &item);

    static inline void destroy(ShapeHit *from, ShapeHit *to, Tag) NOT_INLINED;
    static inline void destroy(Iterator from, Iterator to, Tag) NOT_INLINED;
    static inline Iterator copy(Iterator from, Iterator to, Iterator out, Tag) NOT_INLINED;
};

/* Draws lines and spheres for tests. */
struct DebugDraw {
    void *unknown_00;
    u8 unknown_04[0x1C];

    DebugDraw();
};

struct Puppet;

/* Gets what happens to the motion of a puppet. */
struct PuppetListener {
    virtual void virtual_00(Puppet *puppet);    /* 0x00: not called by Puppet_updateLayer */
    virtual void onMotionEnd(Puppet *puppet);   /* 0x04: the motion has come to its end; it may start again */
    virtual void onMotionOver(Puppet *puppet);  /* 0x08: it has played as often or as long as its settings say */
    virtual void onCommand(Puppet *puppet, s32 count, char **words);    /* 0x0C: a command in the settings of a motion */
};

/* A model with a skeleton and motions. The class belongs to the area models. */
struct Puppet {
    u8 unknown_000[0x10];
    PuppetListener *listener;       /* 0x010: or 0 */
    u8 unknown_014[0x98];
    bool hasShadow;                 /* 0x0AC: Puppet_preDraw enters a shadow */
    u8 unknown_0AD[0x43];
    bool motionRepeats;             /* 0x0F0: the motion starts again at its end */
    u8 unknown_0F1[0x8F];

    Puppet(Entity *owner, u128 position, u128 direction, const TextCopy &model, const TextCopy &motion);
    ~Puppet();
};                                  /* 0x180 */

/* What the player gives to others for the part "player". */
struct PlayerPart {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    /* 0x10: on 1 holds the player (the action "Holding"), on 0 lets the player go. The player gets 30 points per second and one
     * more for certain inputs of the controller (StruggleCounter_update), and is free with releasePoint points; 0 is for ever. look: 2
     * adds an effect. Returns 1 if it worked, 0 for example if the player is held already or cannot be hurt just now. */
    virtual s32 hold(s32 on, s32 look, s32 releasePoint);
};

/* A test whether the line between two points crosses the ground, a wall or the ceiling: WallHit without a radius. */
struct WallLineHit {
    u128 point, normal;
    s32 unknown_20, unknown_24, surface;
    u8 found;                       /* 0x2C */

    WallLineHit(u128 from, u128 to, Entity *ignored, s32 kind, u8);
};

extern "C" {
s32 isPlayer(Entity *);
Entity *getPlayer();
void EntityHandle_assign(EntityHandle *, Entity *);
s32 boss_HitHistory_isNew(const HitHistory *, const Hit *); /* the hit is none of the last eight */

/* Enters a shape of an object for this frame: a flat disc, probably, whose axis is given. */
void collision_addCapsule(u8 kinds, Vector center, f32 radius, u128 axis, Entity *object, s32 shape);

void Puppet_show(Puppet *, s32 visible);
void Puppet_setPosition(Puppet *, const u128 *position);
void Puppet_setDirection(Puppet *, Vector direction);
/* Starts a motion. 0: there is none of this name, or it plays already and again is false. */
s32 Puppet_setMotion(Puppet *, const simd::Octaword &motion, u8 again, u32 layer, f32 time);
void Puppet_applyMotions(Puppet *);                       /* moves the skeleton to where the motions are now */
f32 Puppet_getMotionLength(Puppet *, s32, s32 layer);        /* length of the motion in seconds */
void Puppet_update(Puppet *);                       /* one frame of the motions */
void Puppet_preDraw(Puppet *);                       /* before it is drawn: its place, shadow and visibility */

Matrix *Matrix_makeView(Matrix *out, u128 eye, u128 target, u128 up);     /* the view from one point to another */
Matrix *Matrix_invert(Matrix *out, const Matrix *in);                   /* the inverse matrix */

extern u8 preference_hideAll;                               /* the debug display is switched off */
extern u8 preference_boss_debug;                               /* the debug display of hits is switched on */
extern u128 D_00649110;                             /* a color */
void DbgDraw_addCylinder(DebugDraw *, const Matrix *place, u128 color, s32);              /* a disc or cylinder of radius 1 */
void DbgDraw_addSphere(DebugDraw *, Vector center, u128 color, s32, f32 radius);          /* a sphere */
}

/* matching device: functions of common.h, called with vectors as 128-bit numbers or with another type for a name. Only the
 * order in which the arguments get into their registers changes. */
typedef u128 (*AimCall)(Entity *target, u128 from);
typedef Matrix (*FacingCall)(u128 direction);
typedef s32 (*SoundCall)(u128 position, const simd::Octaword &sound);
typedef void (*EffectCall)(EffectNumber *out, u128 position, const simd::Octaword &effect, u128 direction, f32 size);

/* Octaword_fromText for a place in memory of any type. */
static inline void nameFromText(void *out, const char *text)
{
    ((void (*)(void *, const char *))Octaword_fromText)(out, text);
}

static inline bool isDebugDrawOn() { return preference_boss_debug && !preference_hideAll; }

/* The one DebugDraw that this file and others use. */
inline DebugDraw &debugDraw()
{
    static DebugDraw draw;
    return draw;
}

/* An empty list. This and the next two are macros, because the compiler has to see every field as an offset from the object
 * that the list is in. */
#define CLEAR_SHAPE_HITS(hits) \
    do { \
        (hits).first = 0; \
        (hits).last = 0; \
        (hits).limit = 0; \
    } while (0)

/* Takes everything out of a list. */
#define REMOVE_SHAPE_HITS(hits) \
    do { \
        ShapeHits::Iterator from((hits).first), to((hits).last); \
        ShapeHits::Iterator rest(ShapeHits::copy(to, to, from, ShapeHits::Tag())); \
        ShapeHits::destroy(rest, ShapeHits::Iterator((hits).last), ShapeHits::Tag()); \
        (hits).last = (hits).last - (to - from); \
    } while (0)

/* The destructor of a list. */
#define DESTRUCT_SHAPE_HITS(hits) \
    do { \
        ShapeHits::destroy((hits).first, (hits).last, ShapeHits::Tag()); \
        ShapeHit *items = (hits).first; \
        ShapeMemory::freeItems(items, (hits).limit - items); \
    } while (0)

/* ---- Vectors ---- */

/* One of the four numbers of a vector, to read and to change.
 * matching device: the original shifts the vector by a number of bytes that it calculates. The place is kept in memory; whether
 * its fields are const decides in which order they are stored. */
static inline f32 numberIn(const u128 &vector, s32 index)
{
    u128 shifted;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector));
    return getX((Vector)shifted);
}

struct NumberAt {
    u128 *vector;
    s32 index;
    u8 unknown_08[8];

    operator f32() const { return numberIn(*vector, index); }
};

struct NumberFrom {
    const u128 *vector;
    const s32 index;

    NumberFrom(const Vector *from, s32 number) : vector((const u128 *)from), index(number) {}
    operator f32() const { return numberIn(*vector, index); }
};

struct NumberTo {
    u128 *const vector;
    const s32 index;

    NumberTo(Vector *to, s32 number) : vector((u128 *)to), index(number) {}
    void operator=(f32 value) const
    {
        u128 &target = *vector;
        target = simd_Vector_with(target, index, value);
    }
};

/* An effect that runs, as far as it is known here. */
struct EffectPlace {
    VectorWords x, y, z;            /* the rows of its matrix */
    u128 position;
    u128 size;
};

/* ---- ShockWave ---- */

/* One row of w_shockwave.exdb. */
struct ShockWaveParams {
    simd::Octaword name;
    simd::Octaword damageAttrib;    /* 0x20: the first half is Hit::kind */
    simd::Octaword effect;          /* 0x40: or empty */
    simd::Octaword object;          /* 0x60: its model, or empty */
    f32 damage;                     /* 0x80 */
    f32 endInnerRate;               /* 0x84: radius of the hole / outer radius at the end: 1 is a line, 0 a full disc */
    f32 endScale;                   /* 0x88: radius */
    f32 lifeTime;                   /* 0x8C: seconds */
    f32 startInnerRate;             /* 0x90: the same at the beginning */
    f32 startScale;                 /* 0x94: radius */
};                                  /* 0xA0 */

/* The two shapes of a ShockWave. */
enum ShockWaveShape {
    WAVE_HOLE = 0,
    WAVE_DISC = 1                   /* the ring with its hole */
};

/* A flat ring that grows evenly from one size to another and vanishes at its full size. In every frame it hits everybody who
 * touches the ring; who also touches the hole is spared. */
struct ShockWave : Entity {
    f32 time;                       /* 0x58: seconds */
    f32 duration;                   /* 0x5C */
    f32 startRadius, endRadius;     /* 0x60 */
    f32 startRate, endRate;         /* 0x68 */
    f32 innerRadius, outerRadius;   /* 0x70: now */
    f32 rate;                       /* 0x78: innerRadius / outerRadius */
    f32 damage;                     /* 0x7C */
    bool unknown_80;
    Vector location;                /* 0x90 */
    Entity *source;                 /* 0xA0: who made it; it does not hit him */
    s64 serial;                     /* 0xA8: not used: every hit gets a number of its own */
    simd::Octaword damageAttrib;    /* 0xB0 */
    simd::Octaword effectName;      /* 0xD0: not read here */
    ShapeHits inner, outer;         /* 0xF0: what touched the hole, and what touched the whole disc, in this frame */
    ModelObject *model;             /* 0x108: or 0 */
    EffectNumber effect;            /* 0x10C */

    inline ShockWave(const simd::Octaword &name, const char *kind, u128 place, Entity *maker) NOT_INLINED;
    inline virtual ~ShockWave() throw();
    inline virtual void onKill();
    inline virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    inline virtual void preDraw();
    inline virtual void draw();
    inline virtual void interact();
    inline virtual void update();
    inline bool contains(const ShapeHits &hits, Entity *entity, s32 shape) NOT_INLINED;
    inline void release() __attribute__((always_inline));
};                                  /* 0x110 */

/* ---- BananaTrap ---- */

/* One row of w_bananaTrap.exdb. */
struct BananaTrapParams {
    simd::Octaword name;
    simd::Octaword animation;       /* 0x020: not used, as the other columns without a comment */
    simd::Octaword effHit;          /* 0x040: the player slips */
    simd::Octaword effLaunch;       /* 0x060 */
    simd::Octaword effMark;
    simd::Octaword effMiss;
    simd::Octaword effTrail;
    simd::Octaword model;
    simd::Octaword seHit;           /* 0x100 */
    simd::Octaword seLaunch;        /* 0x120 */
    simd::Octaword seMark;
    simd::Octaword seTrail;
    f32 velHMax, velHMin;           /* 0x180: speed along the direction of the throw, units per second */
    f32 velHYaw;                    /* 0x188: it flies up to this angle to either side, radians */
    f32 velVMax, velVMin;           /* 0x18C: speed upwards */
    f32 collisionRadius;            /* 0x194: how near the player must come */
    f32 gravity;                    /* 0x198: units per second each second */
    f32 life;                       /* 0x19C: seconds */
    f32 scale;                      /* 0x1A0: of the effects */
    f32 shadowRadius;               /* 0x1A4 */

    inline BananaTrapParams() NOT_INLINED;
} __attribute__((aligned(16)));     /* 0x1B0 */

enum BananaTrapPhase {
    TRAP_FALLS = 0,
    TRAP_WAITS = 1,                 /* on the ground */
    TRAP_SLIPS = 2                  /* the player stepped on it: its motion plays, then it goes */
};

/* A banana skin that is thrown, falls to the ground and waits there for the player, who slips on it. */
struct BananaTrap : Entity, PuppetListener {
    Vector location;                /* 0x060 */
    Vector velocity;                /* 0x070: units per second */
    Vector acceleration;            /* 0x080 */
    BananaTrapParams *params;       /* 0x090 */
    BananaTrapParams *ownParams;    /* 0x094: a copy that others may change, made by the first query; or 0 */
    WeaponLink link;                /* 0x098 */
    Vector rotation[4];             /* 0x0B0: a matrix */
    Entity *source;                 /* 0x0F0: who threw it */
    s32 unknown_0F4;
    Puppet *puppet;                 /* 0x0F8 */
    bool finished;                  /* 0x0FC: the next update removes it */
    f32 timeLeft, lifetime;         /* 0x100: seconds */
    u8 unknown_108[8];
    s32 blinkUpdates;               /* 0x110: counts the updates in the second half of its life, in which it blinks */
    s32 unknown_114;
    s32 phase;                      /* 0x118: BananaTrapPhase */
    s64 serial;                     /* 0x120: of its hits */

    inline BananaTrap(const simd::Octaword &name, const char *kind, u128 place, u128 direction, Entity *thrower) NOT_INLINED;
    inline virtual ~BananaTrap() throw();
    inline virtual void *query(u128 part);
    inline virtual void onKill();
    inline virtual void preDraw();
    inline virtual void interact();
    inline virtual void update();
    inline virtual void onMotionEnd(Puppet *puppet);    /* 0x2C */
};                                  /* 0x130 */

/* ---- Paralyzer ---- */

/* One row of w_Paralyzer.exdb. */
struct ParalyzerParams {
    simd::Octaword name;
    simd::Octaword animation;       /* 0x020: not used, as the other columns without a comment */
    simd::Octaword effHit;          /* 0x040 */
    simd::Octaword effLaunch;       /* 0x060 */
    simd::Octaword effMark;
    simd::Octaword effMiss;
    simd::Octaword effTrail;        /* 0x0C0: at the tip of the beam */
    simd::Octaword model;
    simd::Octaword seHit;           /* 0x100 */
    simd::Octaword seLaunch;        /* 0x120 */
    simd::Octaword seMark;
    simd::Octaword seTrail;         /* 0x160: goes on for as long as the beam */
    f32 collisionRadius;
    f32 cycle;
    f32 dist;                       /* 0x188: how far it reaches */
    f32 life;                       /* 0x18C: how long each heart is seen, seconds */
    f32 scale;                      /* 0x190: radius of the beam and size of the hearts and effects */
    f32 velocity;                   /* 0x194: units per second */
    s32 releasePoint;               /* 0x198: points the player needs to get free, see PlayerPart::hold */

    inline ParalyzerParams() NOT_INLINED;
} __attribute__((aligned(16)));     /* 0x1A0 */

enum { HEART_COUNT = 4 };

/* A beam of four hearts that fly one behind the other and stop the player. */
struct Paralyzer : Entity {
    f32 flightTime;                 /* 0x058: until the first heart has come as far as it can, seconds */
    f32 time;                       /* 0x05C: seconds */
    Vector tip;                     /* 0x060: how far the beam is */
    u8 unknown_70[0x10];
    Vector start;                   /* 0x080 */
    Vector unknown_90;              /* 0x090: the same as start */
    Vector direction;               /* 0x0A0 */
    f32 speed;                      /* 0x0B0 */
    s32 unknown_0B4;
    u8 caught;                      /* 0x0B8: 1: it stopped the player in this frame; update clears it */
    ParalyzerParams *params;        /* 0x0BC */
    ParalyzerParams *ownParams;     /* 0x0C0: a copy that others may change, made by the first query; or 0 */
    WeaponLink link;                /* 0x0C4 */
    ModelObject *hearts[HEART_COUNT];         /* 0x0D8 */
    Vector points[HEART_COUNT];               /* 0x0F0: where the hearts are */
    f32 sizes[HEART_COUNT];                   /* 0x130 */
    EffectNumber trail;             /* 0x140 */
    s32 sound;                      /* 0x144: number of the sound that goes on */
    Entity *source;                 /* 0x148: who fired it; not read here, and enemy_MonkeyUfo_fireWeapon passes the target */
    s64 serial;                     /* 0x150: not used */

    inline Paralyzer(const simd::Octaword &name, const char *kind, u128 position, u128 way, Entity *shooter) NOT_INLINED;
    inline virtual ~Paralyzer() throw();
    inline virtual void *query(u128 part);
    inline virtual void onKill() NOT_INLINED;
    inline virtual void preDraw();
    inline virtual void interact();
    inline virtual void update();
};                                  /* 0x160 */

/* ---- ReturnBullet ---- */

/* One row of w_returnbullet.exdb. */
struct ReturnBulletParams {
    simd::Octaword name;
    simd::Octaword animation;       /* 0x020: not used, as the other columns without a comment */
    u128 damageAttrib;              /* 0x040: Hit::kind */
    u128 unknown_50;                /* the second half of the same text */
    simd::Octaword effHit;          /* 0x060 */
    simd::Octaword effLaunch;       /* 0x080 */
    simd::Octaword effMark;         /* 0x0A0: at the wall it strikes */
    simd::Octaword effMiss;         /* 0x0C0: when its time is over */
    simd::Octaword effReflect;      /* 0x0E0: starts with the shot, see the constructor */
    simd::Octaword effTrail;        /* 0x100 */
    simd::Octaword effTrail2a;      /* 0x120: from the shot on */
    simd::Octaword effTrail2b;      /* 0x140: from when it is thrown back */
    simd::Octaword model;           /* 0x160: or empty */
    simd::Octaword seHit;           /* 0x180 */
    simd::Octaword seLaunch;        /* 0x1A0 */
    simd::Octaword seMark;          /* 0x1C0 */
    simd::Octaword seTrail;
    f32 accel;                      /* 0x200: units per second each second */
    f32 returnSpeedRate;            /* 0x204: the speed is multiplied by this when it is thrown back */
    f32 searchAngle;                /* 0x208: a new target lies in front of it: cosine of the greatest angle */
    f32 searchLength;               /* 0x20C: and is not farther than this */
    f32 collisionRadius;            /* 0x210 */
    f32 damage;                     /* 0x214 */
    f32 life;                       /* 0x218: seconds */
    f32 scale;                      /* 0x21C: of the model and the effects */
    f32 sensorRadius;               /* 0x220: others can hit it in this sphere; 0: they cannot */
    f32 shadowRadius;               /* 0x224: 0 for no shadow */
    f32 traceAngle;                 /* 0x228: it loses a target that is farther to the side: cosine of the angle */
    f32 traceDistance;              /* not used, as traceTime */
    f32 traceRate;                  /* 0x230: how fast it turns to the target, see update */
    f32 traceTime;
    f32 velocity;                   /* 0x238: units per second */

    inline ReturnBulletParams() NOT_INLINED;
} __attribute__((aligned(16)));     /* 0x240 */

/* A shot that follows its target. Whoever hits it throws it back: it then flies to the nearest object in front of it. */
struct ReturnBullet : Entity {
    bool returned;                  /* 0x058: it was thrown back */
    Vector returnDirection;         /* 0x060: where to; like returned not read here */
    Vector location, previous;      /* 0x070: now, and up to where walls have been tested */
    Vector direction;               /* 0x090: length 1 */
    f32 speed, acceleration;        /* 0x0A0 */
    f32 time;                       /* 0x0A8: seconds */
    bool following;                 /* 0x0AC: it turns to its target */
    bool active;                    /* 0x0AD: it can hit; always true here */
    EntityHandle source;            /* 0x0B0: who fired it or threw it back; it does not hit him */
    EntityHandle target;            /* 0x0B8 */
    HitHistory hits;                /* 0x0C0 */
    ReturnBulletParams *params;     /* 0x350 */
    ReturnBulletParams *ownParams;  /* 0x354: a copy that others may change, made by the first query; or 0 */
    WeaponLink link;                /* 0x358 */
    s64 serial;                     /* 0x370: of its hits */
    ModelObject *model;             /* 0x378: or 0 */
    EffectNumber trail;             /* 0x37C: effTrail */
    EffectNumber trail2;            /* 0x380: effTrail2a, later effTrail2b */

    inline ReturnBullet(const simd::Octaword &name, const char *kind, u128 place, u128 way, Entity *shooter, Entity *victim)
        NOT_INLINED;
    inline virtual ~ReturnBullet() throw();
    inline virtual void *query(u128 part);
    inline virtual bool getMatrix(u128 point, Matrix *out);
    inline virtual void onKill() NOT_INLINED;
    inline virtual s32 onHit(Entity *striker, s32 shape, const Hit *hit);
    inline virtual void preDraw();
    inline virtual void interact();
    inline virtual void update();
};                                  /* 0x390 */

/* ---- Exploade ---- */

/* One row of w_explosion.exdb. */
struct ExploadeParams {
    simd::Octaword name;
    u128 damageAttrib;              /* 0x20: Hit::kind */
    u128 unknown_30;                /* the second half of the same text */
    simd::Octaword effHit;          /* 0x40: 5 units above what it hits */
    simd::Octaword effLaunch;       /* 0x60 */
    simd::Octaword seHit;           /* 0x80 */
    simd::Octaword seLaunch;        /* 0xA0 */
    f32 angle;                      /* 0xC0: see Exploade::angle */
    f32 damage;                     /* 0xC4 */
    f32 effectScale;                /* 0xC8 */
    f32 lifeTime;                   /* 0xCC: seconds */
    f32 radiusMax, radiusMin;       /* 0xD0 */
    s32 wallCheck;                  /* 0xD8: not used: walls always stop the blast */
};                                  /* 0xE0 */

/* A blast: a sphere that grows for a moment and hits what is in it, but nothing behind a wall. All its hits have the same
 * serial. */
struct Exploade : Entity {
    f32 time;                       /* 0x58: seconds */
    f32 duration;                   /* 0x5C */
    f32 radius;                     /* 0x60: now */
    f32 startRadius, endRadius;     /* 0x64 */
    Vector location;                /* 0x70 */
    Vector direction;               /* 0x80 */
    f32 angle;                      /* 0x90: cosine of the angle around direction in which it hits; up to -0.8: everywhere */
    Entity *source;                 /* 0x94: who made it; it does not hit him */
    s64 serial;                     /* 0x98: of its hits */
    bool wallCheck;                 /* 0xA0: walls stop it */
    ExploadeParams *params;         /* 0xA4 */

    inline Exploade(const simd::Octaword &name, const char *kind, u128 place, u128 way, Entity *maker) NOT_INLINED;
    inline virtual ~Exploade() throw();
    inline virtual void onKill();
    inline virtual void preDraw();
    inline virtual void draw();
    inline virtual void interact();
    inline virtual void update();
    inline void hit(Entity *target, s32 shape, u128 from, u128 to) NOT_INLINED;
};                                  /* 0xB0 */

extern "C" {
ShockWave *ShockWave_create(const simd::Octaword &name, const char *kind, u128 position, Entity *source);
BananaTrap *BananaTrap_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source);
Paralyzer *Paralyzer_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source);
ReturnBullet *ReturnBullet_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source,
                                  Entity *target);
Exploade *Exploade_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source);

/* The rows of the tables by name. The functions without an argument return a value of the table that nobody reads. */
s32 ExdbShockWaveParam_getTypeName();
s32 ExdbBananaTrapParam_getTypeName();
s32 ExdbParalyzerParam_getTypeName();
s32 ExdbReturnBulletParam_getTypeName();
s32 ExdbExplosionParam_getTypeName();
ShockWaveParams *ExdbShockWaveParam_findRow(void *table, const simd::Octaword &kind);
BananaTrapParams *ExdbBananaTrapParam_findRow(void *table, const simd::Octaword &kind);
ParalyzerParams *ExdbParalyzerParam_findRow(void *table, const simd::Octaword &kind);
ReturnBulletParams *ExdbReturnBulletParam_findRow(void *table, const simd::Octaword &kind);
ExploadeParams *ExdbExplosionParam_findRow(void *table, const simd::Octaword &kind);
}

/* The rest of this file is the functions that the original had inside the classes. */

/* ---- ShapeHits ---- */

inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

extern "C" void free(void *);

static inline void construct(ShapeHit *place, const ShapeHit &item) { new ((void *)place) ShapeHit(item); }

/* Adds an item at the end. */
inline void ShapeHits::push_back(const ShapeHit &item)
{
    if (last != limit) {
        construct(last, item);
        ++last;
    } else {
        insert(end(), item);
    }
}

/* A ShapeHit needs nothing when it goes, so these two only count. */
inline void ShapeHits::destroy(ShapeHit *from, ShapeHit *to, Tag)
{
    for (; from != to; ++from)
        ;
}

inline void ShapeHits::destroy(Iterator from, Iterator to, Tag)
{
    for (; from != to; ++from)
        ;
}

/* Frees the memory for so many items; without any there is no memory. */
inline void ShapeMemory::freeItems(ShapeHit *items, u32 count)
{
    if (count != 0)
        free(items);
}

/* Copies items to an earlier place and returns the end of the copy. */
inline ShapeHits::Iterator ShapeHits::copy(Iterator from, Iterator to, Iterator out, Tag)
{
    for (s32 count = to - from; count > 0; --count) {
        *out = *from;
        ++from;
        ++out;
    }
    return out;
}

/* ---- ShockWave ---- */

/* A matrix that stretches by three factors. */
static inline Matrix stretching(u128 factors)
{
    Matrix m;
    return Matrix(*matrix_setScaling(&m, factors));
}

/* A place without a turn, as the function translation makes it.
 * matching device: the types of the rows decide in which order they are stored; almost every use here has its own. */
template <typename Outer, typename Middle, typename Last>
struct PlaceRows {
    Outer x;
    Middle y;
    Outer z;
    Last position;

    PlaceRows() {}
    PlaceRows(const PlaceRows &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        position = other.position;
    }
    PlaceRows &operator=(const PlaceRows &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        position = other.position;
        return *this;
    }
    operator const Matrix &() const { return *(const Matrix *)this; }
};
typedef PlaceRows<s128, s128, Vector> NumberRows;
typedef PlaceRows<VectorWords, VectorWords, Vector> WordRows;
typedef PlaceRows<u128, u128, Vector> UnsignedRows;
typedef PlaceRows<u128, VectorWords, u128> MixedRows;

/* Defines the function `name` that makes such rows. */
#define PLACE_AT(name, Rows, Outer, Middle, Last) \
    static inline Rows name(u128 place) \
    { \
        Rows m; \
        Matrix_construct(&m); \
        Vector w; \
        w = __builtin_mips5900_vmove(7, (Vector)place, w); \
        w = __builtin_mips5900_vmove(8, vf0, w); \
        VectorHalves none = (VectorHalves)(s128)0; \
        VectorHalves half = __builtin_mips5900_pcpyud(none, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0)); \
        VectorHalves y = __builtin_mips5900_pcpyud(half, none); \
        VectorWords x = __builtin_mips5900_prot3w((VectorWords)y); \
        VectorWords z = __builtin_mips5900_prot3w(x); \
        m.position = (Last)w; \
        m.x = (Outer)x; \
        m.y = (Middle)y; \
        m.z = (Outer)z; \
        return Rows(m); \
    }

PLACE_AT(placeInNumbers, NumberRows, s128, s128, Vector)
PLACE_AT(placeInWords, WordRows, VectorWords, VectorWords, Vector)
PLACE_AT(placeInRows, UnsignedRows, u128, u128, Vector)
PLACE_AT(placeMixed, MixedRows, u128, VectorWords, u128)

/* matching device: a name on the stack. The number has no meaning: each kind is a type of its own and so gets its own place. */
template <int kind>
struct NameOnStack {
    u128 lo, hi;

    /* Empty. */
    NameOnStack()
    {
        VectorWords none = (VectorWords)(s128)0;
        (VectorWords &)lo = none;
        (VectorWords &)hi = none;
    }
    NameOnStack(const char *text) { nameFromText(this, text); }
    /* The two halves of a name. */
    NameOnStack(const VectorWords &first, const VectorWords &second)
    {
        (VectorWords &)lo = first;
        (VectorWords &)hi = second;
    }
    operator const simd::Octaword &() const { return *(const simd::Octaword *)this; }
};

/* matching device: effects_playAt (starts an effect at a place) with a result that has a constructor and so comes back through a
 * hidden pointer. */
struct StartedEffect {
    s16 index, serial;

    StartedEffect() {}
    StartedEffect(const StartedEffect &other) : index(other.index), serial(other.serial) {}
} __attribute__((packed, aligned(2)));
typedef StartedEffect (*StartCall)(const NameOnStack<1> &effect, u128 position);

/* matching device: sameWords for signed numbers. */
static inline s32 sameInNumbers(s128 a, s128 b)
{
    s128 equal = (s128)__builtin_mips5900_pceqw((VectorWords)a, (VectorWords)b);
    s32 same;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equal));
    return same;
}

/* Is the name of the effect or of the model this one? */
static inline bool hasEffect(const ShockWaveParams *row, const NameOnStack<0> &name)
{
    return sameWords((u128)(const VectorWords &)row->effect.lo, (u128)(const VectorWords &)name.lo)
        && sameWords((u128)(const VectorWords &)row->effect.hi, (u128)(const VectorWords &)name.hi);
}

static inline bool hasModel(const ShockWaveParams *row, const NameOnStack<0> &name)
{
    return sameInNumbers((s128)(const VectorWords &)row->object.lo, (s128)(const VectorWords &)name.lo)
        && sameInNumbers((s128)(const VectorWords &)row->object.hi, (s128)(const VectorWords &)name.hi);
}

/* The effect and the model stand still where the wave begins; the model grows with it (preDraw). */
inline ShockWave::ShockWave(const simd::Octaword &name, const char *kind, u128 place, Entity *maker)
    : Entity("ShockWave", sizeof(ShockWave), name, ENTITY_SHOT)
{
    EffectNumber unused;            /* matching device: takes the first place on the stack */
    CLEAR_SHAPE_HITS(inner);
    CLEAR_SHAPE_HITS(outer);
    s64 number = nextSerial();
    source = maker;
    CLEAR_EFFECT(effect);
    serial = number;
    void *table = configPool_findTable("w_shockwave.exdb", ExdbShockWaveParam_getTypeName());
    ShockWaveParams *row = ExdbShockWaveParam_findRow(table, NameOnStack<0>(kind));
    time = 0.0f;
    (NameAsWords &)damageAttrib = (const NameAsWords &)row->damageAttrib;
    (NameAsWords &)effectName = (const NameAsWords &)row->effect;
    duration = row->lifeTime;
    startRadius = row->startScale;
    endRadius = row->endScale;
    startRate = row->startInnerRate;
    endRate = row->endInnerRate;
    damage = row->damage;
    (u128 &)location = place;
    (u128 &)position = place;
    unknown_80 = true;
    model = 0;
    innerRadius = 0.0f;
    outerRadius = 0.0f;
    rate = 0.0f;
    if (!hasEffect(row, NameOnStack<0>()))
        (StartedEffect &)effect = ((StartCall)effects_playAt)(
            NameOnStack<1>((const VectorWords &)row->effect.lo, (const VectorWords &)row->effect.hi), place);
    /* matching device: the address of the name is taken before the test. */
    const simd::Octaword &object = row->object;
    if (!hasModel(row, NameOnStack<0>()))
        model = Scene_createModel(defaultLayer(), object,
                              placeInNumbers((u128)location)
                                  * stretching(simd_Vector_make(outerRadius, 0.0f, outerRadius, 0.0f)), 0);
}

/* The model and the effect vanish. */
inline void ShockWave::release()
{
    if (model)
        Scene_deleteModel(defaultLayer(), model);
    if (EffectHandle_isAlive(&effect))
        EffectHandle_stop((EffectHandle *)&effect, 1);
    model = 0;
}

inline ShockWave::~ShockWave() throw()
{
    release();
    DESTRUCT_SHAPE_HITS(outer);
    DESTRUCT_SHAPE_HITS(inner);
}

/* Enters two discs, one for the hole and one for the whole ring, and puts the model and the effect to their places. */
inline void ShockWave::preDraw()
{
    position = (Vector)(u128 &)location;
    collision_addCapsule(1, location, innerRadius, vectorOf(0.0f, 1.0f, 0.0f, 0.0f), this, WAVE_HOLE);
    collision_addCapsule(1, location, outerRadius, vectorOf(0.0f, 1.0f, 0.0f, 0.0f), this, WAVE_DISC);
    if (model) {
        Matrix place = placeMixed((u128)location)
            * stretching(simd_Vector_make(outerRadius * 0.5f, 1.0f, outerRadius * 0.5f, 0.0f));
        Model_setMatrix(model, &place);
    }
    if (EffectHandle_isAlive(&effect)) {
        EffectPlace *drawn = (EffectPlace *)EffectHandle_placement(&effect);
        WordRows place = placeInWords(withW(location, 1.0f));
        u128 size = vectorOf(1.0f, 1.0f, 1.0f, 0.0f);
        drawn->x = place.x;
        drawn->y = place.y;
        drawn->z = place.z;
        drawn->position = bits(simd_withW(place.position, 1.0f));
        drawn->size = size;
    }
}

/* Remembers who touches the two discs in this frame, for interact. */
inline void ShockWave::onTouch(Entity *other, s32 otherShape, s32 shape, u128)
{
    if (other == source)
        return;
    if (shape == WAVE_HOLE) {
        ShapeHit touch;
        touch.entity = other;
        touch.shape = otherShape;
        inner.push_back(touch);
    }
    if (shape == WAVE_DISC) {
        ShapeHit touch;
        touch.entity = other;
        touch.shape = otherShape;
        outer.push_back(touch);
    }
}

/* Hits everybody who touched the disc but not its hole. */
inline void ShockWave::interact()
{
    SphereShapes found = FoundObjects_constructInSphere(location, outerRadius, source, SHAPE_HITTABLE);
    for (s32 i = 0; i < found.count; ++i) {
        Entity *target = found.items[i].entity;
        s32 shape = found.items[i].shape;
        if (contains(outer, target, shape) && !contains(inner, target, shape)) {
            f32 power = damage;
            u128 attribute = damageAttrib.lo;
            NewHit hit(bits(normalizeInPlace(subtract(target->position, location))), 0, power, attribute, nextSerial());
            target->onHit(this, shape, &hit);
        }
    }
    REMOVE_SHAPE_HITS(inner);
    REMOVE_SHAPE_HITS(outer);
}

/* Is this shape of this object in the list? */
inline bool ShockWave::contains(const ShapeHits &hits, Entity *entity, s32 shape)
{
    for (u32 i = 0; i < hits.size(); ++i) {
        if (hits[i].entity == entity && hits[i].shape == shape)
            return true;
    }
    return false;
}

/* Shows the two circles, for tests. */
inline void ShockWave::draw()
{
    if (isDebugDrawOn()) {
        DebugDraw &tool = debugDraw();
        {
            Matrix ring = placeInWords((u128)location) * stretching(simd_Vector_make(innerRadius, 0.5f, innerRadius, 0.0f));
            DbgDraw_addCylinder(&tool, &ring, D_00649110, 0);
        }
        {
            Matrix ring = placeInRows((u128)location) * stretching(simd_Vector_make(outerRadius, 0.0f, outerRadius, 0.0f));
            DbgDraw_addCylinder(&tool, &ring, D_00649110, 0);
        }
    }
}

/* The ring grows evenly and vanishes at its full size. */
inline void ShockWave::update()
{
    time += game_pictureTime;
    f32 part = time / duration;
    outerRadius = (endRadius - startRadius) * part + startRadius;
    rate = (endRate - startRate) * part + startRate;
    innerRadius = outerRadius * rate;
    if (part >= 1.0f)
        Entity_kill(this);
}

inline void ShockWave::onKill()
{
    release();
}

/* ---- BananaTrap ---- */

inline BananaTrapParams::BananaTrapParams() {}

/* The turn around the y axis. */
static inline Matrix yawMatrix(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    /* matching device: the first row is packed in place, before the calls that make the others. */
    u128 x = pack(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* Throws it: the speed, the height and the angle to the side are random within the limits of the table. Its life is up to 0.1
 * seconds longer or shorter than given there. */
inline BananaTrap::BananaTrap(const simd::Octaword &name, const char *kind, u128 place, u128 direction, Entity *thrower)
    : Entity("BananaTrap", sizeof(BananaTrap), name, ENTITY_SHOT)
{
    CLEAR_LINK(link);
    Matrix_construct(rotation);
    source = thrower;
    serial = nextSerial();
    void *table = configPool_findTable("w_bananaTrap.exdb", ExdbBananaTrapParam_getTypeName());
    params = ExdbBananaTrapParam_findRow(table, textOf(kind));
    ownParams = 0;
    (u128 &)location = place;
    (u128 &)acceleration = pack(0.0f, -params->gravity, 0.0f, 0.0f);
    f32 angle = Random_float(&gameRandom, -params->velHYaw, params->velHYaw);
    f32 speed = Random_float(&gameRandom, params->velHMin, params->velHMax);
    f32 lift = Random_float(&gameRandom, params->velVMin, params->velVMax);
    Matrix turned = ((FacingCall)matrix_facing)(direction) * yawMatrix(angle);
    rotation[0] = (Vector &)turned.row[0];
    rotation[1] = (Vector &)turned.row[1];
    rotation[2] = (Vector &)turned.row[2];
    rotation[3] = (Vector &)turned.row[3];
    u128 forward = pack(0.0f, 0.0f, 1.0f, 0.0f);
    (u128 &)velocity = bits(scale(transform(turned, asVector(forward)), speed));
    NumberTo(&velocity, 1) = NumberFrom(&velocity, 1) + lift;
    phase = TRAP_FALLS;
    lifetime = timeLeft = params->life + Random_float(&gameRandom, -0.1f, 0.1f);
    Puppet *made = new Puppet(this, pack(0.0f, 0.0f, 0.0f, 0.0f), forward, textOf("ape_weapon_makibanana_b"),
                              textOf("ape_weapon_makibanana_b"));
    puppet = made;
    made->motionRepeats = false;
    made->hasShadow = false;
    {
        u128 up = pack(0.0f, 1.0f, 0.0f, 0.0f);
        TextCopy text = params->effLaunch;
        EffectNumber effect;
        startScaledEffect(&effect, (u128 &)location, text, up, params->scale);
        text = (const TextCopy &)params->seLaunch;
        weapon_playSound(location, text);
    }
    finished = false;
}

/* The trap as a weapon: others may read and change its settings from here on. */
inline void *BananaTrap::query(u128 part)
{
    if (!sameWords(part, WEAPON_PART.name))
        return 0;
    if (!ownParams) {
        ownParams = new BananaTrapParams;
        *ownParams = *params;
        params = ownParams;
        link.params = ownParams;
        link.kind = WEAPON_BANANA_TRAP;
    }
    return &link;
}

/* The motion of the skin, which starts when the player slips on it, is over. */
inline void BananaTrap::onMotionEnd(Puppet *)
{
    finished = true;
}

/* It falls until it lies on ground that is less than about 53 degrees steep; from anything steeper it bounces off and loses 40
 * percent of its speed. In the second half of its life it blinks, 2 updates on and 2 off. After the player slipped it stays
 * until its motion is over. */
inline void BananaTrap::update()
{
    f32 seconds = game_pictureTime;
    timeLeft -= seconds;
    if (timeLeft < 0.0f || finished == 1) {
        Entity_kill(this);
        return;
    }
    if (phase == TRAP_SLIPS)
        timeLeft = lifetime;
    if (timeLeft / lifetime < 0.5f)
        Puppet_show(puppet, (++blinkUpdates >> 1) & 1);

    if (phase == TRAP_FALLS) {
        u128 step = bits(scale(velocity, seconds));
        velocity = add(velocity, scale(acceleration, seconds));
        u128 old = (u128)location;
        location = (Vector)bits(add(asVector(old), asVector(step)));
        WallLineHit wall(old, (u128)location, source, 0, 0);
        if (wall.found) {
            u128 point = wall.point;
            u128 normal = wall.normal;
            NumberAt up;
            up.vector = &normal;
            up.index = 1;
            if (up > 0.6f) {
                u128 turn = bits(turnBetween(asVector(vectorOf(0.0f, 1.0f, 0.0f, 0.0f)), asVector(normal)));
                *(Matrix *)rotation = ::rotation(asVector(turn)) * *(Matrix *)rotation;
                phase = TRAP_WAITS;
                location = (Vector)point;
            } else {
                velocity = add(asVector((u128)velocity),
                               scale(scale(asVector(normal), -2.0f), getX(dotVec(asVector(normal), velocity))));
                (u128 &)velocity = bits(scale(velocity, 0.6f));
                /* matching device: the velocity is read as 128-bit numbers. */
                Vector rest = asVector((u128 &)velocity);
                /* Never true: a length is not below 0. Probably a small limit was meant. */
                if (__builtin_sqrtf(getX(dotVec(rest, rest))) < 0.0f)
                    phase = TRAP_WAITS;
                else
                    location = add(asVector(point), scale(asVector((u128)velocity), seconds));
            }
        }
    }
    Puppet_update(puppet);
}

/* Puts the model and the shadow to where the skin is. */
inline void BananaTrap::preDraw()
{
    /* matching device: the trap and the address of its place have fixed registers, and the place is read before the trap is in
     * its own. */
    register BananaTrap *trap asm("s0");
    asm("move %0,%1" : "=r"(trap) : "r"(this));
    register const u128 *place asm("s1") = (const u128 *)&trap->location;
    BananaTrap *self = this;
    asm("" : "+r"(self) : "r"(trap));
    Vector where = (Vector)(const VectorWords &)self->location;
    asm("" : "+r"(place));
    trap->position = where;
    shadow_addBelow(where, (s32)trap, trap->params->shadowRadius, 50.0f);
    Puppet_setPosition(trap->puppet, place);
    Vector forward = (Vector)vectorOf(0.0f, 0.0f, 1.0f, 0.0f);
    Vector r = __builtin_mips5900_vmulbc(15, trap->rotation[0], forward, 1, forward);
    r = __builtin_mips5900_vmaddbc(15, r, trap->rotation[1], forward, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, trap->rotation[2], forward, 4, r);
    Puppet_setDirection(trap->puppet, __builtin_mips5900_vmaddbc(15, r, trap->rotation[3], forward, 8, forward));
    Puppet_preDraw(trap->puppet);
    asm(""); /* matching device: the call before it stays a call */
}

/* While it lies on the ground: the player slips on it, which is a hit without power, direction and kind. The motion of the skin
 * then ends in onMotionEnd. */
inline void BananaTrap::interact()
{
    if (phase != TRAP_WAITS)
        return;
    SphereShapes found = FoundObjects_constructInSphere(location, params->collisionRadius, source, SHAPE_HITTABLE);
    for (s32 i = 0; i < found.count; ++i) {
        if (!isPlayer(found.items[i].entity))
            continue;
        NewHit hit(0, (u128 &)location, 0.0f, 0, serial);
        Entity *target = found.items[i].entity;
        s32 shape = found.items[i].shape;
        if (is(target->onHit(this, shape, &hit), HIT_COUNTS)) {
            EffectNumber effect;
            u128 up = makeVecHighFirst(0.0f, 1.0f, 0.0f, 0.0f);
            TextCopy text = params->effHit;
            startScaledEffect(&effect, (u128 &)location, text, up, params->scale);
            text = (const TextCopy &)params->seHit;
            weapon_playSound(location, text);

            Puppet *skin = puppet;
            nameFromText(&text, "ape_weapon_makibanana_b");
            if (Puppet_setMotion(skin, text, 1, 0, 0.0f))
                Puppet_applyMotions(skin);
            Puppet_getMotionLength(skin, 0, 0);
            puppet->listener = this;
            Puppet_show(puppet, 1);
            phase = TRAP_SLIPS;
        }
    }
}

/* The skin vanishes at once. */
inline void BananaTrap::onKill()
{
    delete puppet;
    if (ownParams)
        delete ownParams;
    ownParams = 0;
    puppet = 0;
}

inline BananaTrap::~BananaTrap() throw()
{
    BananaTrap::onKill();
}

/* ---- Paralyzer ---- */

inline ParalyzerParams::ParalyzerParams() {}

/* matching device: the places of the hearts, with a constructor that does nothing; the compiler still leaves its loop. */
struct HeartPlace {
    u128 place;

    HeartPlace() {}
};

struct HeartPlaces {
    HeartPlace hearts[HEART_COUNT];

    HeartPlaces() {}
};

inline void *operator new(__SIZE_TYPE__, HeartPlaces *places) { return places; }

/* matching device: a matrix without a constructor. */
struct PlainMatrix {
    u128 row[4];
};

static inline s64 nextSerialNumber()
{
    s64 number = D_006A2F28;
    s64 result = number;
    ++number;
    /* matching device: one more use of the counter's address orders the registers of the address and the result. */
    asm("" : "+r"(number) : "m"(D_006A2F28));
    D_006A2F28 = number;
    return result;
}

/* Makes the four hearts at once. Their places and sizes are read here before they are ever set; the first update sets both.
 * preDraw can come before it, and then the hearts are at an undefined place for one frame. */
inline Paralyzer::Paralyzer(const simd::Octaword &name, const char *kind, u128 place, u128 way, Entity *shooter)
    : Entity("Paralyzer", sizeof(Paralyzer), name, ENTITY_SHOT)
{
    TextCopy text;
    TextCopy *second;
    HeartPlace *point;
    PlainMatrix matrix, view, inverse, stretch, scratch;
    TextCopy trailSound, other;
    EffectNumber number;
    CLEAR_LINK(link);
    new ((HeartPlaces *)points) HeartPlaces;
    point = ((HeartPlaces *)points)->hearts;
    CLEAR_EFFECT(trail);
    source = shooter;
    serial = nextSerialNumber();
    sound = 0;

    void *table = configPool_findTable("w_Paralyzer.exdb", ExdbParalyzerParam_getTypeName());
    nameFromText(&text, kind);
    ParalyzerParams *row = ExdbParalyzerParam_findRow(table, text);
    params = row;
    ownParams = 0;
    (u128 &)start = place;
    (u128 &)tip = place;
    (u128 &)unknown_90 = place;
    (u128 &)direction = way;
    speed = row->velocity;
    (s32 &)time = 0;
    flightTime = row->dist / row->velocity;

    for (s32 i = 0; i < HEART_COUNT; i++) {
        /* matching device: set again in each round, so that the address stays in a register. */
        second = &other;
        u128 from = point->place;
        point++;
        u128 to = (u128)__builtin_mips5900_vadd(15, (Vector)from, direction, (Vector)from);
        u128 up = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
        Matrix_construct(&inverse);
        view = *(PlainMatrix *)Matrix_makeView((Matrix *)&inverse, from, to, up);
        Matrix_construct(&stretch);
        inverse = *(PlainMatrix *)Matrix_invert((Matrix *)&stretch, (const Matrix *)&view);
        f32 size = sizes[i];
        /* matching device: more uses of the address of the size raise its importance for the registers. */
        asm("" : "+f"(size) : "m"(sizes[i]), "m"(sizes[i]), "m"(sizes[i]));
        Matrix_construct(&scratch);
        stretch = *(PlainMatrix *)matrix_setScaling((Matrix *)&scratch, simd_Vector_make(size, size, size, 0.0f));
        Matrix_construct(&matrix);
        Matrix_multiply((Matrix *)&matrix, (const Matrix *)&inverse, (const Matrix *)&stretch);

        SceneLayerList *layers = getSceneManager();
        nameFromText(&text, "default");
        SceneLayer *layer = SceneManager_find(layers, text);
        /* matching device: from here to the call the order in which the arguments get into their registers. */
        asm("" : "+r"(layer), "+r"(second));
        TextCopy *out = second;
        const char *model = "ape_weapon_heart_b";
        asm("" : "+r"(out) : "r"(model));
        nameFromText(out, model);
        ModelObject *heart = Scene_createModel(layer, *second, *(const Matrix *)&matrix, 0);
        asm("" : "+r"(heart) : "r"(point), "r"(point), "r"(point));
        hearts[i] = heart;
    }
    const s128 &up = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
    other = (const TextCopy &)params->effLaunch;
    {
        Vector center = (Vector)(u128 &)start;
        startScaledEffect(&number, (u128)center, *second, (u128)up, params->scale);
    }
    other = (const TextCopy &)params->seLaunch;
    weapon_playSound(start, *second);
    other = (const TextCopy &)params->effTrail;
    startScaledEffect(&number, (u128)start, *second, (u128)up, params->scale);
    trail = number;
    trailSound = (const TextCopy &)params->seTrail;
    sound = weapon_playSound((Vector)(u128 &)start, trailSound);
}

/* matching device: the row as 128-bit numbers. */
struct ParalyzerNumbers {
    s128 numbers[sizeof(ParalyzerParams) / sizeof(s128)];
};

/* The paralyzer as a weapon: others may read and change its settings from here on. */
inline void *Paralyzer::query(u128 part)
{
    if (!sameWords(part, WEAPON_PART.name))
        return 0;
    if (!ownParams) {
        ownParams = new ParalyzerParams;
        *(ParalyzerNumbers *)ownParams = *(const ParalyzerNumbers *)params;
        params = ownParams;
        link.params = ownParams;
        link.kind = WEAPON_PARALYZER;
    }
    return &link;
}

/* Each heart starts a quarter of the flight time after the one before it. It is seen for `life` seconds and as far as the beam
 * reaches. It beats while it flies, grows for one second and is down to nothing again after two. When no heart is seen any more
 * the paralyzer goes. */
inline void Paralyzer::update()
{
    NumberAt fourth;
    PlainMatrix place;
    time += game_pictureTime;
    f32 interval = flightTime * (1.0f / HEART_COUNT);
    f32 distance = speed * time;
    distance = distance <? params->dist;
    Vector way = direction;
    Vector from = start;
    tip = add(from, scale(way, distance));
    bool any = false;
    for (s32 i = 0; i < HEART_COUNT; i++) {
        f32 age = time - interval * i;
        hearts[i]->visible = true;
        if (age < 0.0f || age > params->life || age * speed > params->dist) {
            hearts[i]->visible = false;
        } else {
            any = true;
            f32 beat = 6.0f;
            Vector way = direction;
            Vector from = start;
            Vector offset = scale(way, age * speed);
            /* matching device: keeps the two vectors in registers until the number is loaded. */
            asm("" : "+f"(beat) : "j"(from), "j"(offset));
            points[i] = add(from, offset);
            sizes[i] = 0.7f;
            sizes[i] *= fastSin(age * beat);
            sizes[i] *= fastSin(age * 8.4f);
            sizes[i] += params->scale;
            sizes[i] *= fastSin(age * (PI / 2.0f));
        }
    }
    if (!any)
        Entity_kill(this);
    if (EffectHandle_isAlive(&trail)) {
        fourth.vector = (u128 *)&start;
        fourth.index = 3;
        start = (Vector)simd_Vector_with((u128 &)start, fourth.index, 1.0f);
        Matrix_construct(&place);
        Matrix_fromYAxis((Matrix *)&place, negate(direction), tip);
        EffectPlacement_setMatrix(EffectHandle_placement(&trail), (const Matrix &)place);
    }
    caught = 0;
}

/* Holds the player if the beam, a capsule of the radius scale from start to tip, touches the player. An effect and a sound
 * at the start of the beam tell so. */
inline void Paralyzer::interact()
{
    if (caught == 1)
        return;
    CapsuleShapes found = FoundObjects_constructInCapsule(start, tip, params->scale, this, SHAPE_HITTABLE);
    for (s32 i = 0; i < found.count; ++i) {
        if (!isPlayer(found.items[i].entity))
            continue;
        Entity *player = getPlayer();
        u128 name = NAME16("player");
        PlayerPart *part = (PlayerPart *)player->query(name);
        if (!part)
            continue;
        s32 releasePoint = params->releasePoint;
        caught = part->hold(1, 2, releasePoint);
        if (caught == 1) {
            EffectNumber effect;
            u128 up = makeVecHighFirst(0.0f, 1.0f, 0.0f, 0.0f);
            TextCopy text = params->effHit;
            startScaledEffect(&effect, (u128 &)start, text, up, params->scale);
            text = (const TextCopy &)params->seHit;
            weapon_playSound(start, text);

            link.target = found.items[i].entity;
            WeaponReport report;
            u128 position = (u128)start;
            Vector velocity = normalizeInPlace(direction);
            (Vector &)report.direction = normalizeInPlace(direction);
            report.weapon = this;
            report.position = position;
            (Vector &)report.velocity = velocity;
            weapon_report(&link, WEAPON_HIT_OBJECT, report);
        }
    }
}

/* The view from a point to another one, and the inverse of a matrix. */
static inline Matrix viewFrom(u128 eye, u128 target, u128 up)
{
    Matrix m;
    return Matrix(*Matrix_makeView(&m, eye, target, up));
}

static inline Matrix inverseOf(const Matrix &a)
{
    Matrix m;
    return Matrix(*Matrix_invert(&m, &a));
}

/* The matrix of a heart: at a point, turned to another one. */
static inline Matrix heartMatrix(u128 point, u128 target, u128 up, const f32 *size)
{
    Matrix view = viewFrom(point, target, up);
    return inverseOf(view) * scaling(*size);
}

/* Puts the hearts to their places. */
inline void Paralyzer::preDraw()
{
    (u128 &)position = (u128)start;
    for (s32 i = 0; i < HEART_COUNT; ++i) {
        u128 point = (u128)points[i];
        Vector from = (Vector)point;
        u128 target = (u128)__builtin_mips5900_vadd(15, from, direction, from);
        u128 up = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
        Matrix place = heartMatrix(point, target, up, &sizes[i]);
        Model_setMatrix(hearts[i], &place);
    }
}

/* The hearts go at once, the trail fades away and the sound ends. */
inline void Paralyzer::onKill()
{
    /* matching device: the compiler sees every heart as the first one of a paralyzer that begins 4 bytes later. */
    Paralyzer *owner = this;
    for (s32 i = 0; i < HEART_COUNT; ++i) {
        Scene_deleteModel(defaultLayer(), owner->hearts[0]);
        owner->hearts[0] = 0;
        owner = (Paralyzer *)((s32 *)owner + 1);
    }
    if (ownParams)
        delete ownParams;
    if (EffectHandle_isAlive(&trail)) {
        EffectHandle_following(&trail)->frames = 0;
        EffectHandle_stop((EffectHandle *)&trail, 1);
    }
    if ((u8)SHandle_isAlive(sound))
        sound_stop(sound, 1);
    sound = 0;
    ownParams = 0;
}

inline Paralyzer::~Paralyzer() throw()
{
    Paralyzer::onKill();
}

/* ---- ReturnBullet ---- */

inline ReturnBulletParams::ReturnBulletParams() {}

/* Is the name of the model this one? */
static inline bool isModel(const ReturnBulletParams *row, const NameOnStack<0> &name)
{
    return sameWords((u128)(const VectorWords &)row->model.lo, (u128)(const VectorWords &)name.lo)
        && sameWords((u128)(const VectorWords &)row->model.hi, (u128)(const VectorWords &)name.hi);
}

/* Puts an effect to where the shot is, turned against its direction. */
static inline void attachEffect(EffectNumber *effect, const ReturnBullet *shot)
{
    Matrix place;
    Matrix_fromYAxis(&place, negate(shot->direction), (Vector)(u128)shot->location);
    EffectPlacement_setMatrix(EffectHandle_placement(effect), place);
}

/* Starts an effect of the shot at its place. */
static inline void startEffectOf(EffectNumber *out, const ReturnBullet *shot, const simd::Octaword &effect)
{
    startScaledEffect(out, (u128 &)shot->location, TextCopy(effect), (u128 &)shot->direction, shot->params->scale);
}

/* Flies off to its target. Both effReflect and effTrail2a are put into trail2: the first of the two is forgotten and does not
 * move with the shot. */
inline ReturnBullet::ReturnBullet(const simd::Octaword &name, const char *kind, u128 place, u128 way, Entity *shooter,
                                  Entity *victim)
    : Entity("ReturnBullet", sizeof(ReturnBullet), name, ENTITY_SHOT), source(shooter), target(victim)
{
    CLEAR_LINK(link);
    s64 number = nextSerial();
    CLEAR_EFFECT(trail);
    CLEAR_EFFECT(trail2);
    serial = number;
    void *table = configPool_findTable("w_returnbullet.exdb", ExdbReturnBulletParam_getTypeName());
    ReturnBulletParams *row = ExdbReturnBulletParam_findRow(table, NameOnStack<0>(kind));
    params = row;
    ownParams = 0;
    (u128 &)position = place;
    (u128 &)location = place;
    (u128 &)previous = place;
    (u128 &)direction = bits(normalize(asVector(way)));
    speed = row->velocity;
    acceleration = row->accel;
    time = 0.0f;
    if (isModel(row, NameOnStack<0>())) {
        model = 0;
    } else {
        model = Scene_createModel(defaultLayer(), params->model,
                              placeInWords(place) * matrix_facing(direction) * scaling(params->scale), 0);
    }
    /* matching device: the number shares its place with a word, which puts it behind the other variables. */
    union {
        s32 word;
        EffectNumber number;
    } effect;
    startEffectOf(&effect.number, this, params->effLaunch);
    weapon_playSound(location, TextCopy(params->seLaunch));
    startEffectOf(&effect.number, this, params->effTrail);
    trail = effect.number;
    if (EffectHandle_isAlive(&trail))
        attachEffect(&trail, this);
    startEffectOf(&effect.number, this, params->effReflect);
    trail2 = effect.number;
    startEffectOf(&effect.number, this, params->effTrail2a);
    trail2 = effect.number;
    /* The second effect is tested, but the first one is put to its place again. */
    if (EffectHandle_isAlive(&trail2))
        attachEffect(&trail, this);
    returned = false;
    active = true;
    following = true;
}

/* The shot as a weapon: others may read and change its settings from here on. */
inline void *ReturnBullet::query(u128 part)
{
    if (!sameWords(part, WEAPON_PART.name))
        return 0;
    if (!ownParams) {
        ownParams = new ReturnBulletParams;
        *ownParams = *params;
        params = ownParams;
        link.params = ownParams;
        link.kind = WEAPON_RETURN_BULLET;
    }
    return &link;
}

/* Puts the model and the shadow to where the shot is, and enters a sphere in which others can hit it. */
inline void ReturnBullet::preDraw()
{
    position = location;
    if (model) {
        Matrix place = placeInWords((u128)location) * matrix_facing(direction) * scaling(params->scale);
        Model_setMatrix(model, &place);
    }
    if (params->sensorRadius > 0.0f)
        collision_addSphere(SHAPE_HITTABLE, (u128)location, params->sensorRadius, this, 0);
    if (params->shadowRadius != 0.0f)
        shadow_addBelow(location, 0, params->shadowRadius, SHADOW_DEPTH);
}

/* Hits every object that it touches, but no other weapon and not the one who sent it. If one of them takes the hit, the shot is
 * over; the result 2 (a hit without damage) counts as well. */
inline void ReturnBullet::interact()
{
    if (!active)
        return;
    bool hitSomething = false;
    Entity *sender = source.entity;
    SphereShapes found = FoundObjects_constructInSphere(location, params->collisionRadius, sender, SHAPE_HITTABLE);
    Hit hit;
    for (s32 i = 0; i < found.count; ++i) {
        Entity *object = found.items[i].entity;
        if (object == this || object == source.entity || object->kind == ENTITY_SHOT)
            continue;
        s32 shape = found.items[i].shape;
        /* matching device: every value of the hit is read before the first one is stored. */
        f32 power = params->damage;
        u128 attribute = params->damageAttrib;
        Vector way = normalizeInPlace(direction);
        u128 place = (u128)location;
        s64 number = serial;
        (u128 &)hit.direction = (u128)way;
        (u128 &)hit.position = place;
        hit.power = power;
        hit.kind = attribute;
        hit.serial = number;
        s32 result = object->onHit(this, shape, &hit);
        if (is(result, HIT_COUNTS) || is(result, HIT_THROWN_BACK) || is(result, 2)) {
            hitSomething = true;
            link.target = found.items[i].entity;
        }
    }
    if (hitSomething) {
        EffectNumber effect;
        TextCopy text = params->effHit;
        Vector back = negate(direction);
        startScaledEffect(&effect, (u128 &)location, text, (u128)back, params->scale);
        text = (const TextCopy &)params->seHit;
        weapon_playSound(location, text);
        WeaponReport report;
        report.weapon = this;
        report.position = (u128 &)location;
        (Vector &)report.velocity = scale(direction, speed);
        (Vector &)report.direction = direction;
        weapon_report(&link, WEAPON_HIT_OBJECT, report);
        Entity_kill(this);
    }
}

/* matching device: a place in a vector as Lane has it; it is made but not used. */
struct LaneRoom {
    Vector *const vector;
    const s32 index;

    LaneRoom(Vector *from, s32 number) : vector(from), index(number) {}
};

/* matching device: a matrix whose rows are copied as vectors. */
struct VectorMatrix {
    s128 row[4];

    VectorMatrix() { Matrix_construct(this); }
    VectorMatrix(const VectorMatrix &other)
    {
        at(0) = other.at(0);
        at(1) = other.at(1);
        at(2) = other.at(2);
        at(3) = other.at(3);
    }
    VectorMatrix &operator=(const VectorMatrix &other)
    {
        at(0) = other.at(0);
        at(1) = other.at(1);
        at(2) = other.at(2);
        at(3) = other.at(3);
        return *this;
    }
    Vector &at(s32 i) { return *(Vector *)&row[i]; }
    const Vector &at(s32 i) const { return *(const Vector *)&row[i]; }
};

/* transform for a VectorMatrix. */
static inline Vector turn(const VectorMatrix &m, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, m.at(0), v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, m.at(1), v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.at(2), v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, m.at(3), v, 8, r);
}

/* The matrix of a quaternion. */
static inline VectorMatrix matrixOf(Vector quaternion)
{
    VectorMatrix m;
    return VectorMatrix(*(VectorMatrix *)Matrix_fromQuaternion((Matrix *)&m, quaternion));
}

/* The turn by an angle around an axis. */
static inline VectorMatrix turnAround(Vector axis, f32 whole)
{
    VectorMatrix m;
    f32 angle = whole * 0.5f;
    f32 s = fastSin(angle);
    Vector part = scale(axis, s);
    m = matrixOf(simd_withW(part, fastCos(angle)));
    return VectorMatrix(m);
}

/* The same as attachEffect. */
static inline void attachEffectTo(EffectNumber *effect, const Vector &direction, const Vector &position)
{
    VectorMatrix place;
    Matrix_fromYAxis((Matrix *)&place, negate(direction), position);
    EffectPlacement_setMatrix(EffectHandle_placement(effect), (const Matrix &)place);
}

/* The place of the shot after some seconds. */
static inline Vector placeAfter(ReturnBullet *shot, f32 seconds)
{
    Vector velocity = scale(shot->direction, shot->speed);
    return add(shot->location, scale(velocity, seconds));
}

/* Is any of the four numbers different? */
static inline s32 differ(VectorWords a, VectorWords b)
{
    s128 halves = m2c_ee_ppach(0, (s128)__builtin_mips5900_pceqw(a, b));
    s32 result;
    asm("sltu %0,$0,%1" : "=r"(result) : "r"(~(u64)halves));
    return result;
}

/* Flies on, faster and faster, and turns towards its target, until the target is too far to the side. The turn per frame is
 * about traceRate radians times the sine of the angle to the target: the axis is a cross product whose length is that
 * sine.
 * It moves by two steps per frame, one before and one after the test for walls, so twice as fast as the table says. A wall or
 * the end of its time ends it. */
inline void ReturnBullet::update()
{
    f32 seconds = game_pictureTime;
    time += seconds;
    if (params->life <= time) {
        EffectNumber effect;
        TextCopy text = params->effMiss;
        /* matching device: both vectors are read as 128-bit numbers, which keeps the size behind them. */
        startScaledEffect(&effect, *(u128 *)&location, text, *(u128 *)&direction, params->scale);
        Vector way = direction;
        Vector velocity = scale(way, speed);
        WeaponReport report;
        report.weapon = this;
        report.position = *(u128 *)&location;
        report.velocity = (u128)velocity;
        report.direction = (u128)way;
        weapon_report(&link, WEAPON_EXPIRED, report);
        Entity_kill(this);
        return;
    }

    location = placeAfter(this, seconds);
    speed += acceleration * seconds;
    if (following) {
        Vector goal = weapon_getAimPoint(target.entity, location);
        Vector aim = normalize(subtract(goal, location));
        VectorWords wayWords = (VectorWords)direction;
        Vector way = (Vector)wayWords;
        /* matching device: this copy is a 128-bit number; as packed words it gets another register. */
        s128 aimWords = (s128)aim;
        f32 cosine = getX(dotVec(aim, way)) / (length(aim) * length(way));
        if (cosine < params->traceAngle) {
            following = false;
        } else if (differ((VectorWords)aimWords, wayWords)) {
            VectorMatrix turned = turnAround(cross(way, aim), params->traceRate);
            direction = normalizeInPlace(turn(turned, direction));
        }
    }

    Vector *place = &location;
    WallHit wall;
    Entity *sender = source.entity;
    LineHit_constructAnyRadius(&wall, previous, location, sender, params->collisionRadius, 3, 0);
    if (wall.found) {
        u128 point = wall.point;
        *(u128 *)&location = point;
        EffectNumber effect;
        TextCopy text = params->effMark;
        startScaledEffect(&effect, point, text, (u128)wall.normal, params->scale);
        text = (const TextCopy &)params->seMark;
        weapon_playSound(location, text);
        Entity_kill(this);
        return;
    }
    {
        /* matching device: the previous place has a fixed register. */
        register Vector old asm("vf2") = location;
        previous = old;
        Vector step = scale(scale(direction, speed), seconds);
        location = __builtin_mips5900_vadd(15, old, step, old);
    }
    if (EffectHandle_isAlive(&trail)) {
        LaneRoom fourth(place, 3);
        location = (Vector)simd_Vector_with((u128)location, 3, 1.0f);
        attachEffectTo(&trail, direction, location);
    }
    if (EffectHandle_isAlive(&trail2)) {
        LaneRoom fourth(place, 3);
        location = (Vector)simd_Vector_with((u128)location, 3, 1.0f);
        attachEffectTo(&trail2, direction, location);
    }
}

/* The point "target0", at which others aim: the shot itself. */
inline bool ReturnBullet::getMatrix(u128 point, Matrix *out)
{
    if (sameWords(point, NAME16("target0"))) {
        *(WordRows *)out = placeInWords((u128)location);
        return true;
    }
    return false;
}

/* matching device: a name as eight numbers with a fraction; the copy then stays behind the reading of the size. */
struct NameFloats {
    f32 numbers[8];
} __attribute__((aligned(16)));

/* matching device: startScaledEffect with these types. */
typedef void (*TurnEffectCall)(EffectNumber *out, u128 position, const NameFloats *effect, VectorWords direction, f32 size);

/* matching device: what a search found, without a constructor and destructor. */
struct ShapeListRoom {
    ShapeHit *items;
    s32 count;
    u8 found;
    u8 unknown_09[7];
};

/* matching device: FoundObjects_constructInSphere with these types. */
typedef void (*SearchCall)(ShapeListRoom *out, u128 center, f32 radius, Entity *ignored, u8 kinds);

/* The vector along the ground. */
static inline Vector flatten(Vector value)
{
    s128 v = (s128)value;
    s128 xy;
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    return (Vector)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

/* Objects are told apart by their names here. */
static inline bool isSameObject(const Entity *a, const Entity *b)
{
    return sameWords(a->name.lo, b->name.lo) && sameWords(a->name.hi, b->name.hi);
}

static inline bool isOtherObject(const Entity *a, const Entity *b) { return !isSameObject(a, b); }

/* Somebody hits the shot. If the player is its target, it is thrown back: away from the player along the ground or, when
 * somebody else hit it, into the direction of the hit. If there is an object within searchLength and searchAngle in
 * front of it, it follows the nearest one and its time begins again. If not, the player stays its target; update gives up the
 * player as soon as the angle is too large. A shot with another target ends without an effect, and its listener is told
 * WEAPON_EXPIRED, not WEAPON_WAS_HIT. Each blow counts once, and a blow of the one who sent the shot does nothing. */
inline s32 ReturnBullet::onHit(Entity *striker, s32, const Hit *hit)
{
    HitHistory *history = &hits;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    s32 oldest = hits.next;
    s32 slot = history->next;
    hits.next = oldest == HitHistory::LENGTH - 1 ? 0 : oldest + 1;
    ((HitWords *)history->hits)[slot] = *(const HitWords *)hit;
    if (striker == source.entity)
        return 0;
    ShapeListRoom list;
    EffectNumber effect;
    NameFloats text;
    WeaponReport report;
    if (isPlayer(target.entity)) {
        returned = 1;
        VectorWords way = (VectorWords)normalize(flatten(subtract(location, (Vector)(u128 &)striker->position)));
        if (!isPlayer(striker))
            way = (VectorWords)hit->direction;
        (u128 &)returnDirection = (u128)way;
        f32 minCosine = params->searchAngle;
        f32 radius = params->searchLength;
        s32 found = 0;
        Entity *best = 0;
        f32 nearest;
        ((SearchCall)FoundObjects_constructInSphere)(&list, (u128)location, radius, striker, SHAPE_HITTABLE);
        /* matching device: set after the call, so that the radius keeps a register of its own. */
        nearest = radius;
        if (list.found) {
            for (s32 i = 0; i < list.count; i++) {
                Entity *object = list.items[i].entity;
                if (isOtherObject(object, this) && !isPlayer(object)) {
                    Vector to = object->position, from = location;
                    Vector toward = normalize(subtract(to, from));
                    f32 distance = length(subtract(to, from));
                    f32 cosine = getX(dotVec(toward, (Vector)way)) / (length(toward) * length((Vector)way));
                    if (cosine > minCosine && distance < nearest) {
                        nearest = distance;
                        best = object;
                        found = 1;
                    }
                }
            }
        }
        if (found) {
            EntityHandle_assign(&target, best);
            following = 1;
            speed *= params->returnSpeedRate;
            Vector aim = normalizeInPlace(subtract(EntityHandle_get(&target)->position, location));
            direction = aim;
            time = 0.0f;
        } else {
            speed *= params->returnSpeedRate;
            (u128 &)direction = (u128)way;
        }

        u128 place = (u128)location;
        f32 size = params->scale;
        text = (const NameFloats &)params->effTrail2b;
        ((TurnEffectCall)startScaledEffect)(&effect, place, &text, way, size);
        if (EffectHandle_isAlive(&effect)) {
            /* As in onKill: the second effect is tested, the first one ends. */
            if (EffectHandle_isAlive(&trail2)) {
                EffectHandle_following(&trail)->frames = 0;
                EffectHandle_stop((EffectHandle *)&trail, 1);
            }
            trail2 = effect;
        }
        EntityHandle_assign(&source, striker);
        ((ShapeList &)list).~ShapeList();
    } else {
        Vector way = direction;
        report.weapon = this;
        report.position = (u128 &)location;
        Vector velocity = scale(way, speed);
        (Vector &)report.velocity = velocity;
        (Vector &)report.direction = way;
        weapon_report(&link, WEAPON_EXPIRED, report);
        Entity_kill(this);
    }
    return 1;
}

inline ReturnBullet::~ReturnBullet() throw()
{
    ReturnBullet::onKill();
}

/* The model goes at once, the effect in trail stops and fades away. */
inline void ReturnBullet::onKill()
{
    Scene_deleteModel(defaultLayer(), model);
    if (EffectHandle_isAlive(&trail)) {
        EffectHandle_following(&trail)->frames = 0;
        EffectHandle_stop((EffectHandle *)&trail, 1);
    }
    /* The second effect is tested, but the first one ends again; probably trail2 was meant. */
    if (EffectHandle_isAlive(&trail2)) {
        EffectHandle_following(&trail)->frames = 0;
        EffectHandle_stop((EffectHandle *)&trail, 1);
    }
    if (ownParams)
        delete ownParams;
    model = 0;
    ownParams = 0;
}

/* ---- Exploade ---- */

/* radius gets the start size only in the first interact or update: startRadius is not set yet when it is read here. */
inline Exploade::Exploade(const simd::Octaword &name, const char *kind, u128 place, u128 way, Entity *maker)
    : Entity("Exploade", sizeof(Exploade), name, ENTITY_SHOT), source(maker), serial(nextSerial())
{
    void *table = configPool_findTable("w_explosion.exdb", ExdbExplosionParam_getTypeName());
    /* matching device: one variable for the three names, and the first effect is copied into it before the numbers are read. */
    NameAsWords text(kind);
    ExploadeParams *row = ExdbExplosionParam_findRow(table, text);
    wallCheck = true;
    time = 0.0f;
    params = row;
    radius = startRadius;
    text = (const NameAsWords &)row->effLaunch;
    angle = row->angle;
    duration = row->lifeTime;
    (u128 &)location = place;
    startRadius = row->radiusMin;
    endRadius = row->radiusMax;
    (u128 &)direction = way;
    EffectNumber effect;
    ((EffectCall)startScaledEffect)(&effect, place, text, way, row->effectScale);
    text = (const NameAsWords &)params->seLaunch;
    weapon_playSound(location, text);
}

/* Its effect ends by itself. */
inline void Exploade::onKill() {}

inline void Exploade::preDraw()
{
    position = location;
}

/* Lets the blast grow and ends it when its time is over; interact never sees the full size. The sizes are read
 * from the table again in every frame. */
inline void Exploade::update()
{
    time += game_pictureTime;
    if (duration <= time) {
        Entity_kill(this);
        return;
    }
    startRadius = params->radiusMin;
    endRadius = params->radiusMax;
    radius = (endRadius - startRadius) * (time / duration) + startRadius;
}

/* Hits everything in the sphere of this frame. The way to an object is tested 3 units higher; if a wall is there, then what is
 * within 2 units around that place is hit instead. */
inline void Exploade::interact()
{
    f32 part = time / duration;
    startRadius = params->radiusMin;
    endRadius = params->radiusMax;
    radius = (endRadius - startRadius) * part + startRadius;

    SphereShapes found = FoundObjects_constructInSphere(location, radius, source, SHAPE_HITTABLE);
    for (s32 i = 0; i < found.count; ++i) {
        Entity *target = found.items[i].entity;
        u128 center = ((AimCall)weapon_getAimPoint)(target, (u128)location);
        Vector toward = normalize(subtract((Vector)center, location));
        if (angle > -0.8f && getX(dotVec(toward, direction)) < angle)
            continue;

        bool blocked = false;
        if (wallCheck) {
            Vector up = (Vector)vectorOf(0.0f, 3.0f, 0.0f, 0.0f);
            Vector from = add(location, up);
            Vector to = add((Vector)center, up);
            WallLineHit wall((u128)from, (u128)to, source, 2, 0);
            if (wall.found) {
                SphereShapes near = FoundObjects_constructInSphere((Vector)wall.point, 2.0f, source, SHAPE_HITTABLE);
                for (s32 j = 0; j < near.count; ++j)
                    hit(near.items[j].entity, near.items[j].shape, (u128)location, (u128)near.items[j].entity->position);
                blocked = true;
            }
        }
        if (!blocked)
            hit(target, found.items[i].shape, (u128)location, center);
    }
}

/* Hits one object, with an effect above it and a sound if the hit counts. */
inline void Exploade::hit(Entity *target, s32 shape, u128 from, u128 to)
{
    f32 damage = params->damage;
    u128 attribute = params->damageAttrib;
    Vector way = normalize(subtract(asVector(to), asVector(from)));
    NewHit blow((u128)way, to, damage, attribute, serial);
    if (is(target->onHit(this, shape, &blow), HIT_COUNTS)) {
        if (*(const char *)&params->effHit) {
            EffectNumber effectNumber;
            Vector up = (Vector)makeVecHighFirst(0.0f, 5.0f, 0.0f, 0.0f);
            TextCopy effect = params->effHit;
            Vector above = add(asVector(to), up);
            startScaledEffect(&effectNumber, (u128)above, effect, (const u128 &)direction, 1.0f);
        }
        if (*(const char *)&params->seHit)
        {
            TextCopy sound = params->seHit;
            ((SoundCall)weapon_playSound)(to, sound);
        }
    }
}

/* Shows the sphere, for tests. */
inline void Exploade::draw()
{
    if (isDebugDrawOn())
        DbgDraw_addSphere(&debugDraw(), location, D_00649110, 0, radius);
}

inline Exploade::~Exploade() throw() {}

#endif
