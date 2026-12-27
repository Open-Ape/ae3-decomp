#ifndef GAME_GADGETS_WEAPONS_SHOTS_H
#define GAME_GADGETS_WEAPONS_SHOTS_H

/*
 * The four weapons that fly: Bullet (straight on), Missile (steers to a target), Grenade (in an arc, bounces, explodes after a
 * time) and ThrownStone (falls, bounces off walls). The class names are the original ones, but ThrownStone is called Stone
 * there: so is another class, a block of the stages.
 */

#include "game/gadgets/weapons/common.h"

/* One row of w_bullet.exdb. */
struct BulletParams {
    simd::Octaword name;
    simd::Octaword animation;       /* 0x020: motion of the model, or empty */
    u128 damageAttrib;              /* 0x040: Hit::kind */
    u128 unknown_50;                /* 0x050: the second half of the same text */
    simd::Octaword effHit;          /* 0x060: effects and sounds; empty for none */
    simd::Octaword effLaunch;       /* 0x080 */
    simd::Octaword effMark;         /* 0x0A0: at the wall it strikes */
    simd::Octaword effMiss;         /* 0x0C0: when its time is over */
    simd::Octaword effTrail;        /* 0x0E0 */
    simd::Octaword model;           /* 0x100: or empty */
    simd::Octaword seHit;           /* 0x120 */
    simd::Octaword seLaunch;        /* 0x140 */
    simd::Octaword seMark;          /* 0x160 */
    simd::Octaword seTrail;         /* 0x180: not used by the bullet */
    f32 collisionRadius;            /* 0x1A0: for walls */
    f32 damage;                     /* 0x1A4 */
    f32 life;                       /* 0x1A8: seconds */
    f32 scale;                      /* 0x1AC: of the model, effHit and effTrail; the other effects have size 1 */
    f32 sensorRadius;               /* 0x1B0: for objects */
    f32 shadowRadius;               /* 0x1B4: 0 for no shadow */
    f32 velocity;                   /* 0x1B8: units per second */
    f32 yow;                        /* 0x1BC: "yaw": how fast the model turns around its own upward axis, radians per second */
    s32 pierce;                     /* 0x1C0: not 0: it flies on through what it hits, without effect, sound or report */
    u8 unknown_1C4[0x0C];

    inline BulletParams() NOT_INLINED;
    bool hasAnimation() const
    {
        /* matching device: the empty name is written, although nothing reads it. */
        TextCopy none;
        ((volatile u128 *)none.text)[0] = 0;
        ((volatile u128 *)none.text)[1] = 0;
        bool isEmpty = sameWords(animation.lo, 0) && sameWords(animation.hi, 0);
        return !isEmpty;
    }
    bool modelIs(const TextCopy &other) const { return SAME_NAME(model, other); }
    bool animationIs(const TextCopy &other) const { return SAME_NAME(animation, other); }
};                                  /* 0x1D0 */

/* How a bullet looks for objects. */
enum BulletHitTest {
    HIT_TEST_SPHERE = 0,            /* where it is now */
    HIT_TEST_LINE = 1,              /* on the way since the last frame */
    HIT_TEST_CAPSULE = 2            /* the same with its radius */
};

/* A bullet flies straight on until it hits an object or a wall or its time is over. A target can throw it back: it then flies off
 * for 0.2 seconds, 45 to 90 degrees beside the way it came, and hits no object any more. */
struct Bullet : Entity {
    Vector location;                 /* 0x060: Entity::position follows it in preDraw */
    Vector previous;                 /* 0x070: in the last frame */
    Vector direction;                /* 0x080: length 1 */
    Vector velocity;                 /* 0x090: units per second */
    Vector orientation;              /* 0x0A0: the turn from the z axis to direction, as a quaternion; not used */
    f32 motionTime;                 /* 0x0B0: seconds */
    f32 timeLeft;                   /* 0x0B4: seconds */
    f32 angle;                      /* 0x0B8: of the model around its own upward axis, radians; see BulletParams::yow */
    BulletParams *params;           /* 0x0BC */
    BulletParams *ownParams;        /* 0x0C0: a copy that others may change, made by the first query; or 0 */
    WeaponLink link;                /* 0x0C4 */
    bool hitWall;                   /* 0x0D8 */
    Vector wallNormal;               /* 0x0E0 */
    s32 hitTest;                    /* 0x0F0: BulletHitTest */
    Entity *source;                 /* 0x0F4: who fired it; it does not hit him */
    s64 serial;                     /* 0x0F8: one for its whole life, so that nobody is hurt twice by it */
    bool active;                    /* 0x100: it can hit */
    bool unknown_101;
    ModelObject *model;             /* 0x104: or 0 */
    EffectNumber trail;             /* 0x108 */

    inline Bullet(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source) NOT_INLINED;
    inline virtual ~Bullet() throw();
    inline virtual void *query(u128 part);
    inline virtual void onKill() NOT_INLINED;
    inline virtual void preDraw();
    inline virtual void interact();
    inline virtual void update();
    inline s32 hit(const ShapeList &list, s32 i);
};                                  /* 0x110 */

/* One row of w_missile.exdb. */
struct MissileParams {
    simd::Octaword name;
    simd::Octaword animation;       /* 0x020: not used */
    u128 damageAttrib;              /* 0x040: Hit::kind */
    u128 unknown_50;
    simd::Octaword effHit;          /* 0x060: also at a wall */
    simd::Octaword effLaunch;       /* 0x080 */
    simd::Octaword effMiss;         /* 0x0A0: when its time is over or something hits it */
    simd::Octaword effTrail;        /* 0x0C0 */
    simd::Octaword model;           /* 0x0E0: or empty */
    simd::Octaword seHit;           /* 0x100 */
    simd::Octaword seLaunch;        /* 0x120 */
    simd::Octaword seMiss;          /* 0x140: only when something hits it */
    simd::Octaword seTrail;         /* 0x160: goes on as long as it flies */
    f32 collisionRadius;            /* 0x180: for walls and for what it hits */
    f32 damage;                     /* 0x184 */
    f32 guideClose;                 /* 0x188: while Missile::goal is further than this from the target (level), it goes above it */
    f32 guideVel;                   /* 0x18C: how fast Missile::goal follows the target, units per second */
    f32 guideVoffs;                 /* 0x190: how far above, units */
    f32 launchRandom;               /* 0x194: it starts up to so many degrees beside the wanted direction */
    f32 lifeMax, lifeMin;           /* 0x198: seconds; each missile gets a random time between them */
    f32 scale;                      /* 0x1A0 */
    f32 sensorRadius;               /* 0x1A4: others can hit it here; 0: nobody can */
    f32 shadowRadius;               /* 0x1A8 */
    f32 vectorAccel;                /* 0x1AC: how hard it steers: units per second towards the goal, added in EVERY FRAME */
    f32 velocityMax, velocityMin;   /* 0x1B0: units per second; random between them, then constant */
    u8 unknown_1B8[8];

    inline MissileParams() NOT_INLINED;
    bool modelIs(const TextCopy &other) const { return SAME_NAME(model, other); }
};                                  /* 0x1C0 */

/* A missile steers to a point (goal) that follows the target only slowly. When the target is gone the goal is a fixed point far
 * below the middle of the stage. It can be hit itself. */
struct Missile : Entity {
    Vector location;                /* 0x060 */
    Vector previous;                /* 0x070: in the last frame */
    Vector goal;                    /* 0x080: where it flies to */
    Vector direction;               /* 0x090: length 1 */
    Vector orientation;             /* 0x0A0: as a quaternion */
    Matrix turned;                  /* 0x0B0: the same as a matrix */
    MissileParams *params;          /* 0x0F0 */
    MissileParams *ownParams;       /* 0x0F4: as in Bullet */
    WeaponLink link;                /* 0x0F8 */
    EntityHandle target;            /* 0x10C */
    EntityHandle source;            /* 0x114: who fired it; it does not hit him */
    f32 speed;                      /* 0x11C: units per second */
    f32 timeLeft;                   /* 0x120: seconds */
    s64 serial;                     /* 0x128: as in Bullet */
    bool hitWall;                   /* 0x130 */
    Vector wallNormal;              /* 0x140 */
    ModelObject *model;             /* 0x150: or 0 */
    EffectNumber trail;             /* 0x154 */
    s32 sound;                      /* 0x158: of the flight */

    inline Missile(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *target, Entity *source)
        NOT_INLINED;
    inline virtual ~Missile() throw();
    inline virtual void *query(u128 part);
    inline virtual bool getMatrix(u128 point, Matrix *out);
    inline virtual void onKill() NOT_INLINED;
    inline virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    inline virtual void preDraw();
    inline virtual void interact();
    inline virtual void update();
};                                  /* 0x160 */

/* One row of w_grenade.exdb. */
struct GrenadeParams {
    simd::Octaword name;
    simd::Octaword animation;       /* 0x020: not used */
    u128 damageAttrib;              /* 0x040: Hit::kind */
    u128 unknown_50;
    simd::Octaword effFuse;         /* 0x060: as long as it is there */
    simd::Octaword effHit;          /* 0x080: the explosion */
    simd::Octaword effMiss;         /* 0x0A0: something hits it */
    simd::Octaword markFilename;    /* 0x0C0: a file with named places on the model, or empty */
    simd::Octaword markFuse;        /* 0x0E0: the place where effFuse is */
    simd::Octaword model;           /* 0x100 */
    simd::Octaword seCollide;       /* 0x120: not used */
    simd::Octaword seFuse;          /* 0x140: not used */
    simd::Octaword seHit;           /* 0x160 */
    simd::Octaword seMiss;          /* 0x180 */
    f32 collisionRadius;            /* 0x1A0: for walls */
    f32 damage;                     /* 0x1A4 */
    f32 damageRadius;               /* 0x1A8: of the explosion */
    f32 life;                       /* 0x1AC: seconds until it explodes */
    f32 peakHeight;                 /* 0x1B0: how high above the start the arc goes */
    f32 peakTime;                   /* 0x1B4: seconds until it is there */
    f32 quake;                      /* 0x1B8: how far the picture shakes in the last half second, units */
    f32 reflection;                 /* 0x1BC: the part of the speed that is left when it bounces */
    f32 scale;                      /* 0x1C0 */
    f32 sensorRadius;               /* 0x1C4: others can hit it here */
    f32 shadowRadius;               /* 0x1C8 */
    u8 unknown_1CC[4];

    inline GrenadeParams() NOT_INLINED;
    bool markFilenameIs(const TextCopy &other) const { return SAME_NAME(markFilename, other); }
};                                  /* 0x1D0 */

/* A thrown grenade flies in an arc through the place it is thrown to, bounces off the ground and lies still when it is slow. In
 * the last half second it blinks red. When its time is over it explodes. Whoever hits it before that ends it without an
 * explosion. */
struct Grenade : Entity {
    Vector location;                /* 0x060 */
    Vector previous;                /* 0x070: in the last frame */
    Vector velocity;                /* 0x080: units per second */
    Vector acceleration;            /* 0x090: units per second each second */
    Vector goal;                    /* 0x0A0: where it was thrown to; not used later */
    Vector orientation;             /* 0x0B0: as a quaternion; always (0, 0, 0, 1) */
    Vector turn;                    /* 0x0C0: an axis across the flight and in w a random angle; not used */
    f32 timeLeft;                   /* 0x0D0: seconds */
    GrenadeParams *params;          /* 0x0D4 */
    GrenadeParams *ownParams;       /* 0x0D8: as in Bullet */
    WeaponLink link;                /* 0x0DC */
    s64 serial;                     /* 0x0F0: not used: every hit gets a number of its own */
    bool stopped;                   /* 0x0F8: it lies still */
    ModelObject *model;             /* 0x0FC */
    EffectNumber trail;             /* 0x100: of the fuse */

    inline Grenade(const simd::Octaword &name, const char *kind, u128 position, u128 target) NOT_INLINED;
    inline virtual ~Grenade() throw();
    inline virtual void *query(u128 part);
    inline virtual bool getMatrix(u128 point, Matrix *out);
    inline virtual void onKill() NOT_INLINED;
    inline virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    inline virtual void preDraw();
    inline virtual void interact();
    inline virtual void update();
};                                  /* 0x110 */

/* One row of w_stone.exdb. */
struct StoneParams {
    simd::Octaword name;
    simd::Octaword attribute;       /* 0x020: any of the three letters of StoneAttribute */
    simd::Octaword animation;       /* 0x040: not used */
    u128 damageAttrib;              /* 0x060: Hit::kind */
    u128 unknown_70;
    simd::Octaword effCollide;      /* 0x080: it bounces off something */
    simd::Octaword effDestroy;      /* 0x0A0: something hits it */
    simd::Octaword effHit;          /* 0x0C0 */
    simd::Octaword effLaunch;       /* 0x0E0 */
    simd::Octaword effTrail;        /* 0x100 */
    simd::Octaword model;           /* 0x120 */
    simd::Octaword seCollide;       /* 0x140 */
    simd::Octaword seDestroy;       /* 0x160: not used */
    simd::Octaword seHit;           /* 0x180 */
    simd::Octaword seLaunch;        /* 0x1A0 */
    f32 collisionRadius;            /* 0x1C0: for walls */
    f32 damage;                     /* 0x1C4 */
    f32 gravity;                    /* 0x1C8: units per second each second */
    f32 life;                       /* 0x1CC: seconds */
    f32 reflection;                 /* 0x1D0: the part of the speed that is left when it bounces; 0: it is gone at once */
    f32 scale;                      /* 0x1D4 */
    f32 sensorRadius;               /* 0x1D8: for objects, and others can hit it here */
    f32 shadowRadius;               /* 0x1DC */
    f32 velocity;                   /* 0x1E0: units per second */
    u8 unknown_1E4[0x0C];

    inline StoneParams() NOT_INLINED;
};                                  /* 0x1F0 */

/* The column "Attribute" as bits, one for each of three Japanese letters. The words are what the letters mean. */
enum StoneAttribute {
    STONE_TURNS = 1,                /* "turn": the model looks where it flies; without it, it spins around a random axis */
    STONE_LOBBED = 2,               /* "vertical": it is thrown up with the speed of the table and comes down at the target */
    STONE_STRAIGHT = 4              /* "straight": it flies straight to the target without falling */
};

/* A thrown stone falls and bounces off walls, off objects that throw it back, and when somebody hits it. After a wall or an object
 * it hits nothing more; after a blow it still does. From the second bounce on it blinks. The fourth one ends it, or the second or
 * third if it hardly goes up after it. */
struct ThrownStone : Entity {
    Vector location;                /* 0x060 */
    Vector previous;                /* 0x070: in the last frame */
    Vector direction;               /* 0x080: length 1 */
    Vector acceleration;            /* 0x090: units per second each second */
    Vector velocity;                /* 0x0A0: units per second */
    Matrix turned;                  /* 0x0B0: how the model is turned */
    Matrix spin;                    /* 0x0F0: the turn of one frame */
    f32 timeLeft;                   /* 0x130: seconds */
    bool looksAhead;                /* 0x134: STONE_TURNS */
    bool active;                    /* 0x135: it can hit */
    bool collideDone;               /* 0x136: effCollide has been played; it comes only once */
    s32 bounces;                    /* 0x138 */
    StoneParams *params;            /* 0x13C */
    StoneParams *ownParams;         /* 0x140: as in Bullet */
    WeaponLink link;                /* 0x144 */
    EntityHandle source;            /* 0x158: who threw it; it does not hit him */
    s64 serial;                     /* 0x160: not used: every hit gets a number of its own */
    bool hitWall;                   /* 0x168 */
    Vector wallNormal;              /* 0x170 */
    ModelObject *model;             /* 0x180 */
    EffectNumber trail;             /* 0x184 */

    inline ThrownStone(const simd::Octaword &name, const char *kind, u128 position, u128 target, Entity *source) NOT_INLINED;
    inline virtual ~ThrownStone() throw();
    inline virtual void *query(u128 part);
    inline virtual bool getMatrix(u128 point, Matrix *out);
    inline virtual void onKill() NOT_INLINED;
    inline virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    inline virtual void preDraw();
    inline virtual void interact();
    inline virtual void update();
    inline void bounce(Vector normal) NOT_INLINED;
};                                  /* 0x190 */

extern "C" {
ThrownStone *ThrownStone_create(const simd::Octaword &name, const char *kind, u128 position, u128 target, Entity *source);
s32 ExdbStoneParam_getTypeName();
StoneParams *ExdbStoneParam_findRow(void *table, const simd::Octaword &kind);
Grenade *Grenade_create(const simd::Octaword &name, const char *kind, u128 position, u128 target);
s32 ExdbGrenadeParam_getTypeName();
GrenadeParams *ExdbGrenadeParam_findRow(void *table, const simd::Octaword &kind);
Missile *Missile_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *target,
                        Entity *source);
s32 ExdbMissileParam_getTypeName();
MissileParams *ExdbMissileParam_findRow(void *table, const simd::Octaword &kind);
Bullet *Bullet_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source);

/* The rows of the tables by name. */
s32 ExdbBulletParam_getTypeName();
BulletParams *ExdbBulletParam_findRow(void *table, const simd::Octaword &kind);
}

/* The rest of this file is the functions that the original had inside the classes. */

/* ---- Bullet ---- */

inline BulletParams::BulletParams() {}

/* kind: the name of the row in the table. direction need not have a length of 1. */
inline Bullet::Bullet(const simd::Octaword &name, const char *kind, u128 place, u128 heading, Entity *shooter)
    : Entity("Bullet", sizeof(Bullet), name, ENTITY_SHOT)
{
    CLEAR_LINK(link);
    s64 number = D_006A2F28++;
    source = shooter;
    CLEAR_EFFECT(trail);
    serial = number;
    void *table = configPool_findTable("w_bullet.exdb", ExdbBulletParam_getTypeName());
    BulletParams *row = ExdbBulletParam_findRow(table, TextCopy(kind));
    params = row;
    ownParams = 0;
    (u128 &)previous = (u128 &)location = place;
    Vector way = normalize((Vector)heading);
    (u128 &)velocity = bits(scale(way, row->velocity));
    (u128 &)direction = (u128)way;
    angle = 0.0f;
    timeLeft = row->life;
    motionTime = 0.0f;
    orientation = turnBetween((Vector)vectorOf(0.0f, 0.0f, 1.0f, 0.0f), way);
    position = (Vector)place;
    if (params->modelIs(NoName())) {
        model = 0;
    } else {
        model = Scene_createModel(defaultLayer(), params->model,
                              translation(location) * matrix_facing(direction) * turnAroundY(angle) * scaling(params->scale), 0);
        const simd::Octaword &animation = params->animation;
        if (!params->animationIs(NoName()))
            Animator_setMotionByName(model->animator, animation);
    }
    EffectNumber effect;
    startScaledEffect(&effect, (const u128 &)location, TextCopy(params->effLaunch), (const u128 &)direction, 1.0f);
    weapon_playSound(location, TextCopy(params->seLaunch));
    startScaledEffect(&effect, (u128)location, TextCopy(params->effTrail), (const u128 &)direction, params->scale);
    trail = effect;
    if (EffectHandle_isAlive(&trail)) {
        Matrix where;
        Matrix_fromYAxis(&where, negate(direction), location);
        EffectPlacement_setMatrix(EffectHandle_placement(&trail), where);
    }
    active = true;
    hitWall = false;
    hitTest = HIT_TEST_SPHERE;
    f32 radius = params->sensorRadius;
    /* One that flies further than its radius in a frame would jump over things. */
    if (!(params->velocity * game_pictureTime < radius))
        hitTest = radius == 0.0f ? HIT_TEST_LINE : HIT_TEST_CAPSULE;
    unknown_101 = false;
}

/* The bullet as a weapon, for others. They get a copy of the row of its own; what the constructor has used already (velocity, life)
 * does not change any more. */
inline void *Bullet::query(u128 part)
{
    if (!sameWords(part, WEAPON_PART.name))
        return 0;
    if (!ownParams) {
        BulletParams *own = new BulletParams;
        ownParams = own;
        /* matching device: copied as 128-bit numbers; the other weapons copy the struct. */
        struct Words { u128 words[sizeof(BulletParams) / 16]; };
        *(Words *)own = *(const Words *)params;
        params = ownParams;
        link.params = ownParams;
        link.kind = WEAPON_BULLET;
    }
    return &link;
}

/* Every frame: puts the model and the shadow to where the bullet is. It enters no shape, so nobody can hit it. */
inline void Bullet::preDraw()
{
    position = location;
    if (model) {
        Matrix place = translation(location) * matrix_facing(direction) * turnAroundY(angle) * scaling(params->scale);
        Model_setMatrix(model, &place);
    }
    if (params->shadowRadius != 0.0f)
        shadow_addBelow(location, 0, params->shadowRadius, SHADOW_DEPTH);
}

/* Called once when the bullet ends. The model goes at once; the trail stops and fades away. */
inline void Bullet::onKill()
{
    Scene_deleteModel(defaultLayer(), model);
    if (EffectHandle_isAlive(&trail)) {
        EffectHandle_following(&trail)->frames = 0;
        EffectHandle_stop((EffectHandle *)&trail, 1);
    }
    if (ownParams)
        delete ownParams;
    model = 0;
    ownParams = 0;
}

/* Hits object number i of a list. Returns what its onHit says (HitResult). */
inline s32 Bullet::hit(const ShapeList &list, s32 i)
{
    HitWords blow;
    Entity *target = list.items[i].entity;
    f32 damage = params->damage;
    s32 shape = list.items[i].shape;
    u128 kind = params->damageAttrib;
    blow.direction = bits(normalize(velocity));
    blow.position = (u128)location;
    blow.power = damage;
    blow.kind = kind;
    blow.serial = serial;
    return target->onHit(this, shape, (const Hit *)&blow);
}

/* Every frame: looks for objects at its place and hits them. It ends at a hit that counts or at a wall; an object can throw it
 * back. */
inline void Bullet::interact()
{
    s32 thrownBack = 0;
    s32 hitSomething = 0;
    if (active) {
        switch (hitTest) {
        case HIT_TEST_SPHERE: {
            SphereShapes list = FoundObjects_constructInSphere(location, params->sensorRadius, source, SHAPE_HITTABLE);
            for (s32 i = 0; i < list.count; ++i) {
                s32 result = hit(list, i);
                if (is(result, HIT_COUNTS)) {
                    hitSomething = 1;
                    link.target = list.items[i].entity;
                }
                if (is(result, HIT_THROWN_BACK))
                    thrownBack = 1;
            }
            break;
        }
        case HIT_TEST_LINE: {
            LineShapes list = FoundObjects_constructOnLine(previous, location, source, SHAPE_HITTABLE);
            for (s32 i = 0; i < list.count; ++i) {
                s32 result = hit(list, i);
                if (is(result, HIT_COUNTS)) {
                    hitSomething = 1;
                    link.target = list.items[i].entity;
                }
                if (is(result, HIT_THROWN_BACK))
                    thrownBack = 1;
            }
            break;
        }
        case HIT_TEST_CAPSULE: {
            CapsuleShapes list = FoundObjects_constructInCapsule(previous, location, params->sensorRadius, source, SHAPE_HITTABLE);
            for (s32 i = 0; i < list.count; ++i) {
                s32 result = hit(list, i);
                if (is(result, HIT_COUNTS)) {
                    hitSomething = 1;
                    link.target = list.items[i].entity;
                }
                if (is(result, HIT_THROWN_BACK))
                    thrownBack = 1;
            }
            break;
        }
        }
    }
    if (hitSomething && !params->pierce) {
        EffectNumber started;
        startScaledEffect(&started, (const u128 &)location, TextCopy(params->effHit),
                      bits(negate((Vector)(const u128 &)direction)), params->scale);
        weapon_playSound(location, TextCopy(params->seHit));
        WeaponReport report;
        u128 place = (u128)location;
        u128 speed = (u128)velocity;
        report.direction = bits(normalize(direction));
        report.weapon = this;
        report.position = place;
        report.velocity = speed;
        weapon_report(&link, WEAPON_HIT_OBJECT, report);
        Entity_kill(this);
    } else if (thrownBack) {
        direction = scale(direction, -1.0f);
        velocity = scale(velocity, -1.0f);
        timeLeft = 0.2f;
        active = false;
        Matrix turned = matrix_facing(direction) * rotationZ(randomBetween(-PI, PI))
            * rotationX(randomBetween(PI / 4.0f, PI / 2.0f));
        Vector forward = (Vector)pack(0.0f, 0.0f, 1.0f, 0.0f);
        f32 speed = length(velocity);
        Vector way = transform(turned, forward);
        direction = way;
        Vector flight = scale(way, speed);
        velocity = flight;
        /* away from the object at once: three frames of its way, but at most 10 units */
        f32 step = length(flight) * game_pictureTime * 3.0f;
        step = step >? 0.0f;
        f32 limited = step <? 10.0f;
        Vector offset = scale(way, limited);
        location = add(location, offset);
    } else if (hitWall) {
        EffectNumber started;
        startScaledEffect(&started, (const u128 &)location, TextCopy(params->effMark), (const u128 &)wallNormal, 1.0f);
        weapon_playSound(location, TextCopy(params->seMark));
        WeaponReport report;
        report.weapon = this;
        report.position = (u128)location;
        report.velocity = (u128)velocity;
        report.direction = (const u128 &)wallNormal;
        weapon_report(&link, WEAPON_HIT_WALL, report);
        if (stage_isSnakeGame())
            makeNoise(location, NOISE_BULLET);
        Entity_kill(this);
    }
}

/* Every frame: moves the bullet on. A wall on the way of the last frame stops it; interact deals with that. */
inline void Bullet::update()
{
    f32 seconds = game_pictureTime;
    motionTime += seconds;
    if (model) {
        Animator *animator = model->animator;
        /* matching device: volatile, so that params is read before the empty name is written. */
        if ((*(BulletParams *volatile *)&params)->hasAnimation()) {
            if (motionTime >= Animator_getLength(animator, 0))
                motionTime = 0.0f;
            Animator_setFirstTime(animator, motionTime);
        }
    }
    timeLeft -= seconds;
    if (timeLeft <= 0.0f) {
        TextCopy effect = params->effMiss;
        EffectNumber started;
        startScaledEffect(&started, (const u128 &)location, effect, (u128)direction, 1.0f);
        WeaponReport report;
        report.weapon = this;
        report.position = (u128)location;
        report.velocity = (u128)velocity;
        report.direction = (const u128 &)direction;
        weapon_report(&link, WEAPON_EXPIRED, report);
        Entity_kill(this);
        return;
    }
    WallHit wall(previous, location, source, params->collisionRadius, 3);
    if (wall.found) {
        s32 yes = true;
        /* matching device: sets the flag up before the point is loaded. */
        while (0) {}
        u128 point = wall.point;
        (u8 &)hitWall = yes;
        /* matching device: keep the flag live through the byte store. */
        asm("" : : "r"(yes));
        (u128 &)wallNormal = wall.normal;
        location = (Vector)point;
        return;
    }
    angle += params->yow * seconds;
    Vector place = location;
    previous = place;
    Vector way = scale(velocity, seconds);
    location = add(place, way);
    if (EffectHandle_isAlive(&trail)) {
        /* w counts as 1 for a place.
         * matching device: the lane goes through the stack. */
        Lane w(&location, 3);
        /* matching device: the matrices without constructors, and the addresses of two of them taken at this moment. */
        MatrixRows space, stretched, size, workSpace;
        Matrix *place, *work;
        asm("la %0,%1" : "=r"(place) : "m"(space), "m"(w.vector));
        asm("la %0,%1" : "=r"(work) : "m"(workSpace));
        location = asVector(simd_Vector_with((const u128 &)location, w.index, 1.0f));
        Matrix_construct(place);
        Matrix_fromYAxis(place, negate(direction), location);
        EffectObject *effect = EffectHandle_placement(&trail);
        size = *scaleInto(work, params->scale);
        Matrix_construct(&stretched);
        Matrix_multiply((Matrix *)&stretched, place, (const Matrix *)&size);
        EffectPlacement_setMatrix(effect, *(const Matrix *)&stretched);
    }
}

inline Bullet::~Bullet() throw()
{
    Bullet::onKill();
}

/* ---- Missile ---- */

inline MissileParams::MissileParams() {}

/* heading need not have a length of 1. shooter can be 0. The first goal is guideVoffs above the start, so it climbs at first. */
inline Missile::Missile(const simd::Octaword &name, const char *kind, u128 place, u128 heading, Entity *aimedAt, Entity *shooter)
    /* matching device: link is cleared here, between the matrix and the handles. */
    : Entity("Missile", sizeof(Missile), name, ENTITY_SHOT), target(({ CLEAR_LINK(link); aimedAt; })), source(shooter)
{
    /* matching device: this and one, below, are used only further down, for the height of the goal. */
    Vector *aim = &goal;
    sound = 0;
    CLEAR_EFFECT(trail);
    s64 number = D_006A2F28++;
    serial = number;
    void *table = configPool_findTable("w_missile.exdb", ExdbMissileParam_getTypeName());
    params = ExdbMissileParam_findRow(table, TextCopy(kind));
    ownParams = 0;
    previous = (Vector)place;
    (u128 &)location = place;
    direction = normalizeInPlace((Vector)heading);
    s32 one = 1;
    u128 axis = randomHorizontalDirection();
    {
        /* The axis is level and random: along the flight it changes nothing, across it launchRandom in full. */
        RowMatrix turn = rotationAround(axis, params->launchRandom * DEGREE * 0.5f);
        direction = transform(turn, direction);
    }
    orientation = turnBetween((Vector)vectorOf(0.0f, 0.0f, 1.0f, 0.0f), direction);
    {
        RowMatrix t = rowRotation(orientation);
        COPY_ROWS(turned, t);
    }
    speed = Random_float(&gameRandom, params->velocityMin, params->velocityMax);
    (u128 &)goal = (u128)location;
    /* matching device: the second Lane is a copy of the first. */
    Lane first(aim, one);
    Lane height(first);
    height = numberOf(asVector((u128)location), 1) + params->guideVoffs;
    timeLeft = Random_float(&gameRandom, params->lifeMin, params->lifeMax);
    if (params->modelIs(NoName())) {
        model = 0;
    } else {
        model = Scene_createModel(defaultLayer(), TextCopy((const char *)&params->model),
                              rowTranslation(location) * turned * rowScaling(params->scale), 0);
    }
    (u128 &)position = (u128)location;
    TextCopy text = params->effLaunch;
    EffectNumber effect;
    startScaledEffect(&effect, (u128)location, text, (const u128 &)direction, params->scale);
    text = params->seLaunch;
    weapon_playSound(location, text);
    text = params->effTrail;
    startScaledEffect(&effect, (const u128 &)location, text, (u128)direction, params->scale);
    trail = effect;
    TextCopy flight = params->seTrail;
    sound = weapon_playSound(inOrder(location), flight);
    hitWall = false;
}

/* As Bullet::query. */
inline void *Missile::query(u128 part)
{
    if (!sameWords(part, WEAPON_PART.name))
        return 0;
    if (!ownParams) {
        MissileParams *own = new MissileParams;
        ownParams = own;
        *own = *params;
        link.kind = WEAPON_MISSILE;
        params = ownParams;
        link.params = ownParams;
    }
    return &link;
}

/* Every frame. Others can hit it if the table gives it a sensorRadius. */
inline void Missile::preDraw()
{
    position = location;
    if (model) {
        Matrix place = translation(location) * turned * scaling(params->scale);
        Model_setMatrix(model, &place);
    }
    if (params->sensorRadius > 0.0f)
        collision_addSphere(SHAPE_HITTABLE, (u128)location, params->sensorRadius, this, 0);
    shadow_addBelow(location, 0, params->shadowRadius, SHADOW_DEPTH);
}

/* Every frame: hits the objects at its place, but only monkeys, enemies, bosses, the player and what belongs to the stage. The
 * missile ends with its first hit or at a wall. */
inline void Missile::interact()
{
    s32 hitSomething = 0;
    Entity *shooter = source.entity;
    u128 center = (u128)location;
    SphereShapes list = FoundObjects_constructInSphere((Vector)center, params->collisionRadius, shooter, SHAPE_HITTABLE);
    Hit hit;
    for (s32 i = 0; i < list.count; ++i) {
        static const EntityKinds targets(ENTITY_BOSS, ENTITY_ENEMY, ENTITY_MONKEY, ENTITY_PLAYER, ENTITY_GIMMICK, 0, 0, 0);
        Entity *object = list.items[i].entity;
        if (object == this)
            continue;
        if (!(targets.bits & 1 << object->kind))
            continue;
        s32 shape = list.items[i].shape;
        f32 damage = params->damage;
        u128 kind = params->damageAttrib;
        Vector way = normalizeInPlace(direction);
        u128 place = (u128)location;
        s64 number = serial;
        (u128 &)hit.direction = (u128)way;
        (u128 &)hit.position = place;
        hit.power = damage;
        hit.kind = kind;
        hit.serial = number;
        if (object->onHit(this, shape, &hit)) {
            link.target = list.items[i].entity;
            hitSomething = 1;
        }
    }
    if (hitSomething) {
        EffectNumber started;
        TextCopy name = params->effHit;
        startScaledEffect(&started, (const u128 &)location, name, bits(negate(direction)), params->scale);
        name = params->seHit;
        weapon_playSound(location, name);
        WeaponReport report;
        report.weapon = this;
        report.position = (const u128 &)location;
        report.velocity = bits(scale(direction, speed));
        report.direction = (u128)direction;
        weapon_report(&link, WEAPON_HIT_OBJECT, report);
        Entity_kill(this);
    } else if (hitWall) {
        EffectNumber started;
        TextCopy name = params->effHit;
        startScaledEffect(&started, (u128)location, name, (const u128 &)wallNormal, params->scale);
        name = params->seHit;
        weapon_playSound(location, name);
        WeaponReport report;
        report.weapon = this;
        report.position = (u128)location;
        report.velocity = bits(scale(direction, speed));
        report.direction = (const u128 &)wallNormal;
        weapon_report(&link, WEAPON_HIT_WALL, report);
        Entity_kill(this);
    }
}

/* Where others aim at when they aim at the missile. */
inline bool Missile::getMatrix(u128 point, Matrix *out)
{
    static const Name16 PLACE = {"target0"};
    if (sameWords(point, PLACE.name)) {
        *(TranslationRows *)out = translationRows(location);
        return true;
    }
    return false;
}

/* Something hits it: it bursts without hitting anybody. */
inline s32 Missile::onHit(Entity *, s32, const Hit *)
{
    WeaponReport report;
    EffectNumber started;
    u128 place = (u128)location;
    Vector way = direction;
    Vector flight = scale(way, speed);
    Vector heading = normalizeInPlace(way);
    report.position = place;
    report.velocity = (u128)flight;
    report.weapon = this;
    report.direction = (u128)heading;
    weapon_report(&link, WEAPON_WAS_HIT, report);
    u128 at = (const u128 &)location;
    u128 along = (const u128 &)direction;
    TextCopy name = params->effMiss;
    startScaledEffect(&started, at, name, along, 1.0f);
    name = params->seMiss;
    weapon_playSound(location, name);
    Entity_kill(this);
    return HIT_COUNTS;
}

static inline bool isShorter(Vector a, Vector b) { return length(a) < length(b); }

/* Every frame. The point it flies to moves towards the target, or guideVoffs above it from far away. The missile turns to this
 * point as if vectorAccel was added to its velocity in every frame, and keeps its speed. */
inline void Missile::update()
{
    f32 seconds = game_pictureTime;
    timeLeft -= seconds;
    if (timeLeft <= 0.0f) {
        EffectNumber started;
        TextCopy name = params->effMiss;
        startScaledEffect(&started, (u128)location, name, (const u128 &)direction, params->scale);
        WeaponReport report(this, location, scale(direction, speed), normalize(direction));
        weapon_report(&link, WEAPON_EXPIRED, report);
        Entity_kill(this);
        return;
    }
    if (isAlive(EntityHandle_get(&target))) {
        Entity *object = target.entity;
        Vector place = location;
        Vector aim = weapon_getAimPoint(object, place);
        u128 middle = (u128)EntityHandle_get(&target)->position;
        u128 way = bits(subtract(aim, goal));
        if (length((Vector)withY(way, 0.0f)) > params->guideClose) {
            Lane(&aim, 1) = Lane(&aim, 1) + params->guideVoffs;
            way = bits(subtract(aim, goal));
        }
        Vector step = scale(scale(normalize((Vector)way), params->guideVel), seconds);
        if (isShorter((Vector)way, step))
            goal = (Vector)middle;
        else
            goal = add(goal, step);
    } else {
        /* The target is gone: dive, somewhere below the middle of the stage. */
        goal = (Vector)vectorOf(0.0f, -1000.0f, 0.0f, 0.0f);
    }

    Vector aim = normalize(subtract(goal, location));
    /* matching device: scale and, below, normalize written out, so that the push and the new direction are one variable. */
    Vector heading = __builtin_mips5900_vmulf(15, aim, params->vectorAccel * seconds, aim);
    Vector now = direction;
    Vector sum = add(scale(scale(now, speed), seconds), heading);
    heading = __builtin_mips5900_vmul(15, sum, sum, sum);
    heading = __builtin_mips5900_vaddbc(11, heading, heading, 2, heading);
    heading = __builtin_mips5900_vaddbc(15, heading, heading, 4, heading);
    heading = __builtin_mips5900_vmulf(15, sum, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, heading, 1)), heading);
    Vector turn = normalizeQuaternion(simd_multiplyQuaternions(turnBetween(now, heading), orientation));
    orientation = turn;
    MatrixRows basis;
    Matrix made;
    basis = *Matrix_fromQuaternion(&made, turn);
    COPY_ROWS(turned, basis);
    (u128 &)direction = bits(transform(basis, (Vector)makeVecHighFirst(0.0f, 0.0f, 1.0f, 0.0f)));
    (u128 &)previous = bits(location);
    (u128 &)location = bits(add(location, scale(scale(asVector((const u128 &)direction), speed), seconds)));
    WallHit wall;
    LineHit_constructAnyRadius(&wall, asVector((const u128 &)previous), asVector((const u128 &)location), 0, params->collisionRadius, 3, 0);
    if (wall.found) {
        hitWall = true;
        (u128 &)location = wall.point;
        (u128 &)wallNormal = wall.normal;
        return;
    }
    if (EffectHandle_isAlive(&trail)) {
        /* matching device: the matrix from above once more. */
        Matrix_construct(&made);
        Matrix_fromYAxis(&made, negate(direction), location);
        EffectPlacement_setMatrix(EffectHandle_placement(&trail), made);
    }
}

/* Called once when the missile ends. As Bullet::onKill; the sound of the flight ends too. */
inline void Missile::onKill()
{
    if (model)
        Scene_deleteModel(defaultLayer(), model);
    if (EffectHandle_isAlive(&trail)) {
        EffectHandle_following(&trail)->frames = 0;
        EffectHandle_stop((EffectHandle *)&trail, 1);
    }
    if (ownParams)
        delete ownParams;
    if ((u8)SHandle_isAlive(sound))
        sound_stop(sound, 1);
    model = 0;
    ownParams = 0;
    sound = 0;
}

inline Missile::~Missile() throw()
{
    Missile::onKill();
}

/* ---- Grenade ---- */

inline GrenadeParams::GrenadeParams() {}

/* The arc: up to peakHeight in peakTime seconds, then down to the height of the target. The speed along the ground is such that it
 * comes there at the target. */
inline Grenade::Grenade(const simd::Octaword &name, const char *kind, u128 start, u128 target)
    : Entity("Grenade", sizeof(Grenade), name, ENTITY_SHOT)
{
    CLEAR_LINK(link);
    s64 number = D_006A2F28++;
    CLEAR_EFFECT(trail);
    serial = number;
    void *table = configPool_findTable("w_grenade.exdb", ExdbGrenadeParam_getTypeName());
    GrenadeParams *row = ExdbGrenadeParam_findRow(table, TextCopy(kind));
    (u128 &)position = start;
    params = row;
    ownParams = 0;
    (u128 &)location = start;
    (u128 &)previous = start;
    (u128 &)goal = target;

    f32 height = params->peakHeight;
    f32 duration = params->peakTime;
    Vector way = difference((Vector)target, (Vector)start);
    f32 speed = (height + height) / duration;
    f32 gravity = height * -2.0f / (duration * duration);
    acceleration = scaledCopy(unitY(), gravity);
    f32 up = getY((Vector)bits(difference((Vector)target, (Vector)start)));
    f32 time = duration + __builtin_sqrtf(((speed * speed) / (gravity * gravity) + (up + up) / gravity) >? 0.0f);
    u128 flight = withY(bits(scaledCopy(way, 1.0f / time)), speed);
    velocity = (Vector)flight;

    u128 upwards = pack(0.0f, 1.0f, 0.0f, 0.0f);
    Vector side = cross((Vector)flight, (Vector)upwards);
    f32 angle = Random_float(&gameRandom, 0.05f, 0.2f);
    orientation = (Vector)pack(0.0f, 0.0f, 0.0f, 1.0f);
    (u128 &)turn = withW(normalizeInPlace(side), angle);
    timeLeft = params->life;
    model = Scene_createModel(defaultLayer(), TextCopy((const char *)&params->model),
                          translation(location) * rotation(orientation) * scaling(params->scale), 0);
    if (!params->markFilenameIs(NoName()))
        ShapeFiles_applyTo(getShapeFiles(), params->markFilename, model);
    stopped = false;
    TextCopy text = params->effFuse;
    EffectNumber effect;
    startScaledEffect(&effect, (u128)location, text, upwards, 1.0f);
    trail = effect;
}

/* As Bullet::query. */
inline void *Grenade::query(u128 part)
{
    if (!sameWords(part, WEAPON_PART.name))
        return 0;
    if (!ownParams) {
        GrenadeParams *own = new GrenadeParams;
        ownParams = own;
        *own = *params;
        link.kind = WEAPON_GRENADE;
        params = ownParams;
        link.params = ownParams;
    }
    return &link;
}

/* Every frame. */
inline void Grenade::preDraw()
{
    (u128 &)position = (u128)location;
    collision_addSphere(SHAPE_HITTABLE, (u128)location, params->sensorRadius, this, 0);
    Matrix place = translation(location) * rotation(orientation) * scaling(params->scale);
    Model_setMatrix(model, &place);
    shadow_addBelow(location, 0, params->shadowRadius, SHADOW_DEPTH);
}

/* Every frame, but it acts only when its time is over: it explodes and hits everything within damageRadius, also who threw it. */
inline void Grenade::interact()
{
    if (timeLeft < 0.0f) {
        SphereShapes list = FoundObjects_constructInSphere(location, params->damageRadius, this, SHAPE_HITTABLE);
        for (s32 i = 0; i < list.count; ++i) {
            Entity *object = list.items[i].entity;
            if (object == this)
                continue;
            /* matching device: the number of the shape goes straight into the register for the call. */
            register s32 shape asm("a2") = list.items[i].shape;
            VectorWords none = wordPair(0.0f, 0.0f);
            NewHitWords hit((u128)__builtin_mips5900_ppacw(none, none), (const u128 &)location, params->damage,
                            params->damageAttrib, shape);
            object->onHit(this, shape, (const Hit *)&hit);

            link.target = list.items[i].entity;
            WeaponReport report;
            u128 place = (u128)location;
            VectorWords up = __builtin_mips5900_ppacw(none, wordPair(0.0f, 1.0f));
            report.weapon = this;
            report.position = place;
            report.velocity = (u128)up;
            report.direction = (u128)up;
            weapon_report(&link, WEAPON_HIT_OBJECT, report);
        }
        EffectNumber started;
        TextCopy text = params->effHit;
        VectorWords up = __builtin_mips5900_ppacw(wordPair(0.0f, 0.0f), wordPair(0.0f, 1.0f));
        startScaledEffect(&started, (const u128 &)location, text, (u128)up, params->scale);
        text = params->seHit;
        weapon_playSound(location, text);
        Entity_kill(this);
        if (EffectHandle_isAlive(&trail))
            EffectHandle_remove((EffectHandle *)&trail);
    }
}

/* Every frame: flies, bounces, blinks near its end and takes the fuse along. */
inline void Grenade::update()
{
    f32 seconds = game_pictureTime;
    timeLeft -= seconds;
    if (timeLeft <= 0.5f && model) {
        /* ten times per second */
        f32 brightness = lesser(greater(fastSin(timeLeft * 62.83184433f), 0.0f), 1.0f);
        Vector red = (Vector)vectorOf(1.0f, 0.0f, 0.0f, 1.0f);
        Model_enableTint(model, 1);
        Model_setTintShare(model, brightness);
        Model_setTintColor(model, asPoint(red));
        f32 quake = params->quake;
        cameras_shake(quake, 4.0f, 0.2f, 0.0f);
    }
    if (!stopped) {
        laneOf(location, 3) = 1.0f;
        laneOf(velocity, 3) = 0.0f;
        WallHit wall;
        f32 radius = params->collisionRadius;
        Vector flight = velocity;
        Vector step = scale(flight, seconds);
        Vector from = location;
        /* matching device: the velocity stays live until the start point is loaded (unused operand). */
        asm("" : "+j"(from) : "j"(flight));
        /* matching device: the last argument is cleared after the radius is loaded (unused operand). */
        register s32 none asm("t1");
        asm("move %0,$0" : "=r"(none) : "f"(radius));
        LineHit_constructAnyRadius(&wall, from, add(from, step), 0, radius, 0, none);
        if (wall.found) {
            f32 reflection = params->reflection;
            f32 against = getX(dotVec((Vector)wall.normal, velocity));
            f32 part = numberInCopy((Vector)wall.point, 3);
            /* part is the way up to the wall, rest the one after it: probably swapped by mistake in the original. */
            f32 rest = 1.0f - part;
            location = add(location, scale(scale(velocity, rest), seconds));
            velocity = scale(add(velocity, scale((Vector)wall.normal, against * -2.0f)), reflection);
            /* slower than 5 units per second: it lies still */
            if (length(velocity) < 5.0f) {
                stopped = true;
                return;
            }
            turn = (Vector)vectorOf(0.0f, 0.0f, 0.0f, 1.0f);
            location = add(location, scale(scale(velocity, part), seconds));
        }
        Vector place = location;
        previous = place;
        location = add(place, scale(velocity, seconds));
        velocity = add(velocity, scale(acceleration, seconds));
        if (EffectHandle_isAlive(&trail)) {
            Matrix fuse;
            Marks *marks = Model_getMarks(model);
            simd::Octaword mark = params->markFuse;
            if (!LocatorSet_getMatrixByName(marks, &mark, &fuse))
                fuse = translation(location) * rotation(orientation) * scaling(params->scale);
            EffectPlacement_setMatrix(EffectHandle_placement(&trail), fuse);
        }
    }
}

/* As Missile::getMatrix. */
inline bool Grenade::getMatrix(u128 point, Matrix *out)
{
    static const Name16 PLACE = {"target0"};
    if (sameWords(point, PLACE.name)) {
        *(TranslationRows *)out = translationRows(location);
        return true;
    }
    return false;
}

/* Something hits it: it is gone without an explosion. */
inline s32 Grenade::onHit(Entity *, s32, const Hit *)
{
    EffectNumber started;
    TextCopy text;
    WeaponReport report;
    /* matching device: the second half of the vector waits in this register. */
    register VectorWords none asm("s0") = wordPair(0.0f, 0.0f);
    VectorWords up = __builtin_mips5900_ppacw(none, wordPair(0.0f, 1.0f));
    text = params->effMiss;
    startScaledEffect(&started, (u128)location, text, (u128)up, 1.0f);
    text = params->seMiss;
    weapon_playSound(location, text);
    report.position = (u128)location;
    /* matching device: the weapon is stored before the number of the event is made. */
    register u32 event asm("a1");
    asm("sw %2,%0\n\tli %1,4" : "=m"(report.weapon), "=r"(event) : "r"(this), "r"(report.position));
    report.velocity = (u128)up;
    report.direction = (u128)up;
    weapon_report(&link, event, report);
    Entity_kill(this);
    if (EffectHandle_isAlive(&trail))
        EffectHandle_remove((EffectHandle *)&trail);
    return HIT_COUNTS;
}

/* Called once when the grenade ends. Here the effect of the fuse goes at once. */
inline void Grenade::onKill()
{
    Scene_deleteModel(defaultLayer(), model);
    if (ownParams)
        delete ownParams;
    if (EffectHandle_isAlive(&trail))
        EffectHandle_remove((EffectHandle *)&trail);
    model = 0;
    ownParams = 0;
}

inline Grenade::~Grenade() throw()
{
    Grenade::onKill();
}

/* ---- ThrownStone ---- */

inline StoneParams::StoneParams() {}

/* The first velocity is such that the stone comes down at the target. Only a stone that is not lobbed and would need more than half
 * of its speed upwards falls short, and a lobbed one whose target is higher than its speed can carry it. A straight one
 * (STONE_STRAIGHT) simply flies at the target. */
inline ThrownStone::ThrownStone(const simd::Octaword &name, const char *kind, u128 start, u128 end, Entity *thrower)
    /* matching device: link is cleared here, between the matrices and the handle. */
    : Entity("Stone", sizeof(ThrownStone), name, ENTITY_SHOT), source(({ CLEAR_LINK(link); thrower; }))
{
    serial = nextSerial();
    trail.serial = trail.index = -1;
    VectorWords way = (VectorWords)subtract((Vector)end, (Vector)start);
    (u128 &)location = start;
    (u128 &)previous = start;
    active = true;
    bounces = 0;
    void *table = configPool_findTable("w_stone.exdb", ExdbStoneParam_getTypeName());
    params = ExdbStoneParam_findRow(table, NameAsWords(kind));
    ownParams = 0;
    /* "turn", "vertical", "straight": StoneAttribute */
    static const LetterSet letters("\xE5\x9B\x9E\xE7\xB8\xA6\xE7\x9B\xB4");
    s32 attribute = letters.find(params->attribute);
    u8 turns = attribute & STONE_TURNS;
    looksAhead = false;
    if (turns)
        looksAhead = true;
    bool isLobbed = has(attribute, STONE_LOBBED);
    Vector flat = (Vector)wordsWithY(way, 0.0f);
    direction = normalizeCopy(flat);
    if (!isLobbed) {
        /* straight at the target with the speed of the table, but at most half as fast upwards */
        f32 up = getX((Vector)__builtin_mips5900_prot3w(way));
        f32 gravity = params->gravity;
        f32 speed = params->velocity;
        Vector ahead = scaleBy(direction, speed);
        f32 time = length(flat) / speed;
        f32 half = 0.5f;
        velocity = (Vector)wordsWithY((VectorWords)ahead, (up / time + gravity * time * half) <? (speed * half));
    } else {
        f32 up = getX((Vector)__builtin_mips5900_prot3w(way));
        f32 speed = params->velocity;
        f32 gravity = params->gravity;
        f32 time = speed / gravity + __builtin_sqrtf(((speed * speed) / (gravity * gravity) - (up + up) / gravity) >? 0.0f);
        Vector ahead = subtract((Vector)end, location);
        velocity = (Vector)wordsWithY((VectorWords)scaleBy(ahead, 1.0f / time), speed);
    }
    acceleration = scaleBy(unitY(), -params->gravity);
    direction = normalizeInPlace(velocity);
    if (attribute & STONE_STRAIGHT) {
        acceleration = (Vector)vectorOf(0.0f, 0.0f, 0.0f, 0.0f);
        Vector ahead = normalizeCopy(subtract((Vector)end, (Vector)start));
        f32 speed = params->velocity;
        direction = ahead;
        velocity = scaleBy(ahead, speed);
    }
    /* radians in each frame */
    f32 fastness = Random_float(&gameRandom, 0.05f, 0.2f);
    turned = noTurn();
    spin = rotation(turnByAngles(scaleBy((Vector)randomDirectionInSpace(), fastness)));
    timeLeft = params->life;
    position = location;
    Matrix place = plainTranslation(position) * turned * scaling(params->scale);
    NameAsWords modelName((const char *)&params->model);
    SceneLayerList *layers = getSceneManager();
    model = Scene_createModel(SceneManager_find(layers, NameAsWords("default")), modelName, place, 0);
    EffectNumber effect;
    startScaledEffect(&effect, (const u128 &)location, NameAsWords(params->effLaunch), bits(direction), params->scale);
    weapon_playSound(location, NameAsWords(params->seLaunch));
    startScaledEffect(&effect, (u128)location, NameAsWords(params->effTrail), vectorOf(0.0f, 1.0f, 0.0f, 0.0f), params->scale);
    trail = effect;
    collideDone = false;
    (u8 &)hitWall = false;
}

/* As Bullet::query. */
inline void *ThrownStone::query(u128 part)
{
    if (!sameWords(part, WEAPON_PART.name))
        return 0;
    if (!ownParams) {
        StoneParams *own = new StoneParams;
        ownParams = own;
        *own = *params;
        link.kind = WEAPON_STONE;
        params = ownParams;
        link.params = ownParams;
    }
    return &link;
}

/* Every frame. After the second bounce it is seen only in every other frame. */
inline void ThrownStone::preDraw()
{
    f32 seconds = game_pictureTime;
    (u128 &)position = (u128)location;
    collision_addSphere(SHAPE_HITTABLE, (u128)location, params->sensorRadius, this, 0);
    Matrix place = translation(location) * turned * scaling(params->scale);
    Model_setMatrix(model, &place);
    s32 visible = (((s32)(timeLeft / seconds)) & 1) | (bounces < 2);
    (u8 &)model->visible = visible;
    if (visible)
        shadow_addBelow(location, 0, params->shadowRadius, SHADOW_DEPTH);
}

/* Every frame: hits the objects at its place. A hit that counts ends the stone; an object that throws it back is like a wall.
 * A listener never hears of a wall: the report below asks for bounces == 0, but update has already counted the bounce. Only
 * WeaponLink::event shows WEAPON_HIT_WALL, which update sets. */
inline void ThrownStone::interact()
{
    if (!active)
        return;
    s32 hitSomething = 0;
    s32 touched = 0;
    Entity *last = 0;
    Entity *thrower = source.entity;
    u128 center = (u128)location;
    SphereShapes list = FoundObjects_constructInSphere((Vector)center, params->sensorRadius, thrower, SHAPE_HITTABLE);
    for (s32 i = 0; i < list.count; ++i) {
        Entity *object = list.items[i].entity;
        if (object == this)
            continue;
        /* matching device: the volatile read keeps the shape ahead of the serial. */
        s32 shape = *(volatile s32 *)&list.items[i].shape;
        StoneParams *row = params;
        /* matching device: the table of the object is read before the values of the hit are collected. */
        const EntityTable *table = *(const EntityTable **)object;
        u128 way = (const u128 &)direction;
        f32 damage = row->damage;
        u128 place = (const u128 &)location;
        u128 kind = row->damageAttrib;
        s64 number = nextSerialInOrder();
        HitWords hit;
        hit.direction = way;
        hit.kind = kind;
        hit.position = place;
        hit.power = damage;
        hit.serial = number;
        s32 result = table->onHit(object, this, shape, (const Hit *)&hit);
        if (is(result, HIT_COUNTS)) {
            hitSomething = touched = 1;
            link.target = last = list.items[i].entity;
        }
        if (is(result, HIT_THROWN_BACK)) {
            touched = 1;
            last = list.items[i].entity;
        }
    }
    if (hitSomething) {
        EffectNumber started;
        TextCopy text = params->effHit;
        startScaledEffect(&started, (const u128 &)location, text, bits(negate(direction)), params->scale);
        text = params->seHit;
        weapon_playSound(location, text);
        WeaponReport report(this, location, velocity, inOrder(direction));
        weapon_report(&link, WEAPON_HIT_OBJECT, report);
        active = false;
        Entity_kill(this);
    } else if (touched) {
        if (!collideDone) {
            EffectNumber started;
            TextCopy text = params->effCollide;
            startScaledEffect(&started, (u128)location, text, (const u128 &)direction, params->scale);
            text = params->seCollide;
            weapon_playSound(location, text);
            collideDone = true;
        }
        Vector away = subtract(previous, last->position);
        bounce(normalizeInPlace(away));
        active = false;
    } else if (hitWall) {
        if (!collideDone) {
            EffectNumber started;
            TextCopy text = params->effCollide;
            startScaledEffect(&started, (const u128 &)location, text, bits(negate(wallNormal)), params->scale);
            text = params->seCollide;
            weapon_playSound(location, text);
            collideDone = true;
        }
        WeaponReport report(this, location, velocity, inOrder(wallNormal));
        if (bounces == 0 && active == true)
            weapon_report(&link, WEAPON_HIT_WALL, report);
        active = false;
    }
}

/* As Missile::getMatrix. */
inline bool ThrownStone::getMatrix(u128 point, Matrix *out)
{
    static const Name16 PLACE = {"target0"};
    if (sameWords(point, PLACE.name)) {
        *(TranslationRows *)out = translationRows(location);
        return true;
    }
    return false;
}

/* Something hits it: it bounces off as if from a wall that faces the blow. It can still hit others then (active stays). */
inline s32 ThrownStone::onHit(Entity *, s32, const Hit *hit)
{
    WeaponReport report;
    report.weapon = this;
    report.position = (const u128 &)location;
    report.velocity = (const u128 &)velocity;
    report.direction = (const u128 &)direction;
    weapon_report(&link, WEAPON_WAS_HIT, report);

    EffectNumber started;
    TextCopy text = params->effDestroy;
    startScaledEffect(&started, (const u128 &)location, text, vectorOf(0.0f, 1.0f, 0.0f, 0.0f), 1.0f);
    bounce(negate(hit->direction));
    return HIT_COUNTS;
}

/* Bounces off something with this normal, or ends. In addition it gets 30 units per second upwards, and from here on it falls with
 * 400 units per second each second more than the table says, also a
 * STONE_STRAIGHT that did not fall before. It has one second left, however long that was before. */
inline void ThrownStone::bounce(Vector normal)
{
    Vector flight = velocity;
    flight = add(flight, scale(normal, getX(dotVec(normal, flight)) * -2.0f));
    f32 reflection = params->reflection;
    velocity = scale(flight, reflection);
    ++bounces;
    f32 up = getX((Vector)__builtin_mips5900_prot3w((VectorWords)(u128)velocity));
    if (reflection == 0.0f || bounces >= 4 || (bounces >= 2 && up < 4.0f)) {
        if (!collideDone) {
            EffectNumber started;
            TextCopy text = params->effCollide;
            startScaledEffect(&started, (const u128 &)location, text, bits(negate((Vector)(const u128 &)direction)), params->scale);
            text = params->seCollide;
            weapon_playSound(location, text);
            collideDone = true;
        }
        Entity_kill(this);
    } else {
        velocity = (Vector)withY((u128)velocity, up + 30.0f);
        timeLeft = 1.0f;
        acceleration = scale(unitY(), -400.0f - params->gravity);
    }
}

/* Called once when the stone ends. As Bullet::onKill. */
inline void ThrownStone::onKill()
{
    Scene_deleteModel(defaultLayer(), model);
    if (EffectHandle_isAlive(&trail)) {
        EffectHandle_following(&trail)->frames = 0;
        EffectHandle_stop((EffectHandle *)&trail, 1);
    }
    if (ownParams)
        delete ownParams;
    model = 0;
    ownParams = 0;
}

inline ThrownStone::~ThrownStone() throw()
{
    ThrownStone::onKill();
}

/* Every frame: moves the stone on. When its way crosses a wall it bounces; it does not when it comes out of the wall. */
inline void ThrownStone::update()
{
    WeaponReport report;
    Matrix4 pose;
    WallHit wall;
    f32 seconds = game_pictureTime;
    timeLeft -= seconds;
    if (timeLeft <= 0.0f) {
        report.weapon = this;
        report.position = (u128)location;
        report.velocity = (u128)velocity;
        report.direction = (const u128 &)direction;
        weapon_report(&link, WEAPON_EXPIRED, report);
        Entity_kill(this);
        return;
    }

    Vector place = location;
    previous = place;
    Vector flight = velocity;
    Vector step = scale(flight, seconds);
    Vector change = scale(acceleration, seconds);
    /* matching device: these two stay in their registers while the direction is calculated. */
    register Vector next asm("vf1") = add(flight, change);
    velocity = next;
    register Vector now asm("vf2") = add(place, step);
    location = now;
    Vector sum = dotVec(next, next);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, sum, 1));
    Vector way = scale(next, inverse);
    /* matching device: all three are there before the matrix is made. */
    asm("" : "+j"(next), "+j"(now), "+j"(way));
    s128 forward = (s128)way;
    (s128 &)direction = forward;
    if (looksAhead) {
        s128 up = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
        Vector side = cross((Vector)up, way);
        Matrix_setRows(&pose, packedWithW((s128)side, 0.0f), up, packedWithW(forward, 0.0f), (s128)vf0);
    } else {
        const Matrix *before = &turned;
        const Matrix *turn = &spin;
        Matrix_construct(&pose);
        Matrix_multiply((Matrix *)&pose, before, turn);
    }
    s128 x = pose.row[0];
    s128 y = pose.row[1];
    /* matching device: loaded before the first row is stored. */
    register s128 z asm("t5") = pose.row[2];
    s128 w = pose.row[3];
    /* matching device: the radius goes straight into the register for the call, between the last two rows. */
    register f32 radius asm("$f12");
    ((Matrix4 *)&turned)->row[0] = x;
    ((Matrix4 *)&turned)->row[1] = y;
    ((Matrix4 *)&turned)->row[2] = z;
    asm("lwc1 %0,%1" : "=f"(radius) : "m"(params->collisionRadius));
    ((Matrix4 *)&turned)->row[3] = w;
    /* matching device: the last thing before the call. */
    register s128 end asm("a2") = (const s128 &)location;
    LineHit_constructAnyRadius(&wall, previous, (Vector)end, 0, radius, 3, 0);
    if (wall.found) {
        Vector normal = (Vector)wall.normal;
        Vector from = previous;
        Vector to = location;
        /* matching device: these two registers, and what is live between them, are fixed. */
        register Vector move asm("vf1") = subtract(to, from);
        Vector square = dotVec(move, move);
        f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1));
        register Vector ahead asm("vf2") = scale(move, inverse);
        asm("" : "+j"(ahead) : "j"(move));
        register Vector against asm("vf1") = dotVec(normal, ahead);
        asm("" : "+j"(against));
        if (firstOf(against) < 0.0f) {
            hitWall = true;
            wallNormal = normal;
            s128 point = (s128)wall.point;
            (s128 &)location = point;
            bounce(normal);
            link.event = WEAPON_HIT_WALL;
            return;
        }
    }
    if (EffectHandle_isAlive(&trail)) {
        Matrix_construct(&pose);
        Matrix_fromYAxis((Matrix *)&pose, negate(direction), location);
        EffectPlacement_setMatrix(EffectHandle_placement(&trail), *(const Matrix *)&pose);
    }
}

#endif
