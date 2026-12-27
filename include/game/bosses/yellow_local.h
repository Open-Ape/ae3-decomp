#ifndef GAME_BOSSES_YELLOW_LOCAL_H
#define GAME_BOSSES_YELLOW_LOCAL_H

/*
 * What only yellow.cpp needs: the functions of other files that it calls, and small helpers for vectors, names and matrices.
 * The functions declared at the start belong to other files; the comments say what they do.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/yellow.h"
#include "m2c_ee_packed.h"

using simd::Octaword;

struct boss_Util_MotionCamera {
    u8 pad00[0xD4];
    bool ended;             /* 0xD4 */
    u8 padD5[0xF0 - 0xD5];

    boss_Util_MotionCamera(const char *motion, const char *name) throw();
};

/* What FoundObjects_constructInSphere finds: the list is freed at the end. */
struct ShapeHit {
    Entity *object;
    s32 shape;
};
struct ShapeHits;
extern "C" void EntityHitList_destruct(ShapeHits *self) throw();
struct ShapeHits {
    ShapeHit *hits;
    s32 count;
    bool any;
    ~ShapeHits() { EntityHitList_destruct(this); }
};

/* What query("generator") returns. */
struct EnemyGenerator {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void unknown_08();
    virtual void unknown_0C();
    virtual void generate(s32 count); /* 0x10 */
};

struct UnitRows;

/* A name that is handed over by value. matching device: copied by assignment, which gives the retail order of loads. */
struct NameCopy {
    u128 lo, hi;
    NameCopy() {}
    NameCopy(const NameCopy &other) { *this = other; }
};

extern "C" {
/* memory and texts */
void _ZdlPv(void *);
Octaword Octaword_fromText(const char *text) throw();

/* numbers and vectors */
extern u8 gameRandom[];                             /* the random numbers of the game */
s32 Random_int(void *random, s32 low, s32 high); /* low <= result < high */
f32 Random_float(void *random, f32 low, f32 high);
u128 randomDirectionInSpace();                               /* a random direction */
f32 fastSin(f32 radians);
f32 fastCos(f32 radians);
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);     /* a vector */
f32 simd_Vector_get(u128 v, s32 axis);                /* one number of a vector */
u128 simd_Vector_with(u128 v, s32 axis, f32 value);    /* v with one number replaced */
u128 simd_normalize(u128 v);                         /* v with length 1 */
u128 Vector_withHeight(u128 v, f32 y);                  /* v with another height */
u128 multiplyMatrixVector(const WorldMatrix &m, u128 v);   /* m * v */
u128 boss_blendDirection(u128 from, u128 to, f32 rate);   /* turns a direction a part of the way each second */
f32 boss_getAngleBetween(u128 a, u128 b);                  /* angle about Y between two directions, radians */
void boss_Throw_solve(boss_Throw *self, s32 unknown);  /* 1: finds greatest height and speed from the other four */

/* what the next attack is */
s32 boss_getHpLevel(s32 row, s32 count, f32 energy);  /* level of the energy (0 to 1) in a row of boss_hpTbl.exdb */
s32 boss_getDistanceLevel(u128 a, u128 b, s32 row);         /* level of a distance in a row of boss_distance.exdb */
s32 boss_pickMode(s32 row);                         /* draws a column by the weights of a row of boss_mode_select.exdb */
f32 boss_getGeneralFloat(s32 row, s32 column);             /* a number of b_GenelalFloatTbl.exdb */

/* tables */
s32 Exdbb_YellowParam_getTypeName();                                /* the kind of the tables b_YellowParam */
s32 configPool_findTable(const char *file, s32 kind);      /* the number of a table by its name */
boss_YellowParam *Exdbb_YellowParam_getRow(s32 table, s32 row);
s32 boss_isRematch();                                /* 1 when the boss is fought again, else 0 */
s32 ExdbMonkeyProfile_getTypeName();                                /* the kind of the tables monkeyprofile */
void *ExdbMonkeyProfile_findRow(s32 table, Octaword monkey);
void *findDamageReceiver(const Octaword &boss);          /* what kinds of hits count */

/* the player, the genie and the game */
Entity *getPlayer();
bool isPlayer(Entity *);
bool boss_isPlayerAlive();                               /* false when the player is beaten */
u128 boss_getPlayerPosition();                               /* position of the player */
u128 boss_getDirectionToPlayer(u128 from);                      /* level direction to the player */
f32 boss_getDistanceToPlayer(u128 from);                       /* distance to the player */
u128 entity_getNearestTargetPoint(Entity *player, u128 from);      /* the point to aim at */
void boss_placePlayerAt(u128 position, bool);            /* puts the player there */
void boss_holdPlayer();                               /* the player cannot be moved */
void boss_releasePlayer();                               /* and can be moved again */
void boss_beginFlagEvent();                               /* the game waits */
void boss_endFlagEvent();                               /* and goes on */
void stageCommand_beginModelEvent(boss_DemoEvent *event);          /* the game waits as long as the event runs */
void boss_DemoEvent_end(boss_DemoEvent *event);          /* ends it */
void boss_DemoEvent_reset(boss_DemoEvent *event);          /* clears it before it begins */
extern s64 D_006A2F28;                              /* the number of the next hit, see Hit::serial */
void boss_Cutin_cancel();                               /* removes the picture of the cut-in if it has not begun */
s32 boss_Cutin_create(const char *picture, bool, f32 seconds);
bool boss_areEnemiesAllowed();                               /* whether enemies may come */
void boss_setEnemiesAllowed(s32 allowed);
s32 enemy_getCount();                                /* number of the enemies alive */
u8 boss_isMonkeyPartHidden();
void boss_enterMonkey(u128 position, const Octaword *monkey);  /* tells where a monkey is, for the radar */
void boss_markMonkey(const Octaword *monkey);         /* the monkey counts as caught */

/* cameras and the picture */
void boss_switchCamera(const char *camera, f32 seconds); /* changes to a camera in some seconds */
void boss_resetPlayCamera(f32 seconds);                    /* changes to the camera of the player */
Octaword boss_getCameraName();                           /* name of the present camera */
void boss_Util_MotionCamera_remove(boss_Util_MotionCamera *);       /* removes it */
void screenFade_toWhite(f32 seconds);                    /* the picture becomes white */
void screenFade_fromWhite(f32 seconds);                    /* the white goes away */
s32 screenFade_isBusy();                                /* whether the picture is white or on the way */
void screenGhost_start(f32 seconds, f32 strength);      /* an effect on the whole picture */
void stageSounds_ignoreStageName(NameCopy);                       /* does nothing; probably printed the name */
void boss_debugMenu_setBossName(const char *boss);               /* keeps the name of the boss for the debug menu */
void boss_debugMenu_setEffects(const char *const *effects, s32 count); /* keeps the names of the effects for the debug menu */
void boss_createCamerasYellow();                               /* makes the cameras of this stage */

/* objects */
void Entity_kill(void *entity);
Entity *entities_find(const Octaword *name);
void EntityKinds_constructFromFour(s32 *kinds, s32 a, s32 b, s32 c, s32 d); /* a mask of EntityKind */
void entities_killKinds(s32 kinds);
void ShockWave_create(const Octaword &name, const char *kind, u128 position, Entity *source);
RopeEntity *RopeEntity_create(RopeEntitySettings *);
s32 MessagePipe_send(void *pipe, Octaword *message);

/* scenery and shapes */
void Model_setMatrix(SceneryModel *model, const WorldMatrix *matrix); /* puts it there */
void shadow_addBelow(u128 center, void *owner, f32 radius, f32 range); /* enters a ball */
void FoundObjects_constructInSphere(ShapeHits *out, u128 center, f32 radius, Entity *without, u8 mask);
void collision_addBox(s32 mask, u128 center, const UnitRows *rotation, u128 size, Entity *owner, s32 number); /* enters a box; size: whole edges */

/* the energy, hits and shapes of a boss */
void boss_Energy_init(boss_Energy *, const char *name, bool fresh, f32 full);
void boss_Energy_addToDebugMenu(boss_Energy *, void *owner, boss_DebugMenus *);  /* puts it into the debug menu */
void boss_HitReaction_reset(boss_HitReaction *);             /* clears everything */
void boss_HitReaction_clearReports(boss_HitReaction *);             /* clears what is to be told */
void boss_HitReaction_setFlinches(boss_HitReaction *, s32 on);     /* sets flinches */
void boss_HitReaction_setAddsUp(boss_HitReaction *, s32 on);     /* sets addsUp */
void boss_HitReaction_hit(boss_HitReaction *, f32 power);  /* takes a hit */
void boss_HitReaction_report(boss_HitReaction *, boss_HitListener *); /* tells what the hits did */
void boss_PlayerEnergy_watch(boss_PlayerEnergy *, boss_PlayerListener *);
s32 boss_HitHistory_isNew(boss_HitHistory *, const Hit *);  /* whether it is a new hit */
s32 DamageReceiver_getReaction(void *hitTable, const Hit *);
void boss_HitList_deliver(boss_HitList *);                 /* deals the hits */
void boss_ShapeList_enter(boss_ShapeList *);               /* enters the shapes for the hit tests of this frame */
void boss_ShapeList_addSphere(boss_ShapeList *, s32 mask, u128 center, Entity *owner, s32 number, f32 radius); /* adds a ball */

/* the lamp, stars, flash */
void boss_Lamp_init(boss_Lamp *, void *owner, PuppetModel *);
void boss_Lamp_remove(boss_Lamp *);                    /* ends it */
void boss_Lamp_setEnergy(boss_Lamp *, f32 energy);        /* chooses the color, energy from 0 to 1 */
void boss_DizzyStars_init(boss_DizzyStars *, void *owner, const char *node, const UnitRows *place);
void boss_DizzyStars_update(boss_DizzyStars *);              /* moves them on */
void boss_DizzyStars_show(boss_DizzyStars *, bool on);
s32 colorFlash_getDamageKeys();                                /* the colors of the flash after a hit */
void boss_ColorFlash_start(boss_ColorFlash *, s32 keys, f32 strength, f32 speed);
void boss_ColorFlash_update(boss_ColorFlash *);              /* moves it on */
void boss_ColorFlash_apply(boss_ColorFlash *);              /* gives the model its color */

/* effects and sounds */
void boss_Attachment_start(boss_Attachment *);              /* starts it */
void boss_Attachment_startAfter(boss_Attachment *, f32 seconds); /* starts it after some seconds */
void boss_Attachment_stop(boss_Attachment *);              /* ends it */
void boss_Attachment_setPlace(boss_Attachment *, s32 place);   /* sets place */
void boss_Attachment_setNode(boss_Effect *, const char *node); /* the point of the model where it is */
void boss_Effect_setName(boss_Effect *, const char *name); /* sets which effect it is */
void boss_Effect_setFlags(boss_Effect *, s32 flags);       /* the flags of boss_Effect_init */
void boss_Effect_setPosition(boss_Effect *, u128 position);   /* the position where it starts */
/* place: 1 the position of the owner, 8 a point of its model; flags: 1 it moves along, 0x10 boss_Effect_setPosition sets its position */
void boss_Effect_init(boss_Effect *, void *owner, const char *name, s32 place, s32 flags);
void boss_Sound_init(boss_Sound *, void *owner, const char *name, s32 shared);
boss_Sound *boss_pickSound(s32 silence, boss_Sound *, boss_Sound *, boss_Sound *, boss_Sound *, boss_Sound *); /* draws one */

/* models with a skeleton */
void boss_Puppet_play(PuppetModel *, const char *motion);  /* plays a motion of its table */
s32 boss_Puppet_hasPlayed(PuppetModel *, const char *motion);  /* whether this motion is over, 0 for any */
void boss_Puppet_update(boss_Puppet *);                  /* moves the motion on */
void boss_Puppet_placeModel(boss_Puppet *);                  /* puts the model where its matrix says */
SceneryModel *boss_Puppet_getModel(PuppetModel *);
WorldMatrix boss_Puppet_getNodeMatrix(PuppetModel *, const char *node);     /* a point of the model in the world */
WorldMatrix boss_getPointMatrix(SceneryModel *, const char *node);
void Puppet_addShapes(PuppetModel *, const Octaword &shape);       /* takes part in hit tests */
void Puppet_addCollision(PuppetModel *, const Octaword &shape);       /* others collide with it */
void Puppet_setShadowMark(PuppetModel *, const Octaword &node);        /* keeps the number of this point, 0xB8 */
void Puppet_replaceTexture(PuppetModel *, const Octaword &texture, const Octaword &other); /* another texture */
void Puppet_setContext(PuppetModel *, s32);             /* the way it is drawn */
void Puppet_setPosition(void *model, const u128 *position); /* sets its position, 0x40 */
void Puppet_setDirection(PuppetModel *, u128 direction);  /* sets its direction, 0x50 */
void Puppet_setAngle(PuppetModel *, f32 radians);     /* the same as an angle about Y */
void Puppet_show(PuppetModel *, bool visible);
void Puppet_draw(PuppetModel *);                  /* does nothing */

/* curves */
void Curve_setThreePoints(boss_Curve *, u128 start, u128 middle, u128 end, s32 closed);
bool Curve_move(boss_Curve *, f32 length);       /* moves on by a length */
u128 Curve_calculatePoint(boss_Curve *);                   /* works out the point */
u128 Curve_calculateTangent(boss_Curve *);                   /* and the tangent */

/* pages of the debug menu */
void boss_DebugMenus_setTitle(boss_DebugMenus *, s32 page, const char *title);
void boss_DebugMenus_addFloat(boss_DebugMenus *, f32 step, f32 least, f32 most, void *owner, s32 page, const char *text, f32 *value);

void ButtonHelp_construct(void *buttonHelp);               /* its constructor */
void ButtonHelp_destruct(void *buttonHelp);               /* its destructor */
extern void *buttonHelp_instance __attribute__((weak));     /* a static member of a template in the original */

extern const void *boss_CameraShake_vtable[] asm("boss_CameraShake_vtable");
extern const void *boss_Part_vtable[] asm("boss_Part_vtable");
extern const void *boss_ModelEvent_vtable[] asm("ModelEvent_vtable");
extern const void *boss_Energy_vtable[] asm("boss_Energy_vtable");
extern const void *boss_ColorFlash_vtable[] asm("boss_ColorFlash_vtable");
void boss_Attachment_construct_base(boss_CameraShake *);             /* constructor of the base class */
void boss_Attachment_destruct_base(boss_CameraShake *);             /* its destructor */
}

/* ---- parts of the boss: their inline constructors and destructors ---- */

/* matching device: effects and sounds are constructed through three inline layers, each with its own copy of the pointer. The
 * compiler forgets the values it knows after 1000 instructions, so the number of copies decides which constants it loads again. */
extern "C" void boss_Effect_construct(void *effect) throw();    /* the constructors */
extern "C" void boss_Sound_construct(void *sound) throw();
static inline void constructAttachment(boss_Effect *self) { boss_Effect *part = self; boss_Effect_construct(part); }
static inline void constructAttachment(boss_Sound *self) { boss_Sound *part = self; boss_Sound_construct(part); }
template <class Part> static inline void constructPart(Part *self) { Part *part = self; constructAttachment(part); }
inline boss_Effect::boss_Effect() throw() { boss_Effect *part = this; constructPart(part); }
inline boss_Sound::boss_Sound() throw() { boss_Sound *part = this; constructPart(part); }

inline boss_CameraShake::boss_CameraShake() throw()
{
    boss_Attachment_construct_base(this);
    vtable = boss_CameraShake_vtable;
}

inline boss_CameraShake::~boss_CameraShake() throw()
{
    vtable = boss_CameraShake_vtable;
    boss_Attachment_destruct_base(this);
}

/* matching device: these two write their fields through the boss, which gives addresses relative to him */
inline boss_Energy::boss_Energy(boss_Yellow *const owner) throw()
{
    owner->energy.energy = 0.0f;
    owner->energy.full = 0.0f;
    owner->energy.vtable = boss_Energy_vtable;
    owner->energy.before = 0.0f;
    owner->energy.isKept = false;
    owner->energy.name = 0;
}

inline boss_ColorFlash::boss_ColorFlash(boss_Yellow *const owner) throw()
{
    owner->flash.vtable = boss_ColorFlash_vtable;
    owner->flash.color = 0;
    owner->flash.keys = 0;
    owner->flash.loops = 1;
    owner->flash.strength = 1.0f;
    owner->flash.speed = 1.0f;
    owner->flash.index = 0;
    owner->flash.frame = 0;
    owner->flash.model = 0;
}

inline boss_Push::~boss_Push() throw() { vtable = boss_Part_vtable; }
inline boss_HitReaction::~boss_HitReaction() throw() { vtable = boss_Part_vtable; }
inline boss_DemoEvent::~boss_DemoEvent() throw() { vtable = boss_ModelEvent_vtable; }

/* ---- vectors ---- */

typedef VuFloats Vec;

static inline Vec floats(u128 v) { return (Vec)v; }
static inline u128 asBits(Vec v) { return (u128)v; }

/* Fields of the type simd::Vector as 128-bit integers. */
static inline u128 &bits(simd::Vector &v) { return (u128 &)v; }

/* matching device: the bits of the four numbers are packed in the general registers, xy first */
static inline u128 vector(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: the same with zw as a quadword, for rotations */
static inline u128 rotationRow(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((VuWords)zw, xy);
}

/* matching device: the same with zw first */
static inline __attribute__((always_inline)) u128 vectorZwFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return (u128)__builtin_mips5900_ppacw((VuWords)zw, (VuWords)xy);
}

/* All four numbers the same. */
static inline u128 vectorOf(f32 value)
{
    VuWords pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(value), "r"(value));
    return (u128)__builtin_mips5900_ppacw(pair, pair);
}

/* matching device: pairs of numbers as quadwords, where the constructor of the boss shares them */
static inline s128 quadPair(f32 high, f32 low)
{
    s128 pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}
static inline s128 joinPairs(s128 high, s128 low) { return (s128)__builtin_mips5900_ppacw((VuWords)high, (VuWords)low); }
static inline u128 zeroVector()
{
    s128 pair = quadPair(0.0f, 0.0f);
    return (u128)joinPairs(pair, pair);
}
static inline u128 quadVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 low = quadPair(y, x);
    s128 high = quadPair(w, z);
    return (u128)joinPairs(high, low);
}
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scaled(Vec v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

/* x*x + y*y + z*z in lane x */
static inline Vec square(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* matching device: the low word of a vector as a number */
static inline f32 lowFloat(u128 v)
{
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline f32 length(Vec v) { return __builtin_sqrtf(lowFloat(asBits(square(v)))); }

static inline Vec normalized(Vec v)
{
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, square(v), 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* v with another height. matching device: the number is put beside x, then z and w come back. */
static inline u128 withHeight(u128 v, f32 y)
{
    s128 xy;
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (u128)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), xy);
}

/* A vector whose numbers can be read and written like those of an array: 0 is x, 1 the height, 2 is z. */
struct Point;
struct Lane {
    Point *const point;
    const s32 axis;
    Lane(Point *p, s32 i) : point(p), axis(i) {}
    operator f32() const;
    void operator=(f32 value) const;
};
struct Point {
    u128 q;
    Point() {}
    Point(u128 v) : q(v) {}
    Lane operator[](s32 axis) { return Lane(this, axis); }
};
inline Lane::operator f32() const
{
    u128 shifted;
    /* matching device: turn the vector by axis words; the three nops are the wait that the shift register needs */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(axis * 4), "r"(point->q));
    return lowFloat(shifted);
}
inline void Lane::operator=(f32 value) const { point->q = simd_Vector_with(point->q, axis, value); }

/* matching device: the same with an axis that is not const: then its store can stand behind others */
struct LoosePoint;
struct LooseLane {
    LoosePoint *const point;
    s32 axis;
    LooseLane(LoosePoint *p, s32 i) : point(p), axis(i) {}
    operator f32() const;
    void operator=(f32 value) const;
};
struct LoosePoint {
    u128 q;
    LooseLane operator[](s32 axis) { return LooseLane(this, axis); }
};
inline LooseLane::operator f32() const
{
    u128 shifted;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(axis * 4), "r"(point->q));
    return lowFloat(shifted);
}
inline void LooseLane::operator=(f32 value) const { point->q = simd_Vector_with(point->q, axis, value); }
static inline LoosePoint &loosePointOf(simd::Vector &v) { return (LoosePoint &)v; }

extern "C" Point playerPosition() asm("boss_getPlayerPosition");
static inline Point &pointOf(simd::Vector &v) { return (Point &)v; }
/* The place of an object, and the direction in which it looks. */
static inline Point &placeOf(boss_bossBase *self) { return (Point &)self->origin; }
static inline Point &directionOf(boss_bossBase *self) { return (Point &)self->direction; }

/* The parts of a matrix without its position, for functions that take it by address. */
struct UnitRows {
    s128 x, y, z, w;
};

/* A point of a model as such rows: boss_getPointMatrix with another type of the result. */
extern "C" UnitRows nodeRows(SceneryModel *, const char *node) asm("boss_getPointMatrix");

/* The matrix that only moves to a place. matching device: as translationMatrix (boss_matrix.h), with other types of the rows */
static inline UnitRows rowsAt(u128 place)
{
    UnitRows m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, floats(place), w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return UnitRows(m);
}

/* The matrix that changes nothing. */
static inline void setUnitRows(UnitRows &m)
{
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
}

/* matching device: the same as a function with a copy of its result, the last row first */
static inline UnitRows unitRows()
{
    UnitRows m;
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return UnitRows(m);
}

/* ---- names ---- */

/* boss_base.h knows this type under the name that stands in the signature of the constructor. */
static inline const Name *asName(const Octaword &name) { return (const Name *)&name; }

/* A name of 16 or 32 bytes that lies in the data. */
struct ShortName {
    char text[16];
    operator u128() const { return *(const u128 *)text; }
} __attribute__((aligned(16)));

/* Makes a name in a given place; the same function with its hidden argument written out. */
extern "C" void Octaword_write(Octaword *out, const char *text) throw() asm("Octaword_fromText");
static inline const Octaword *writeName(Octaword *out, const char *text)
{
    Octaword_write(out, text);
    return out;
}

struct LongName {
    char text[32];
    operator const Octaword &() const { return *(const Octaword *)text; }
} __attribute__((aligned(16)));

/* matching device: 1 if both halves are the same, made from the mask of the comparison */
static inline s32 equal(u128 a, u128 b)
{
    VuWords mask = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    s32 same;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(mask));
    return same;
}

static inline NameCopy copyOf(const LongName &name, const Entity *after)
{
    NameCopy &source = (NameCopy &)name;
    /* matching device: the text is read after the table of the new object was written */
    asm("" : "=m"(source) : "m"(*(const char *)after));
    return source;
}

static inline bool operator==(const Octaword &a, const Octaword &b) { return equal(a.lo, b.lo) && equal(a.hi, b.hi); }

static inline s64 nextSerial() { return D_006A2F28++; }

/* The functions that add a hit to the list; the hit is handed over by value. */
struct BossHit {
    u128 direction, position;
    f32 power;
    u128 kind;
    s64 serial;
    BossHit() {}
    BossHit(f32 power_, u128 direction_, u128 position_, u128 kind_, s64 serial_)
        : direction(direction_), position(position_), power(power_), kind(kind_), serial(serial_) {}
};
extern "C" {
void boss_HitList_addSphere(boss_HitList *, u128 center, Entity *source, BossHit hit, f32 radius); /* a ball */
void boss_HitList_addCapsule(boss_HitList *, u128 from, u128 to, Entity *source, f32 radius, BossHit hit); /* a line with a radius */
void boss_ShapeList_addBox(boss_ShapeList *, s32 mask, u128 center, const UnitRows *rotation, u128 size, Entity *owner, s32 number); /* a box; size: whole edges */
}

#endif
