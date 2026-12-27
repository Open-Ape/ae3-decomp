#ifndef GAME_BOSSES_PINK_LOCAL_H
#define GAME_BOSSES_PINK_LOCAL_H

/* What pink.cpp and the small files beside it (src/game/bosses/pink/) share: the functions of other files that they call,
 * vectors, names and lists. Nobody else includes this. */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/pink.h"
#include "m2c_ee_packed.h"

typedef VuFloats Vec;
using simd::Octaword;

/* The result of a ray through the stage. */
struct RayHit {
    u128 point;             /* the last float is the part of the way up to the wall */
    u128 normal;
    u8 pad20[0xC];
    bool hit;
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

/* A throw under constant gravity, see boss_Throw_solve. */
struct Throw {
    f32 start, end, time, peak, gravity, speed;
    Throw() : start(0.0f), end(0.0f), time(0.0f), peak(0.0f), gravity(98.0f), speed(0.0f) {}
};

/* A path of the stage; boss_Motion_construct finds it by its name. */
struct StagePath {
    Octaword name;
    bool found;
    s32 count;
};

struct StagePointTable;

/* The part "player" of the player: its first function returns the number of the state. */
struct PlayerPart {
    virtual s32 getState();
};

extern "C" {
/* Memory and texts */
void *_Znwj(u32 size);
void _ZdlPv(void *);
char *strcpy(char *, const char *);
int sprintf(char *, const char *, ...);
Octaword Octaword_fromText(const char *) throw();
/* The same function; the place for the result is its hidden first argument. */
void octawordFromText(Octaword *out, const char *) throw() __asm__("Octaword_fromText");

/* Numbers and vectors */
extern u8 gameRandom[];                             /* the random numbers of the game */
s32 Random_int(void *random, s32 low, s32 high); /* low <= result < high */
f32 Random_float(void *random, f32 low, f32 high);
s32 boss_pickWeighted(const s32 *weights, s32 count);   /* draws an index by weights */
s32 boss_pickModeByName(const char *row);                 /* draws an index by the weights in a row of a table */
f32 fastAtan(f32);                             /* arc tangent */
f32 fastSin(f32 radians);
f32 fastCos(f32 radians);
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);     /* a vector */
u128 simd_Vector_with(u128 v, s32 axis, f32 value);    /* v with one float replaced */
f32 simd_Vector_get(u128 v, s32 axis);                /* one float of v */
u128 multiplyMatrixVector(const WorldMatrix *m, u128 v);
u128 boss_getDirection(u128 from, u128 to);             /* the horizontal direction from one point to another, length 1 */
u128 boss_rotateToward(u128 from, u128 to, f32 rate);   /* turns a direction towards another */
u128 boss_slerpDirection(u128 from, u128 to, f32 rate);
f32 boss_getCosine(u128 a, u128 b);                  /* cosine of the angle between two vectors */
void boss_Throw_solve(Throw *self, s32 unknown);       /* 2: works out time and speed from start, end and peak */

/* Player, genie, game */
Entity *getPlayer() throw();
s32 isPlayer(Entity *);
u128 boss_getPlayerPosition();                               /* the place of the player */
u128 boss_getDirectionToPlayer(u128 from);                      /* the horizontal direction to the player */
f32 boss_getDistanceToPlayer(u128 from);                       /* the distance to the player */
void boss_pushPlayerTo(u128 place);                     /* moves the player to a place */
s32 boss_isGenieThere();                                /* the genie of the player is on the stage */
u128 boss_getGeniePosition();                               /* its place */
f32 boss_getDistanceToGenie(u128 from);                       /* the distance to the genie, 0 without one */
s32 boss_isGenieDancing();                                /* the genie dances */
s32 boss_isInGenieReach(u128 place);                      /* the dance of the genie reaches this place */
s32 boss_isPlayerAlive();                                /* the fight goes on: 0 in state 15 of the player */
void boss_holdPlayer();                               /* takes the controls from the player (probably) */
void boss_releasePlayer();                               /* gives them back (probably) */
void boss_setEnemiesAllowed(s32 on);                         /* lets the dancing enemies move and fight, or stops them */
u8 boss_areEnemiesAllowed();                                 /* what boss_setEnemiesAllowed has set */
s32 gameMode_isTimeAttack();                                /* one of three modes in which a boss is fought again: game_mode is 3 */
s32 gameProgress_isSecondRound();                                /* the second one: stage_progress is "round2" */
s32 gameProgress_isSurvival();                                /* the third one: stage_progress is "survival" */
s32 boss_isRematch();                                /* 1 in one of these three modes, else 0 */
s32 boss_getHero();                                /* 0 or 1, which of the two heroes plays */
void EntityKinds_constructFromFour(s32 *out, s32, s32, s32, s32);   /* a mask from up to four EntityKind */
void entities_killKinds(s32 mask);
Entity *entities_find(const Octaword *name);
Entity *EnemyEntity_create(const Octaword *name, const char *kind, const char *, u128 place, u128 direction, u128 scale);
void EnemyJumpMoveEntity_construct(void *self, Entity *enemy, u128 start, u128 velocity, const Throw *flight);
void Entity_kill(Entity *);
void Entity_construct_base(Entity *, const char *className, s32 size, const Octaword *name, s32 kind);
extern const void *Entity_vtable[], *boss_Drag_vtable[];
extern s64 D_006A2F28;                              /* the serial number for the next hit */

/* Camera, screen, music */
void boss_switchCamera(const char *camera, f32 seconds); /* changes to a camera of the stage in some seconds */
void boss_resetPlayCamera(f32 seconds);                    /* changes to the camera behind the player */
void stageCommand_beginModelEvent(boss_CameraHold *);              /* gives the camera to it */
void boss_DemoEvent_end(boss_CameraHold *);              /* clears active */
void boss_DemoEvent_reset(boss_CameraHold *);              /* clears active as well */
void boss_DemoEvent_keepPlayer(boss_CameraHold *);              /* sets unknown_51 */
void stageCommand_clearStage(s32 on);                         /* another mode of the camera */
void boss_beginFlagEvent();                               /* takes over the camera with an object that all bosses share */
void boss_endFlagEvent();                               /* and gives it back */
void boss_Util_MotionCamera_constructOne(boss_Util_MotionCamera *, const char *resource, const char *motion); /* constructs it */
void boss_Util_MotionCamera_remove(boss_Util_MotionCamera *);       /* removes it */
void screenFade_toBlack(f32 seconds);                    /* the picture becomes black */
void screenFade_toWhite(f32 seconds);                    /* the picture becomes white */
void screenFade_fromWhite(f32 seconds);                    /* the white goes away */
s32 screenFade_isBusy();                                /* the picture is black, white or on the way */
void screenGhost_start(f32 seconds, f32 strength);      /* an effect on the whole picture (probably a blur) */
void cameras_shake(f32 strength, f32 seconds, f32, f32); /* shakes the camera */
s32 boss_Cutin_create(const char *picture, u8, f32 seconds);
void music_playStream(const char *song);               /* plays a song, 0 ends the present one */
f32 music_getStreamTime();                                /* seconds of the song, -1 without one */
void music_pauseStream();                               /* the song waits */
void music_resumeStream();                               /* the song goes on */
s8 music_endAll();                               /* ends the song and other music */
void music_stop();                               /* switches the present song off (probably) */
void Paralyzer_create(Octaword *name, const char *kind, u128 place, u128 direction, Entity *source);
Demo *strDemo_createEvent(const Octaword *name);

/* Rays and shapes. A ray goes from one point to another; the object in the third place does not stop it. */
void LineHit_construct(RayHit *out, u128 from, u128 to, Entity *without, s32, s32);
/* The same function with its points as vectors. */
void castRay(RayHit *out, Vec from, Vec to, Entity *without, s32, s32) __asm__("LineHit_construct");
void LineHit_constructThick(RayHit *out, u128 from, u128 to, Entity *without, s32, s32, f32 radius);
ShapeHits FoundObjects_constructInSphere(Vec center, f32 radius, Entity *without, s32) throw(); /* the shapes that touch a ball */
void collision_addBox(s32 kind, Vec place, const WorldMatrix *matrix, u128 size, Entity *owner, s32 shape); /* enters a shape */
void shadow_addBelow(u128 place, Entity *owner, f32 radius, f32 height); /* enters a cylinder for this frame */
void castCylinder(Vec place, Entity *owner, f32 radius, f32 height) __asm__("shadow_addBelow");
void shadow_addAlongRay(u128 top, u128 bottom, Entity *owner, f32, f32); /* enters a cone, w of the points is the radius */

void boss_HitList_deliver(boss_HitQueue *);                /* carries them out */
s32 boss_HitHistory_isNew(boss_HitHistory *, const Hit *);  /* 0 if a hit with this serial number is in the list */
void DamageReceiver_getReaction(void *resistances, const Hit *); /* looks up the kind of the hit */
void *findDamageReceiver(const Octaword &boss);
void boss_HitReaction_hit(boss_DamageReaction *, f32 power);
void boss_HitReaction_report(boss_DamageReaction *, const void **part);
void boss_HitReaction_reset(boss_DamageReaction *);          /* clears everything */
void boss_HitReaction_setFlinches(boss_DamageReaction *, s32 on);  /* sets allowed */
void boss_HitReaction_setAddsUp(boss_DamageReaction *, s32 on);  /* sets addsUp */
void boss_PlayerEnergy_watch(boss_PlayerWatch *, const void **part);

/* Effects and sounds */
void boss_Attachment_start(boss_Cue *);                     /* starts it */
void boss_Attachment_startAfterFrames(boss_Cue *, s32 frames);         /* starts it after some frames */
void boss_Attachment_startAfter(boss_Cue *, f32 seconds);        /* starts it after some seconds */
void boss_Attachment_stop(boss_Cue *);                     /* stops it */
void boss_Effect_init(boss_Effect *, Entity *owner, const char *name, s32, s32); /* gives an effect its name */
void boss_Attachment_setNode(boss_Effect *, const char *mark); /* the effect moves with this point of the model */
void boss_Attachment_setStopsWithIt(boss_Effect *, s32 on);          /* sets endsWithOwner */
void boss_Effect_setPosition(boss_Effect *, u128 position);
void boss_Effect_setDirection(boss_Effect *, u128 direction);
void boss_Sound_init(boss_Sound *, Entity *owner, const char *name, s32 voice); /* gives a sound its name */
boss_Sound *boss_pickSound(s32 silent, boss_Sound *, boss_Sound *, boss_Sound *, boss_Sound *, boss_Sound *); /* draws one */
s32 EffectHandle_isAlive(boss_EffectHandle *);             /* the effect still runs */
void EffectHandle_remove(boss_EffectHandle *);            /* ends it at once */
void EffectHandle_stop(boss_EffectHandle *, s32);       /* lets it end */
boss_RunningEffect *EffectHandle_placement(boss_EffectHandle *);
void effects_playScaled(boss_EffectHandle *out, const Octaword *effect, u128 position, u128 scale);
void effects_playAt(boss_EffectHandle *out, const Octaword *effect, u128 position);
void boss_Lamp_remove(boss_Aura *);                    /* ends the lamp */
void boss_Lamp_setEnergy(boss_Aura *, f32 health);        /* chooses the color by the part of the health that is left */
void boss_Lamp_show(boss_Aura *, s32 on);            /* switches the lamp on or off */
void boss_Lamp_init(boss_Aura *, Entity *owner, PuppetModel *);
const void *colorFlash_getDamageKeys();                        /* the colors of the flash after a hit */
void boss_ColorFlash_start(boss_ColorFlash *, const void *keys, f32 strength, f32 rate);
void boss_ColorFlash_update(boss_ColorFlash *);              /* moves it on */
void boss_ColorFlash_stop(boss_ColorFlash *);              /* ends it */
void boss_ColorFlash_apply(boss_ColorFlash *);              /* gives the model its color */
void boss_ColorFlash_destruct(boss_ColorFlash *);              /* destructs it */

/* Models */
void boss_Puppet_construct(PuppetModel *, Entity *owner, const Octaword &resource, boss_Motion *motions, s32 count); /* constructs it */
void boss_Puppet_play(PuppetModel *, const char *motion);      /* begins a motion of the table */
s32 boss_Puppet_hasPlayed(PuppetModel *, const char *motion);       /* this motion is over, 0 for any */
f32 boss_Puppet_getLength(PuppetModel *, s32 slot);                 /* the length of the motion */
f32 boss_Puppet_getTime(PuppetModel *, s32 slot);                 /* its time */
void *boss_Puppet_getModel(PuppetModel *);                         /* the skeleton */
WorldMatrix boss_Puppet_getNodeMatrix(PuppetModel *, const char *mark); /* the place of a point of the model */
WorldMatrix boss_getPointMatrix(void *skeleton, const char *mark); /* the same from the skeleton */
/* The same two functions; the place for the result is their hidden first argument. */
void matrixOfMark(void *out, PuppetModel *, const char *mark) __asm__("boss_Puppet_getNodeMatrix");
void matrixOfBodyMark(void *out, void *skeleton, const char *mark) __asm__("boss_getPointMatrix");
void Puppet_setRate(PuppetModel *, s32 slot, f32 speed);     /* the speed of a slot, negative for backwards */
void Puppet_setContext(PuppetModel *, s32);                     /* the way the model is drawn (probably) */
void Puppet_setAngle(PuppetModel *, f32 radians);             /* turns the model */
void Puppet_showShape(PuppetModel *, const Octaword *shape, s32 visible);
void Puppet_applyMotions(PuppetModel *);                          /* begins the motion again (probably) */
s32 Puppet_setMotion(PuppetModel *, const Octaword *motion, s32, s32 slot, f32 blend); /* gives a slot a motion */
f32 Puppet_getMotionLength(PuppetModel *, s32, s32 slot);
void Puppet_createSimulations(PuppetModel *);
void Puppet_addShapes(PuppetModel *, const Octaword &shapes);      /* these two enter the model for hits and collisions */
void Puppet_addCollision(PuppetModel *, const Octaword &shapes);
void Puppet_updateSimulations(PuppetModel *);
void Model_enableTint(void *skeleton, s32 on);                 /* the model is mixed with a color ... */
void Model_setTintShare(void *skeleton, f32 part);               /* ... by this part ... */
void Model_setTintColor(void *skeleton, u128 color);             /* ... of this color */

/* The scene and the points of the stage */
extern StagePointTable *stagePlaceholders;
void PlaceholderTable_visit(StagePointTable *, void *visitor); /* calls visit for each point */
StagePoint *PlaceholderTable_find(StagePointTable *, const Octaword *);
void boss_Motion_construct(StagePath *, const char *name);
u128 boss_Motion_getPosition(StagePath *, s32 index);         /* a point of the path */
void *getSceneManager();                              /* the scenes that are loaded */
void *SceneManager_find(void *scenes, const Octaword *name);
void *getCollisionMeshes();                              /* the table of models for collisions */
void CollisionMeshes_attachTo(void *table, const Octaword &name, void *skeleton);
void Scene_getLightIds(void *scene, WorldMatrix *out);
s32 Scene_findLightId(void *scene, const Octaword *light);  /* the number of a light */
u128 Scene_getLightColor(void *scene, s32 light);         /* its first color */
u128 Scene_getLightOtherColor(void *scene, s32 light);
void Scene_setLightColor(void *scene, s32 light, u128 color);
void Scene_setLightOtherColor(void *scene, s32 light, u128 color);
void Scene_setLightOff(void *scene, s32 light, bool off);

/* The tables of the game */
s32 Exdbb_PinkParam_getTypeName();                                /* the number of the table of the pink boss */
s32 configPool_findTable(const char *file, s32 table);
PinkParam *Exdbb_PinkParam_getRow(s32 table, s32 row);
s32 ExdbMonkeyProfile_getTypeName();                                /* the number of the table of the monkeys */
void *ExdbMonkeyProfile_findRow(s32 table, const Octaword &key);
void boss_markMonkey(const Octaword *monkey);             /* the monkey counts as caught in the saved data */
void boss_enterMonkey(Vec place, const Octaword *monkey);  /* reports the place of a monkey */

/* The base classes */
u8 boss_isMonkeyPartHidden();
void boss_Manager_construct_base(boss_Manager *, void *parent);
s32 boss_Manager_destruct_base(boss_Manager *);
void boss_debugMenu_setEffects(const char **effects, s32 count); /* the effects of the boss, to be loaded */
void boss_debugMenu_setBossName(const char *boss);                /* remembers the name of the boss */
void boss_createCamerasPink();                                /* creates the cameras "Fix", "near" and "far" of the stage */
void stageSounds_ignoreStageName(Octaword *);                      /* only copies the name, without effect */

/* Tables of virtual functions of other files */
extern const void *Scene_Light_vtable[];
extern const u8 boss_PlaceVisitor_vtable[];                       /* the base class of the visitors of stage points */
extern const u8 boss_Part_vtable[];                       /* boss_Part */
extern const u8 ModelEvent_vtable[];                       /* the base class of boss_CameraHold */
}

/* A name made from a text in the place where it is kept. */
struct TextName : Octaword {
    TextName(const char *text) { octawordFromText(this, text); }
};

/* matching device: the two halves are packed with asm, because the builtin takes no floats, and xy comes before zw. */
static inline u128 vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (u128)m2c_ee_ppacw(zw, xy);
}

/* matching device: the same with zw before xy. */
static inline u128 vectorZwFirst(f32 x, f32 y, f32 z, f32 w) { return (u128)m2c_ee_vec4_bits(x, y, z, w); }

/* The same two as the vector type. */
static inline Vec vec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (Vec)m2c_ee_ppacw(zw, xy);
}
static inline Vec vecZwFirst(f32 x, f32 y, f32 z, f32 w) { return (Vec)m2c_ee_vec4_bits(x, y, z, w); }

/* All four floats the same. */
static inline u128 vectorOf(f32 value)
{
    s128 pair = m2c_ee_ppacw_bits(value, value);
    return (u128)m2c_ee_ppacw(pair, pair);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scaled(Vec v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

static inline f32 firstFloat(Vec v)
{
    f32 value;
    /* matching device: moves the low word of the vector to a float */
    asm("sll %0,%1,0" : "=r"(value) : "r"((u128)v));
    return value;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return firstFloat(d);
}

static inline f32 length(Vec v)
{
    return __builtin_sqrtf(dot(v, v));
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 factor = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, factor, v);
}

/* One float of a vector, 1 is the height. */
static inline f32 lane(u128 v, s32 axis)
{
    s128 shifted;
    /* matching device: the shift needs three instructions between it and what comes before */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(axis * 4), "r"(v));
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

/* A vector whose floats can be read and written like those of an array. */
struct Point;
struct Lane {
    Point *const p;
    const s32 axis;
    Lane(Point *p, s32 axis) : p(p), axis(axis) {}
    operator f32() const;
    u128 operator=(f32 value) const;
};
struct Point {
    u128 q;
    Point() {}
    Point(u128 v) : q(v) {}
    Lane operator[](s32 axis) { return Lane(this, axis); }
};
inline Lane::operator f32() const { return lane(p->q, axis); }
inline u128 Lane::operator=(f32 value) const { return p->q = simd_Vector_with(p->q, axis, value); }

/* The address of a name that a function has just returned. */
static inline const Octaword *addressOf(const Octaword &name) { return &name; }

/* boss_base.h knows this type under the name that stands in the signature of the constructor. */
static inline const Name *asName(const Octaword &name) { return (const Name *)&name; }

static inline s64 nextSerial() { return D_006A2F28++; }

/* A hit without the vector type: copies of it are ordered like in the game. */
struct PlainHit {
    u128 direction, position;
    f32 power;
    u128 kind;
    s64 serial;
    PlainHit() {}
};

/* A hit in five rows of 16 bytes. */
struct HitRows {
    s128 row[5];
};

/* The three functions that put a hit into a queue: for a ball, a cylinder and a line. The hit is handed over by value. */
extern "C" {
void hitBall(boss_HitQueue *, u128 center, Entity *source, PlainHit hit, f32 radius) __asm__("boss_HitList_addSphere");
void hitCylinder(boss_HitQueue *, u128 from, u128 to, Entity *source, f32 radius, HitRows hit) __asm__("boss_HitList_addCapsule");
void hitLine(boss_HitQueue *, u128 from, u128 to, Entity *source, HitRows hit) __asm__("boss_HitList_addLine");
}

static inline void fillHitOfKind(Hit *hit, u128 kind, u128 direction, u128 position, f32 power)
{
    (u128 &)hit->direction = direction;
    (u128 &)hit->position = position;
    hit->power = power;
    hit->kind = kind;
    hit->serial = nextSerial();
}

/* The bosses hit without a kind, and mostly up from the ground: direction (0, 1, 0). */
static inline void fillHit(Hit *hit, u128 direction, u128 position, f32 power)
{
    fillHitOfKind(hit, 0, direction, position, power);
}

/* The one of the library may return 0 as far as the compiler knows, so it tests the result. */
inline void *operator new(unsigned int, void *place) throw() { return place; }
/* For the members of an object no test is needed. */
inline void *operator new(unsigned int, boss_PinkEffects *place) { return place; }
inline void *operator new(unsigned int, boss_PinkSounds *place) { return place; }

/* A name that the compiler has put into the data, all 32 bytes of it. */
struct ConstantName {
    char text[32];
} __attribute__((aligned(16)));

/* The parts of std::vector that this file uses, for elements of 32 bytes (names) and of 16 bytes (positions). The functions
 * are the ones of the library of the compiler; other files use them as well. */
struct FalseType {};
struct RandomAccess {};

template <class T>
class VectorIterator {
    T *current;
public:
    explicit VectorIterator(T *const &p) : current(p) {}
    T *const &base() const { return current; }
    T &operator*() const { return *current; }
    VectorIterator &operator++() { ++current; return *this; }
};
template <class T>
inline bool operator!=(const VectorIterator<T> &a, const VectorIterator<T> &b) { return a.base() != b.base(); }
template <class T>
inline int operator-(const VectorIterator<T> &a, const VectorIterator<T> &b) { return a.base() - b.base(); }

typedef VectorIterator<Octaword> NameIterator;
typedef VectorIterator<Quadword> PositionIterator;

struct EmptyAllocator {
    u8 unused[16];
};

extern "C" {
void std_deallocate_Octaword(Octaword *, u32 count);
void std_deallocate_Vector(Quadword *, u32 count);
void std_destroyRange_Octaword(NameIterator first, NameIterator last, FalseType) throw();
void std_destroyPointers_Octaword(Octaword *first, Octaword *last, FalseType);
void std_destroyPointers_Vector(Quadword *first, Quadword *last, FalseType);
Octaword *std_copy_Octaword(const Octaword *first, const Octaword *last, Octaword *out, RandomAccess);
Quadword *std_copy_Vector(const Quadword *first, const Quadword *last, Quadword *out, RandomAccess);
Octaword *std_uninitializedCopy_Octaword(NameIterator first, NameIterator last, Octaword *out, FalseType) throw();
Quadword *std_uninitializedCopy_Vector(PositionIterator first, PositionIterator last, Quadword *out, FalseType) throw();
Octaword *std_copyBackward_Octaword(Octaword *first, Octaword *last, Octaword *out, RandomAccess) throw();
Quadword *std_copyBackward_Vector(Quadword *first, Quadword *last, Quadword *out, RandomAccess) throw();
PositionIterator std_vector_Vector_erase(QuadwordVector *, PositionIterator first, PositionIterator last);
void std_vector_Octaword_insertAux(OctawordVector *, NameIterator place, const Octaword &value);
void std_vector_Vector_insertAux(QuadwordVector *, PositionIterator place, const Quadword &value);
void std_vector_Octaword_pushBack(OctawordVector *, const Octaword &value);
void std_vector_Vector_pushBack(QuadwordVector *, const Quadword &value);
void *malloc_alloc_oom_malloc(u32 size);          /* malloc again after the handler for full memory */
void *malloc(u32);
void free(void *);
}

/* The constructor of boss_StagePoints. */
static inline void construct(boss_StagePoints *points)
{
    points->table = boss_StagePoints_vtable;
    {
        EmptyAllocator allocator;
        std_vector_Octaword_construct(&points->names, &allocator);
        std_allocator_Octaword_destruct(&allocator);
    }
    {
        EmptyAllocator allocator;
        /* matching device: the address waits in a0, which decides the registers for the two allocators */
        register void *positions asm("a0") = &points->positions;
        asm("" : "=r"(positions) : "0"(positions));
        std_vector_Vector_construct(positions, &allocator);
        std_allocator_Vector_destruct(&allocator);
    }
    strcpy(points->prefix, "");
}

/* Fills standPoints with all points of the stage whose name begins with prefix. */
template <class Owner>
static inline void collectStandPoints(Owner *self, const char *prefix)
{
    strcpy(self->standPoints.prefix, prefix);
    Octaword *last = self->standPoints.names.finish, *first = self->standPoints.names.start;
    Octaword *tail = std_copy_Octaword(last, last, first, RandomAccess());
    s32 count = last - first;
    std_destroyRange_Octaword(NameIterator(tail), NameIterator(self->standPoints.names.finish), FalseType());
    self->standPoints.names.finish -= count;
    std_vector_Vector_erase(&self->standPoints.positions, PositionIterator(self->standPoints.positions.start),
                            PositionIterator(self->standPoints.positions.finish));
    PlaceholderTable_visit(stagePlaceholders, &self->standPoints);
}

/* The skeleton of a model, as far as this file writes to it. */
struct Skeleton {
    u8 pad00[0x30];
    bool unknown_30;
    u8 pad31[0x118 - 0x31];
    s32 lightMask;          /* 0x118: the lights that shine on it, 16 for the boss (boss_ManagerPink_createLights) */
};

/* A model with the fields that boss_base.h does not name. */
struct PinkPuppet {
    u8 pad00[0x0C];
    Entity *owner;          /* 0x0C */
    boss_EnemyDance *onMotionEnd; /* 0x10: is told when a motion is over */
    u8 pad14[0x50 - 0x14];
    u128 direction;         /* 0x50: Puppet_setAngle turns it */
    u8 pad60[0xAC - 0x60];
    bool castsShadow;       /* 0xAC (probably): off for the curtain */
    f32 shadowSize;         /* 0xB0: 5 times the opacity (probably the size of the shadow) */
    u8 padB4[0x114 - 0xB4];
    f32 blendTime;          /* 0x114: seconds from one motion to the next */
    u8 pad118[0x1F0 - 0x118];
};

extern "C" {
extern const void *boss_Energy_vtable[];        /* the functions of boss_HealthBar */
extern const void *boss_FloatSlide_vtable[];        /* the functions of boss_Fade */
extern const void *boss_ColorFlash_vtable[];        /* the functions of boss_ColorFlash */
/* Reads the health that the game keeps under a name, or sets it to maximum if there is none. Without hold it is at least 30
 * percent of maximum. */
void boss_Energy_init(boss_HealthBar *, const char *name, bool hold, f32 maximum);
void boss_Energy_destruct(boss_HealthBar *);    /* destructs it and keeps the health under its name */
/* Puts the health into the debug menu of the boss. */
void boss_Energy_addToDebugMenu(boss_HealthBar *, Entity *, boss_DebugMenus *);
}

static inline void construct(boss_HealthBar *health)
{
    health->table = boss_Energy_vtable;
    health->value = 0.0f;
    health->maximum = 0.0f;
    health->before = 0.0f;
    health->saved = false;
    health->name = 0;
}

static inline void construct(boss_Fade *fade)
{
    fade->table = boss_FloatSlide_vtable;
    fade->value = 0.0f;
    fade->duration = 0.0f;
    fade->goal = 0.0f;
    fade->rate = 0.0f;
}

static inline void construct(boss_ColorFlash *flash)
{
    flash->table = boss_ColorFlash_vtable;
    flash->color = 0;
    flash->keys = 0;
    flash->loops = 1;
    flash->strength = 1.0f;
    flash->rate = 1.0f;
    flash->index = 0;
    flash->tick = 0;
    flash->skeleton = 0;
}

/* The part gets a call of its update in each frame. */
static inline void addPart(boss_bossBase *self, void *part)
{
    boss_Part **parts = self->parts.part;
    s32 count = self->parts.count;
    parts[count] = (boss_Part *)part;
    self->parts.count = count + 1;
}

#endif
