#ifndef GAME_BOSSES_BLUE_LOCAL_H
#define GAME_BOSSES_BLUE_LOCAL_H

/*
 * What only the sources of the blue boss need: the functions of other files that they call, and small helpers for vectors, names
 * and matrices. The functions declared at the start belong to other files; the comments say what they do.
 */
#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/blue.h"
#include "m2c_ee_packed.h"

void operator delete(void *) throw();
inline void *operator new(unsigned int, void *place) { return place; }

/* simd::Octaword as a class with a copy constructor: it is handed over in memory */
struct Name {
    u128 lo, hi;
};

/* What a line between two points hits. */
struct SegmentHit {
    u128 point, normal;
    u8 pad20[12];
    bool hit;
};

/* The objects whose shapes are near a point. */
struct EntityHitList {
    struct Item {
        Entity *entity;
        s32 shape;
    } *item;
    s32 count;
    bool found;
};

/* One component of a vector: the address of the vector and the number. */
struct VectorElement {
    u128 *vector;
    s32 index;
};

extern "C" {
/* tables of virtual functions */
extern const void *boss_ManagerBlue_vtable[], *boss_CrateRestorer_vtable[], *boss_PlaceVisitor_vtable[];
extern const void *boss_EnemyManagerBlue_vtable[], *boss_Blue_vtable[], *boss_Blue2_vtable[], *boss_Dinamite_vtable[];
extern const void *boss_MonkeyPart_vtable[], *boss_PlayerListener_vtable[], *boss_DamageListener_vtable[];
extern const void *boss_Part_vtable[], *boss_ColorFlash_vtable[], *boss_ColorFlashBase_vtable[], *ModelEvent_vtable[];
extern const void *boss_Energy_vtable[], *boss_FloatSlide_vtable[], *boss_VectorSlide_vtable[], *boss_Push_vtable[];
extern const void *boss_CameraShake_vtable[];

/* data of this file. matching device: asm gives static data the name that the address has in config/ */
extern boss_MotionEntry boss_Blue_bodyMotions[24], boss_Blue_gunMotions[24], boss_Blue_bikeMotions[23];
extern boss_MotionEntry boss_Blue2_bodyMotions[9], boss_Blue2_gatlingMotions[9];
extern const char *boss_Blue_shotFront, *boss_Blue_shotRight, *boss_Blue_shotLeft, *boss_Blue_shotBehind; /* names of motions */
extern const char *boss_Blue_stateNames[], *boss_Blue2_stateNames[], *boss_Dinamite_stateNames[];
extern const char *boss_EnemyManagerBlue_stateNames[];
extern boss_BlueCrossing boss_BlueField_crossings[];
extern simd::Vector boss_BlueField_directions[];
extern s32 boss_Blue_duelNumber;
extern const char *boss_Blue_demoCameras[2], *boss_Blue2_demoCameras[4];
extern bool boss_Blue_isNewFight, boss_Blue_throwsBigDynamite;
extern s32 boss_Blue_dynamiteThrows, boss_Blue2_demoCuts, boss_Blue2_flashFrames, boss_Dinamite_serial;

extern s64 D_006A2F28;      /* number of the next hit, see Hit::serial */
extern u8 gameRandom[];     /* the generator of random numbers */
extern s32 stagePlaceholders;      /* the places of the stage */

/* the managers */
void boss_Manager_construct_base(boss_Manager *self, const simd::Octaword *name) throw();
void boss_Manager_destruct_base(boss_Manager *self);
void boss_createCamerasBlue() throw();                           /* makes the cameras of the bosses */
void stageSounds_ignoreStageName(Name) throw();                       /* does nothing; the debug version probably printed the name */
void boss_debugMenu_setBossName(const char *) throw();
void boss_debugMenu_setEffects(const char **effects, s32 count) throw();    /* the effects of this fight */
void PlaceholderTable_visit(s32 places, void *visitor);          /* calls the visitor for each place of the stage */

/* the C library and the heap */
s32 sprintf(char *, const char *, ...) throw();
void _ZdlPv(void *) throw();
f32 fastSin(f32);
f32 fastCos(f32);
f32 fastAtan(f32);                     /* arc tangent */
simd::Octaword Octaword_fromText(const char *text) throw();
void boss_bossBase_construct_named(boss_bossBase *self, const simd::Octaword &name, u128 origin, s32 kind)
    asm("boss_bossBase_construct_base");
void Octaword_fromTextTo(simd::Octaword *out, const char *text) throw() asm("Octaword_fromText"); /* the same */

/* random numbers */
s32 Random_int(void *generator, s32 from, s32 to);   /* from <= n < to */
f32 Random_float(void *generator, f32 from, f32 to);
s32 boss_pickWeighted(s32 *weights, s32 count);             /* the index of one of the weights, -1 if all are 0 */
s32 boss_pickModeByName(const char *row);                     /* one of the ten weights of a row in the table of the bosses */
u128 randomDirectionInSpace() throw();                           /* a random direction */

/* tables */
s32 configPool_findTable(const char *file, s32 type) throw();          /* finds a loaded table */
s32 Exdbb_BlueParam_getTypeName();                                            /* the type of b_BlueParam */
boss_BlueParam *Exdbb_BlueParam_getRow(s32 table, s32 row) throw();
s32 boss_isRematch() throw();                                    /* 1 if one of three switches of the game is on, else 0 */
s32 Exdbboss_float_tbl_getTypeName();                                    /* the type of b_blue_fielddiv_tbl */
u8 *Exdbboss_float_tbl_getRow(s32 table, s32 row);
f32 boss_readFloat(void *row, s32 column);
s32 boss_BlueField_getTable();
boss_BlueCrossing *boss_BlueField_findCrossing(s32 x, s32 z, s32 fromX, s32 fromZ);
f32 boss_Blue_atan2(f32 x, f32 z);
s32 boss_FloatTable_findLevel(s32 table, s32 row, f32 value);       /* the cell that a coordinate lies in */

/* the player and the camera */
u8 boss_isMonkeyPartHidden();
Entity *getPlayer();
bool isPlayer(Entity *) throw();
u128 boss_getPlayerPosition();                                   /* position of the player */
f32 boss_getDistanceToPlayer(u128 from);                           /* distance to the player */
u128 boss_getDirectionToPlayer(u128 from);                          /* horizontal direction to the player */
u128 boss_getDirection(u128 from, u128 to);                 /* horizontal direction */
f32 boss_getAngleBetween(u128 a, u128 b);                      /* horizontal angle between two directions, radians */
f32 boss_getCosine(u128 a, u128 b);                      /* cosine of the angle between two directions */
u128 boss_getCameraPosition();                                   /* position of the camera */
u128 boss_getViewDirection();                                   /* horizontal direction in which the camera looks */
s32 boss_isInView(u128 point, f32 angle);               /* whether a point is within this angle of the view */
bool boss_isPlayerAlive();                                   /* false if the player is dead (probably) */
void boss_holdPlayer();                                   /* the player cannot be moved */
void boss_releasePlayer();                                   /* and can be moved again */
void boss_placePlayerAt(u128 position, bool);                /* puts the player there */
void boss_resetPlayCamera(f32 seconds);                        /* takes the camera back behind the player */
void boss_switchCamera(const char *camera, f32 seconds);    /* changes to a camera by its name */
void boss_beginFlagEvent();                                   /* holds the camera where it is */
void boss_endFlagEvent();                                   /* and lets it go */
void stageCommand_beginModelEvent(void *camera);                       /* switches to a camera object */
void boss_disableGenie();                                   /* hides the player's gadgets (probably) */
void boss_enableAndRecallGenie();                                   /* and shows them again */

/* fades of the whole picture, seconds */
void screenFade_toBlack(f32 seconds);                        /* to black */
void screenFade_fromBlack(f32 seconds);                        /* from black */
void screenFade_toWhite(f32 seconds);                        /* to white */
void screenFade_fromWhite(f32 seconds);                        /* from white */
s32 screenFade_isBusy();                                    /* whether the picture is fading */
s32 boss_isSkipPressed();                                    /* whether the button that skips a demo is pressed */
void screenGhost_start(f32, f32);                           /* sets four numbers, perhaps a flash of the picture */

/* the parts of a boss */
void boss_Energy_addToDebugMenu(void *energy, void *owner, void *debugMenu);
/* begins with the energy stored under this name, or with the maximum if there is none; keep false: with 30 percent at least */
void boss_Energy_init(boss_Energy *self, const char *name, u8 keep, f32 maximum);
void boss_Energy_save(boss_Energy *self);                  /* stores it under its name */
void boss_Energy_destruct(boss_Energy *self) throw();          /* the destructor */
void boss_HitReaction_construct(boss_DamageMeter *self);
void boss_HitReaction_setFlinches(boss_DamageMeter *self, s32 reacts);
void boss_HitReaction_setAddsUp(boss_DamageMeter *self, s32 addsUp);
void boss_HitReaction_hit(boss_DamageMeter *self, f32 power);
void boss_HitReaction_report(boss_DamageMeter *self, boss_DamageListener *listener);
void boss_PlayerEnergy_construct(f32 *playerEnergy);
void boss_PlayerEnergy_watch(f32 *playerEnergy, boss_PlayerListener *listener);
void boss_DemoEvent_construct(boss_DemoCamera *self);
void boss_DemoEvent_end(boss_DemoCamera *self);              /* ends it */
void boss_DemoEvent_setPlace(boss_DemoCamera *self, WorldMatrix place);
void boss_Lamp_construct(boss_Lamp *self);
void boss_Lamp_init(boss_Lamp *self, void *owner, void *model);
void boss_Lamp_remove(boss_Lamp *self);                    /* switches it off */
void boss_Lamp_setEnergy(boss_Lamp *self, f32 energy);        /* energy from 0 to 1 */
void boss_Attachment_construct_base(void *trigger) throw();              /* constructor of boss_Trigger */
void boss_Attachment_destruct_base(void *trigger) throw();              /* destructor */
void boss_Attachment_start(boss_Trigger *self);                 /* starts it */
void boss_Attachment_startAfter(boss_Trigger *self, f32 seconds);    /* starts it after a delay */
void boss_Attachment_stop(boss_Trigger *self);                 /* ends it */
void boss_Attachment_setStopsWithIt(boss_Trigger *self, s32 staysAlive);
void boss_Effect_construct(boss_Effect *self);
void boss_Effect_destruct(boss_Effect *self) throw();
void boss_Effect_init(boss_Effect *self, void *owner, const char *name, s32 place, s32 mode);
void boss_Effect_setPosition(boss_Effect *self, u128 position);
void boss_Effect_setUniformScale(boss_Effect *self, f32 size);
void boss_Sound_construct(boss_Sound *self) throw();
void boss_Sound_destruct(boss_Sound *self) throw();
void boss_Sound_init(boss_Sound *self, void *owner, const char *name, s32) throw();
boss_Sound *boss_pickSound(s32 silent, boss_Sound *a, boss_Sound *b, boss_Sound *c, boss_Sound *d, boss_Sound *e); /* one of them */
void boss_Stream_play(boss_Stream *self, const char *name);
void boss_Stream_stop(boss_Stream *self);                  /* ends it */
s32 boss_Stream_hasStarted(boss_Stream *self);                   /* whether it can begin */
void boss_DebugMenus_release(void *debugMenus);                   /* frees them */
void boss_setEnemiesAllowed(s32 on);                             /* whether enemies are created */
s32 boss_areEnemiesAllowed();
void boss_Throw_solve(boss_Throw *self, s32 unknown);      /* 2: finds time and speed from the other four */

/* models */
void boss_Puppet_construct(boss_Puppet *self, void *owner, const simd::Octaword &model, boss_MotionEntry *motions, s32 count);
void Puppet_destruct_base(boss_Puppet *self);                  /* the destructor */
void boss_Puppet_play(boss_Puppet *self, const char *motion);      /* plays it */
void boss_Puppet_fadeTo(boss_Puppet *self, const char *motion);      /* plays it after a mixture */
void boss_Puppet_playPair(boss_Puppet *self, const char *a, const char *b); /* mixes two motions, see weight */
s32 boss_Puppet_hasPlayed(boss_Puppet *self, const char *motion);       /* whether it has ended; 0 for any */
void boss_Puppet_update(boss_Puppet *self);                  /* moves the motion on */
void boss_Puppet_placeModel(boss_Puppet *self);
void *boss_Puppet_getModel(boss_Puppet *self);                 /* the scenery model inside */
WorldMatrix boss_Puppet_getNodeMatrix(boss_Puppet *self, const char *point);
/* matching device: the same with the address of the result as an argument */
void getPoint(WorldMatrix *out, boss_Puppet *self, const char *point) asm("boss_Puppet_getNodeMatrix");
WorldMatrix boss_getPointMatrix(SceneryModel *model, const char *point);
void Puppet_setRate(boss_Puppet *self, s32 motion, f32 rate);
void Puppet_setContext(boss_Puppet *self, s32);
void Puppet_show(boss_Puppet *self, s32 visible);
void Puppet_setPosition(boss_Puppet *self, const u128 *position);
void Puppet_setDirection(boss_Puppet *self, u128 direction);
u32 Puppet_setShadowMark(boss_Puppet *self, const simd::Octaword &point);
void Puppet_addShapes(boss_Puppet *self, const simd::Octaword &shape);      /* takes part in hit tests */
void Puppet_addCollision(boss_Puppet *self, const simd::Octaword &shape);      /* others collide with it */
void Puppet_createSimulations(boss_Puppet *self);
void Puppet_updateSimulations(boss_Puppet *self);
void Puppet_draw(boss_Puppet *self);
void boss_ColorFlash_destruct(boss_ColorFlash *self) throw();
const void *colorFlash_getDamageKeys();                            /* the colors of a flash after a hit */
void boss_ColorFlash_start(boss_ColorFlash *self, const void *keys, f32 strength, f32 speed);
void boss_ColorFlash_update(boss_ColorFlash *self);
void boss_ColorFlash_apply(boss_ColorFlash *self);
s32 ExdbMonkeyProfile_getTypeName();                                    /* the type of monkeyprofile */
void *ExdbMonkeyProfile_findRow(s32 table, simd::Octaword *name);
void boss_enterMonkey(u128 position, const simd::Octaword *monkey); /* shows the monkey on the radar */
void boss_markMonkey(const simd::Octaword *monkey);       /* the monkey counts as caught */

/* objects */
Entity *entities_find(const simd::Octaword *name);
void Entity_kill(void *entity);
void entities_killKinds(s32 kinds);
void EntityKinds_constructFromFour(s32 *kinds, s32 a, s32 b, s32 c, s32 d);     /* a mask of EntityKind */
s32 EntityHandle_isValid(EntityHandle *self);
void EntityHandle_assign(EntityHandle *self, Entity *entity);
void EntityHandle_destruct(EntityHandle *self) throw();
Entity *EntityHandle_get(EntityHandle *self);              /* reads the pointer */
s32 enemy_getCount(void *);                              /* number of enemies alive */
void *BreakableEntity_create(void *settings);
void *Exploade_create(const simd::Octaword *name, const char *kind, u128 position, u128 direction, Entity *source);
s32 Bullet_create(simd::Octaword *name, const char *kind, u128 position, u128 direction, void *owner);
s32 boss_Cutin_create(const char *name, u8, f32 delay);
void *findDamageReceiver(const simd::Octaword &name);        /* a row of the table of hits */
void DamageReceiver_getReaction(void *hitTable, const Hit *hit);

/* shapes and hits */
EntityHitList FoundObjects_constructInSphere(u128 center, f32 radius, Entity *self, s32 kinds) throw();
void endHitList(EntityHitList *) throw() asm("EntityHitList_destruct");
SegmentHit LineHit_construct(u128 from, u128 to, void *, s32, s32);
void LineHit_constructAnyRadius(SegmentHit *out, u128 from, u128 to, void *, f32 radius, s32, s32);
void SegmentHit_destruct(SegmentHit *);
void collision_addBox(s32 kind, u128 position, WorldMatrix rotation, u128 size, Entity *self, s32 shape); /* a box for hits */
void collision_addSphere(s32 kind, u128 position, f32 radius, Entity *self, s32 shape);                      /* a ball */
void shadow_addBelow(u128 position, Entity *self, f32 radius, f32 range);  /* another ball, perhaps a warning for others */

/* effects with a handle */
s32 EffectHandle_isAlive(s16 *handle);                         /* whether it still runs */
void EffectHandle_remove(s16 *handle);                        /* ends it */
WorldMatrix *EffectHandle_placement(s16 *handle);                /* its matrix */
void *effects_playAt(s16 *handle, const simd::Octaword *name, u128 position); /* starts one */

/* curves */
void Curve_setThreePoints(boss_Curve *self, u128 start, u128 middle, u128 end, s32 closed);
s32 Curve_move(boss_Curve *self, f32 length);        /* moves on by a length; whether the end is reached */
u128 Curve_calculatePoint(boss_Curve *self);                   /* calculates the point */

/* the cameras of the demos */
void boss_Util_MotionCamera_construct(boss_Util_MotionCamera *self, const char **motions, s32 count, const char *name);
void boss_Util_MotionCamera_setUsesZoom(boss_Util_MotionCamera *self, s32 zoom);
void boss_Util_MotionCamera_remove(boss_Util_MotionCamera *self);       /* ends it */

/* copies of the inline functions for vectors, at the end of this file */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 simd_Vector_get(u128 v, s32 index);
u128 simd_Vector_with(u128 v, s32 index, f32 value);
void simd_VectorElement_construct(VectorElement *self, u128 *vector, s32 index);
s32 simd_matchesPattern(u128 value, u128 pattern);
u128 simd_normalize(u128 v);
f32 simd_getX(u128 v);
f32 simd_getY(u128 v);
f32 simd_getZ(u128 v);
u128 simd_withW(u128 v, f32 w);
u128 simd_multiplyQuaternions(u128 a, u128 b);
}

/* ---- vectors ---- */

/* matching device: the fields are read and written as 128-bit integers, which gives the order of loads and stores in retail */
static inline u128 &bits(simd::Vector &v) { return (u128 &)v; }

/* matching device: pack the four floats in the general registers, without a way through memory */
static inline u128 vector(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: the same with the second half first */
static inline u128 vectorZwXy(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* A vector with four times the same number. */
static inline u128 splat(f32 x)
{
    VuWords pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return (u128)__builtin_mips5900_ppacw(pair, pair);
}

static inline VuFloats floats(u128 v) { return (VuFloats)v; }
static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, floats(a), floats(b), floats(a)); }
static inline u128 sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, floats(a), floats(b), floats(a)); }
static inline u128 scaled(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, floats(v), f, floats(v)); }

/* x * x + y * y + z * z of the products of two vectors, in all components */
static inline VuFloats dot(VuFloats a, VuFloats b)
{
    VuFloats d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* matching device: read the low word as a float */
static inline f32 lowWord(u128 v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 length(u128 v)
{
    VuFloats d = dot(floats(v), floats(v));
    return __builtin_sqrtf(lowWord((u128)d));
}

static inline u128 normalized(u128 v)
{
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, dot(floats(v), floats(v)), 1));
    return (u128)__builtin_mips5900_vmulf(15, floats(v), inverse, floats(v));
}

/* One component of a vector in memory. */
struct Point;
struct PointElement {
    Point *const point;
    const s32 index;
    PointElement(Point *p, s32 i) : point(p), index(i) {}
    operator f32() const;
};
struct Point {
    u128 q;
    Point() {}
    Point(u128 v) { q = v; }
    PointElement operator[](s32 i) { return PointElement(this, i); }
};
inline PointElement::operator f32() const
{
    u128 t;
    /* matching device: turn the vector by index words; the three nops are the wait that the shift register needs */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(point->q));
    return lowWord(t);
}

/* matching device: the same with fields that are not const. A const field never conflicts with a store. */
struct LoosePoint;
struct LooseElement {
    LoosePoint &point;
    s32 index;
    LooseElement(LoosePoint &p, s32 i) : point(p), index(i) {}
    operator f32() const;
};
struct LoosePoint {
    u128 q;
    LoosePoint() {}
    LooseElement operator[](s32 i) { return LooseElement(*this, i); }
};
inline LooseElement::operator f32() const
{
    u128 t;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(point.q));
    return lowWord(t);
}

/* matching device: as vector(), with the halves in quadwords: one copy more */
static inline u128 vectorQuads(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((VuWords)zw, (VuWords)xy);
}

/* matching device: as vector(), the first half in t7 */
static inline u128 vectorT7(f32 x, f32 y, f32 z, f32 w)
{
    register VuWords xy asm("t7");
    VuWords zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: as vector(), the second half as a quadword */
static inline u128 vectorQuadZw(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((VuWords)zw, xy);
}

/* ---- names of 16 bytes, compared at once ---- */

typedef char VuBytes __attribute__((vector_size(16)));

/* matching device: compare with the register that is always 0 */
static inline u128 zeroBytes(u128 v)
{
    u128 r;
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* Whether two names are the same. */
static inline s32 equal(u128 a, u128 b)
{
    VuWords comparison = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    s32 result;
    /* matching device: one flag from the four comparisons */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(comparison));
    return result;
}

/* matching device: the same with the other way to write "not" */
static inline s32 allSetNot(u128 comparison)
{
    s32 result;
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(comparison));
    return result;
}

/* ---- */

/* The base classes of Blue. matching device: without the question whether self is 0, which a conversion asks. */
#ifdef VERSION_SCPS_15096
enum { MONKEY_PART = 0x124, PLAYER_LISTENER = 0x128, DAMAGE_LISTENER = 0x12C, BASE = 0 };
#else
enum { MONKEY_PART = 0, PLAYER_LISTENER = 4, DAMAGE_LISTENER = 8, BASE = 0x10 };
#endif

/* Whether he has come into another cell in the last step. */
#ifdef VERSION_SCPS_15096
#define DIFFERENT(a, b) ((a).x != (b).x || (a).z != (b).z)
#else
#define DIFFERENT(a, b) ((a).both != (b).both)
#endif
#define CELL_CHANGED(self) DIFFERENT((self)->previousCell, (self)->cell)

/* From a base class back to the object, for the functions named _thunk. */
#define FROM(distance) ((boss_Blue *)((u8 *)self - (distance)))

static inline boss_bossBase *base(boss_Blue *self) { return (boss_bossBase *)((u8 *)self + BASE); }
static inline boss_PlayerListener *playerListener(boss_Blue *self) { return (boss_PlayerListener *)((u8 *)self + PLAYER_LISTENER); }
static inline boss_DamageListener *damageListener(boss_Blue *self) { return (boss_DamageListener *)((u8 *)self + DAMAGE_LISTENER); }
static inline boss_bossBase *base(boss_Blue2 *self) { return self; }
static inline boss_PlayerListener *playerListener(boss_Blue2 *self) { return (boss_PlayerListener *)((u8 *)self + 0x128); }
static inline boss_DamageListener *damageListener(boss_Blue2 *self) { return (boss_DamageListener *)((u8 *)self + 0x12C); }

/* The model of the body: this file knows more about it than the base class. */
static inline f32 energyRatio(boss_Blue *self) { return self->energy.value / self->energy.maximum; }
static inline f32 energyRatio(boss_Blue2 *self) { return self->energy.value / self->energy.maximum; }

/* Takes energy away. Of several hits in one frame only the strongest counts. */
template <class Boss> static inline bool reduceEnergy(Boss *self, f32 power)
{
    f32 value = self->energy.before - power;
    if (self->energy.value < value)
        return false;
    self->energy.value = value;
    return true;
}

static inline boss_Puppet *&body(boss_bossBase *self) { return (boss_Puppet *&)self->model; }
static inline boss_Puppet *&body(boss_Blue *self) { return (boss_Puppet *&)self->model; }

/* Writes the addresses of the tables of virtual functions. */
static inline void setTables(boss_Blue *self)
{
#ifdef VERSION_SCPS_15096
    *(const void ***)self = boss_Blue_vtable;
    *(const void ***)((u8 *)self + MONKEY_PART) = boss_Blue_vtable + 0x84 / 4;
    *(const void ***)playerListener(self) = boss_Blue_vtable + 0xB0 / 4;
    *(const void ***)damageListener(self) = boss_Blue_vtable + 0xC0 / 4;
#else
    *(const void ***)self = boss_Blue_vtable;
    *(const void ***)playerListener(self) = boss_Blue_vtable + 0x70 / 4;
    *(const void ***)damageListener(self) = boss_Blue_vtable + 0x80 / 4;
    *(const void ***)base(self) = boss_Blue_vtable + 0xA4 / 4;
#endif
}

static inline void setTables(boss_Blue2 *self)
{
    *(const void ***)self = boss_Blue2_vtable;
    *(const void ***)((u8 *)self + 0x124) = boss_Blue2_vtable + 0x78 / 4;
    *(const void ***)playerListener(self) = boss_Blue2_vtable + 0xA4 / 4;
    *(const void ***)damageListener(self) = boss_Blue2_vtable + 0xB4 / 4;
}

/* The curve as the constructor needs it: matrices with a constructor and six doublewords. */
struct UnfilledCurve {
    struct Matrix {
        f32 m[4][4] __attribute__((aligned(16)));
        Matrix() { Matrix_construct(this); }
    } a, b;
    s64 rest[6];
};

/* matching device: call the destructor of the base class through a variable, so that the call does not become a jump */
static inline void destructBase(boss_bossBase *self)
{
    void (*destruct)(boss_bossBase *) = boss_bossBase_destruct_base;
    destruct(self);
}

/* matching device: a hit as quadwords, for the order in which it is copied */
struct HitWords {
    s128 direction, position;
    f32 power;
    u8 pad24[12];
    s128 kind, serial;
};

static inline s64 nextHitSerial() { return D_006A2F28++; }

static inline void playAll(boss_Blue *self, const char *motion)
{
    boss_Puppet_play((boss_Puppet *)self->model, motion);
    boss_Puppet_play(self->gun, motion);
    boss_Puppet_play(self->bike, motion);
}

/* The name of a part, a point or a kind of hit: 16 bytes, compared as one number. */
union Name16 {
    char text[16];
    u128 q;
};
/* The row of b_BlueParam for the present difficulty. */
static inline boss_BlueParam *readParam()
{
    s32 table = configPool_findTable("b_BlueParam.exdb", Exdbb_BlueParam_getTypeName());
    return Exdbb_BlueParam_getRow(table, boss_isRematch());
}

/* The three directions of the way of Blue as points with components. */
static inline Point &wayOutOf(boss_Blue *self) { return (Point &)self->wayOut; }
static inline Point &nextWayOf(boss_Blue *self) { return (Point &)self->nextWay; }
static inline Point &wayInOf(boss_Blue *self) { return (Point &)self->wayIn; }

/* The matrix of a point of a model, with rows of floats. */
struct ShotMatrix {
    VuFloats row[4];
};
extern "C" ShotMatrix shotMatrix(boss_Puppet *self, const char *point) asm("boss_Puppet_getNodeMatrix");

/* A vector times a matrix. */
static inline VuFloats transformed(const ShotMatrix *m, VuFloats v)
{
    VuFloats sum = __builtin_mips5900_vmulbc(15, m->row[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m->row[1], v, 2, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m->row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, sum, m->row[3], v, 8, v);
}

/* As boss_bossBase::activeStep. matching device: with the fields of the whole object, not of its base class. */
static inline s32 activeStep(boss_Blue *self)
{
    s32 step = -1;
    if (!self->awaitsMotion && !(self->stepDelay > 0.0f))
        step = self->step;
    return step;
}

/* Whether nothing stands between him and the player, both 10 units above their feet. */
static inline bool seesPlayer(boss_Blue *self)
{
    u128 end = add(boss_getPlayerPosition(), simd_Vector_make(0.0f, 10.0f, 0.0f, 0.0f));
    SegmentHit hit = LineHit_construct(add(bits(self->origin), vector(0.0f, 10.0f, 0.0f, 0.0f)), end, 0, 0, 0);
    bool clear = !hit.hit;
    SegmentHit_destruct(&hit);
    return clear;
}

/* ---- matrices ---- */

/* matching device: the matrices of getWorldMatrix are of one class with a copy constructor, without which their places on the
 * stack differ */
struct Placement {
    u128 x, y, z, w;

    Placement() {}
    Placement(const Placement &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
Placement lookAlong(u128 direction) asm("boss_makeLookMatrix");
}

static inline Placement translation(u128 position)
{
    Placement m;
    Matrix_construct(&m);
    VuFloats w;
    w = __builtin_mips5900_vmove(7, (VuFloats)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = (u128)w;
    return Placement(m);
}

static inline Placement scaling(u128 size)
{
    Placement m;
    Matrix_construct(&m);
    VuFloats v = (VuFloats)size;
    m.x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.w = (u128)vuUnitW;
    return Placement(m);
}

/* The same size in all directions. */
static inline Placement scaling(f32 size)
{
    Placement m;
    Matrix_construct(&m);
    VuFloats v = (VuFloats)simd_Vector_make(size, size, size, 0.0f);
    m.x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.w = (u128)vuUnitW;
    return Placement(m);
}

static inline Placement operator*(const Placement &a, const Placement &b)
{
    Placement product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* matching device: two more matrices whose rows have other types, which gives the order of the copies in retail */
struct StoredMatrix {
    u128 x, y, z, w;

    StoredMatrix() {}
    StoredMatrix(u128 x_, u128 y_, VuWords z_, VuDoublewords w_)
    {
        *(VuDoublewords *)&w = w_;
        y = y_;
        *(VuWords *)&z = z_;
        x = x_;
    }
    StoredMatrix(const StoredMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct PlainMatrix {
    VuWords x, y, z;
    VuFloats w;

    PlainMatrix() {}
    PlainMatrix(const PlainMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    PlainMatrix &operator=(const PlainMatrix &m)
    {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

extern "C" {
void enterBox(s32 kind, u128 position, StoredMatrix rotation, u128 size, Entity *self, s32 shape) asm("collision_addBox");
}

/* matching device: call the virtual function for a StoredMatrix */
static inline StoredMatrix worldMatrix(boss_bossBase *self)
{
    struct Table {
        const void *before[11];
        StoredMatrix (*getWorldMatrix)(boss_bossBase *);
    };
    return (*(Table **)self)->getWorldMatrix(self);
}

static inline StoredMatrix unturned()
{
    StoredMatrix m;
    Matrix_construct(&m);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords w;
    /* matching device: a copy raises the priority of w */
    asm("" : "=r"(w) : "0"(last));
    u128 y = (u128)__builtin_mips5900_pcpyud(w, zero);
    VuWords first = __builtin_mips5900_prot3w((VuWords)y);
    u128 x = (u128)first;
    VuWords middle = __builtin_mips5900_prot3w(first);
    VuWords z;
    /* matching device: a copy keeps the stores of z after those of y */
    asm("" : "=r"(z) : "0"(middle));
    m.y = y;
    *(VuDoublewords *)&m.w = w;
    m.x = x;
    *(VuWords *)&m.z = z;
    return StoredMatrix(x, y, z, w);
}

static inline PlainMatrix plainTranslation(u128 position)
{
    PlainMatrix m;
    Matrix_construct(&m);
    VuFloats w;
    w = __builtin_mips5900_vmove(7, (VuFloats)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(last, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = (VuWords)y;
    m.z = z;
    return PlainMatrix(m);
}

/* Gives a model its matrix. */
static inline void place(boss_Puppet *model, StoredMatrix matrix, u128 *position)
{
    (StoredMatrix &)model->matrix = matrix;
    Puppet_setPosition(model, position);
}

static inline void showOnRadar(u128 position)
{
    simd::Octaword monkey = Octaword_fromText("ape_bs2_00");
    boss_enterMonkey(position, &monkey);
}

/* matching device: as unturned(), without the copies */
static inline Placement noPlacement()
{
    Placement m;
    Matrix_construct(&m);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud((VuDoublewords)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Placement(m);
}

static inline void place(boss_Puppet *model, Placement matrix, u128 *position)
{
    (Placement &)model->matrix = matrix;
    Puppet_setPosition(model, position);
}

/* matching device: call the virtual function for a Placement */
static inline Placement placementOf(boss_bossBase *self)
{
    struct Table {
        const void *before[11];
        Placement (*getWorldMatrix)(boss_bossBase *);
    };
    return (*(Table **)self)->getWorldMatrix(self);
}

/* matching device: a matrix whose rows have four different types, for the camera of the demo */
struct CameraMatrix {
    u128 x;
    VuDoublewords y;
    u128 z;
    VuFloats w;

    CameraMatrix() {}
    CameraMatrix(const CameraMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
void enterPlacedBox(s32 kind, u128 position, Placement rotation, u128 size, Entity *self, s32 shape) asm("collision_addBox");
void setCameraPlace(boss_DemoCamera *self, CameraMatrix place) asm("boss_DemoEvent_setPlace");
}

static inline CameraMatrix demoPlace(u128 position)
{
    CameraMatrix m;
    Matrix_construct(&m);
    VuFloats w;
    w = __builtin_mips5900_vmove(7, (VuFloats)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(last, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (u128)x;
    m.y = y;
    m.z = (u128)z;
    return CameraMatrix(m);
}

/* matching device: whether the pause runs, as a function */
static inline bool paused(const boss_Blue2 *self) { return self->pause > 0.0f; }

/* matching device: the result in the register of the squares */
static inline VuFloats unitVector(VuFloats v)
{
    VuFloats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

/* matching device: the result in the register of the vector */
static inline u128 normalizedCopy(u128 a)
{
    VuFloats v = (VuFloats)a;
    VuFloats d = dot(v, v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inverse, v);
    return (u128)v;
}

/* matching device: a hit whose serial number is a doubleword, as it is declared */
struct HitWords2 {
    s128 direction, position;
    f32 power;
    u8 pad24[12];
    s128 kind;
    s64 serial;
    u8 pad48[8];
};

/* A vector as a class with operators. matching device: the results go through the constant register of the vector unit. */
struct Triple {
    VuFloats v;

    Triple() {}
    Triple(u128 a) { v = (VuFloats)a; }
    Triple(VuFloats a) { v = a; }
};
static inline Triple operator+(Triple a, Triple b)
{
    return Triple((u128)__builtin_mips5900_vadd(15, (VuFloats)a.v, (VuFloats)b.v, vuUnitW));
}
static inline Triple operator-(Triple a, Triple b)
{
    return Triple((u128)__builtin_mips5900_vsub(15, (VuFloats)a.v, (VuFloats)b.v, vuUnitW));
}
static inline Triple operator*(Triple a, f32 f) { return Triple((u128)__builtin_mips5900_vmulf(15, (VuFloats)a.v, f, vuUnitW)); }

/* matching device: a vector whose second half is given */
static inline u128 halfVector(f32 x, f32 y, VuWords zw)
{
    VuWords xy;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: maximum and minimum of the floating point unit with the operands in the order of retail */
static inline f32 higher(f32 a, f32 b) { asm("max.s %0,%1,%0" : "+f"(b) : "f"(a)); return b; }
static inline f32 lower(f32 a, f32 b) { asm("min.s %0,%1,%0" : "+f"(b) : "f"(a)); return b; }

/* matching device: matrices for the dynamite. Rows of one type, a constructor that runs before each product, and a scale that is
 * copied row by row. */
struct PlainRows {
    s128 row[4];
};

static inline PlainRows operator*(const PlainRows &a, const PlainRows &b)
{
    PlainRows product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* matching device: a hit as five quadwords */
struct FiveQuads {
    s128 q[5];
};

struct TranslationRows {
    VuWords x, y, z;
    VuFloats w;

    TranslationRows() {}
    TranslationRows(const TranslationRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline TranslationRows translationRows(u128 position)
{
    TranslationRows m;
    Matrix_construct(&m);
    VuFloats xyz = (VuFloats)position;
    VuFloats w;
    w = __builtin_mips5900_vmove(7, xyz, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(last, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = (VuWords)y;
    m.z = z;
    return TranslationRows(m);
}

struct ScaleRows {
    VuFloats x, y, z, w;
};

struct UnfilledScale {
    VuFloats row[4];

    UnfilledScale() {}
    UnfilledScale &set(VuFloats size)
    {
        VuFloats z = __builtin_mips5900_vsub(11, size, size, size);
        VuFloats x = __builtin_mips5900_vsub(14, size, size, size);
        size = __builtin_mips5900_vsub(13, size, size, size);
        row[1] = size;
        row[0] = x;
        row[2] = z;
        row[3] = vuUnitW;
        return *this;
    }
};

static inline ScaleRows scaleRows(u128 size)
{
    UnfilledScale m;
    ScaleRows t;
    Matrix_construct(&m);
    t.w = vuUnitW;
    m.set((VuFloats)size);
    t.x = m.row[0];
    t.y = m.row[1];
    t.z = m.row[2];
    return t;
}

struct TurnPlacement {
    u128 row[4];

    TurnPlacement() { Matrix_construct(this); }
};

static inline TurnPlacement operator*(const TranslationRows &a, const ScaleRows &b)
{
    TurnPlacement product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

static inline TurnPlacement operator*(const TurnPlacement &a, const TurnPlacement &b)
{
    TurnPlacement product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

extern "C" {
PlainRows pointOfScenery(SceneryModel *model, const char *point) asm("boss_getPointMatrix");
void _ZdaPv(void *) throw();
void boss_Cutin_destruct(struct boss_Cutin *);
void boss_Cutin_delete(struct boss_Cutin *);
void boss_Cutin_begin(struct boss_Cutin *);
s32 boss_Cutin_isRunning(struct boss_Cutin *, s32, s32, s32);
}

#endif
