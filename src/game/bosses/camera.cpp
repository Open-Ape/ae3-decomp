/*
 * Three things that the bosses share: the parameter pages of their debug menus (boss_DebugMenus), their models with motions
 * (boss_Puppet), and the cameras of the fights. The headers debug_menu.h, puppet.h and camera.h explain the classes.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/camera.h"
#include "game/bosses/debug_menu.h"
#include "game/bosses/puppet.h"
#include "game/bosses/boss_vector.h"
#include "game/bosses/unit_matrix.h"
#include "m2c_ee_packed.h"

extern "C" {
extern bool D_00635548;                 /* the bosses and their cameras stand still in this frame */
extern f32 game_pictureRate;                  /* frames per second */
extern f32 game_pictureTime;                  /* seconds per frame */
extern const char *boss_debugNoTitle;          /* "name not set" */

void *_Znwj(u32) throw();
void _ZdlPv(void *) throw();
s32 sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
s32 strcmp(const char *, const char *) throw();
void Octaword_fromText(simd::Octaword *out, const char *text) throw();
u128 simd_Vector_with(u128 vector, s32 i, f32 value); /* the vector with another element i */

/* the library of all motions: their numbers and names */
void *getMotionTable(void) throw();
s32 MotionTable_find(void *library, const simd::Octaword *path) throw();
const char *MotionTable_getNameText(void *library, s32 motion);

/* the animator of a model: three slots, each with a motion, its time and a weight */
void Animator_setMotion(void *animator, s32 motion);         /* one motion alone */
void Animator_set2Motions(void *animator, s32 first, s32 second, f32 weight); /* two motions */
void Animator_set3Motions(void *animator, s32 first, s32 second, s32 third);
void Animator_setWeight(void *animator, s32 slot, f32 weight);
void Animator_setTime(void *animator, s32 slot, f32 time);
void Animator_setFirstTime(void *animator, f32 time);
s32 Animator_advance(void *animator, u8 looped, s32 slot, f32 step); /* advances a slot; true at the end of the motion */
s32 Animator_getMotionId(void *animator, s32 slot);            /* the motion */
f32 Animator_getTime(void *animator, s32 slot);            /* its time */
f32 Animator_getWeight(void *animator, s32 slot);            /* its weight */
f32 Animator_getLength(void *animator, s32 slot);            /* its length */
s32 Animator_lookUpNode(void *animator, const simd::Octaword *node, s32);
WorldMatrix *Animator_getModelMtxArray(void *animator);             /* the matrices of all nodes, relative to the model */

/* the base class of boss_Puppet */
void Puppet_construct_base(boss_Puppet *self, void *owner, u128 position, u128 direction, const simd::Octaword *name,
                   const simd::Octaword *model);
void Puppet_update(boss_Puppet *self);                  /* advances a single motion */
void Puppet_setMotion(boss_Puppet *self, const simd::Octaword *motion, s32, s32, f32); /* begins a motion */
void Puppet_preDraw(boss_Puppet *self);                  /* gives the model its place from position and direction */

void Model_setMatrix(SceneryModel *model, const WorldMatrix *matrix);
WorldMatrix boss_getPointMatrix(SceneryModel *model, const char *node);
void *Model_getMarks(SceneryModel *model);
WorldMatrix *LocatorSet_getLocal(void *nodes, s32 i);

/* ---- names and tables of the cameras ---- */

extern const void *boss_PuppetListener_vtable[], *boss_FightCameraSetup_vtable[];
extern const void *boss_FixedCamera_vtable[], *boss_BattleCamera_vtable[], *boss_PinkBattleCamera_vtable[];
extern const void *boss_TripleAttackCamera_vtable[], *boss_JanetCamera_vtable[], *boss_JanetMixCamera_vtable[];
extern const void *boss_RedCamera_vtable[], *boss_RedStillCamera_vtable[], *boss_BattleCamera3_vtable[];
extern const void *boss_DuelCamera_vtable[], *boss_LaneCamera_vtable[], *boss_ControlCamera_vtable[];

extern boss_ControlCamera *boss_controlCamera;
extern Camera *boss_janetMixCamera;
extern boss_FightCameraSettings boss_fightCameraSettings;

/* An object in the list of a camera: the camera calls it, by priority, and it writes its fields. */
struct CameraSetup {
    const void **table;
    const char *name;
    s32 priority;
};
extern s8 boss_fightCameraSetupMade;                   /* the object below is made */
extern CameraSetup boss_fightCameraSetup;
extern const char D_006BA480[];         /* "", its name */

/* The part of the camera of the player that the settings go to. */
struct SituationCameraFields {
    u8 pad000[0x204];
    f32 targetHeight;       /* 0x204 */
    f32 targetSide;         /* 0x208 */
    f32 targetForward;      /* 0x20C */
    f32 eyeHeight;          /* 0x210 */
    f32 eyeForward;         /* 0x214 */
    f32 eyeSide;            /* 0x218 */
    u8 pad21C[4];
    f32 distance;           /* 0x220 */
    f32 distanceFactor;     /* 0x224 */
};

/* A row of the table class boss_float_tbl. */
struct FloatTableRow {
    u8 pad00[0x24];
    f32 value[10];          /* T_00 to T_09 */
};

/* The name of the stage. */
struct StageName {
    VuWords low, high;
};
extern const StageName D_006BA5D0;      /* "specter2" */
const StageName *stage_getAreaName(void);
s32 simd_matchesPattern(VuWords text, VuWords pattern); /* the upper halves are equal where the pattern has text */

/* the tables of the game */
s32 Exdbboss_float_tbl_getTypeName(void) throw();                        /* the class of the table */
void *configPool_findTable(const char *file, s32 tableClass) throw();
FloatTableRow *Exdbboss_float_tbl_getRow(void *table, s32 row);
u128 boss_FloatTable_getVectorByName(void *table, const char *row) throw(); /* the first values of a row as a vector */

/* all cameras of the game */
void Camera_construct_base(Camera *self, const simd::Octaword *name) throw(); /* constructor */
void cameras_add(Camera *camera) throw();             /* enters it in the list of all cameras */
Camera *cameras_getCurrent(void);                            /* the current one */
Camera *cameras_find(const simd::Octaword *name);      /* finds one by its name */
void Camera_addRequest(void *camera, CameraSetup *setup) throw();
void *playerCamera_find(void) throw();                      /* the camera of the player */
void boss_switchCamera(const char *name, f32 seconds) throw(); /* makes a camera the current one, within a time */

Entity *getPlayer(void);
u128 boss_getPlayerPosition(void) throw();                       /* the position of the player */
f32 boss_getFraction(f32 value, f32 from, f32 to);         /* the part of the way from one to the other, 0 to 1 */
u128 boss_getDirectionToPlayer(u128 vector);                        /* the direction of a vector: its length becomes 1 */
u128 boss_rotateByAngle(u128 from, u128 to, f32 angle);      /* turns a direction towards another one, in radians */
VuFloats randomDirectionInSpace(void) throw();                   /* a random direction */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w) throw(); /* the vector x, y, z, w */

/* curves through three points, and the paths of motions */
void Curve_setThreePoints(Curve *self, u128 a, u128 b, u128 c, s32 mode);
u128 Curve_calculatePoint(Curve *self);
void boss_Motion_construct(MotionPath *self, const char *motion) throw();
s32 boss_Motion_findTrack(MotionPath *self, const char *node) throw();
void boss_Motion_getMatrix(WorldMatrix *out, MotionPath *self, s32 node);

/* the painter of the debug display: points and lines in space with a color, and texts */
struct DebugPainter {
    void *unknown;
};
extern s8 D_0072C6C8;                   /* the painter is made */
extern DebugPainter D_0072C6E0;
extern VuFloats D_00649200, D_00649220, D_00649240, D_006492B0, D_006492C0, D_006492E0; /* colors */
void DbgDraw_construct(DebugPainter *self);
void DbgDraw_addTextWithDepth(DebugPainter *self, VuFloats position, const char *text, s32);
void DbgDraw_addLine(DebugPainter *self, VuFloats from, VuFloats fromColor, VuFloats to, VuFloats toColor);
void DbgDraw_addMarker(DebugPainter *self, VuFloats position, VuFloats color, f32 size);

void boss_BattleCamera_construct_base(boss_BattleCamera *self, const char *name, s32 rule);
void boss_BattleCamera_construct(boss_BattleCamera *self, const char *name, s32 rule);
void boss_ControlCamera_construct(boss_ControlCamera *self);
void Curve_construct(Curve *self, u128 a, u128 b, u128 c, s32 mode);
void boss_FightCameraSettings_construct(boss_FightCameraSettings *self);
void boss_FightCamera_staticInit(s32 construct, s32 priority);

/* The empty constructor of a matrix, declared as it is used in boss_Puppet_getMatrix. */
WorldMatrix unsetMatrix() asm("Matrix_construct");
/* The same function as Matrix_setRows, declared as it is used: the matrix is its result. */
WorldMatrix makeRows(u128 x, u128 y, u128 z, u128 w) asm("Matrix_setRows");
}

/* ---- small helpers ---- */

static inline WorldMatrix identityMatrix()
{
    TranslationMatrix m;
    Matrix_construct(&m);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords w = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(w, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    WorldMatrix &rows = (WorldMatrix &)m;
    rows.row[3].q = (u128)w;
    rows.row[0].q = (u128)x;
    rows.row[1].q = (u128)y;
    rows.row[2].q = (u128)z;
    return WorldMatrix(rows);
}

/* One element of a vector in memory. matching device: reading it takes the three nops and the shift through the byte
 * shifter, as in the game. */
static inline f32 readLane(const u128 &vector, s32 i)
{
    u128 shifted;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(i * 4), "r"(vector));
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

struct LaneVector;

struct Lane {
    LaneVector *const vector;
    s32 i;
    Lane(LaneVector *v, s32 n) : vector(v), i(n) {}
    void operator=(f32 value) const;
    operator f32() const;
};

struct LaneVector {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline void Lane::operator=(f32 value) const { vector->q = simd_Vector_with(vector->q, i, value); }
inline Lane::operator f32() const { return readLane(vector->q, i); }

/* boss_getPlayerPosition with the vector as a record. */
extern "C" LaneVector playerPosition(void) asm("boss_getPlayerPosition");

static inline LaneVector &lanes(u128 &vector) { return (LaneVector &)vector; }

/* The same with an element number that never changes: the compiler stores it at another time. */
struct ConstLane {
    LaneVector *const vector;
    const s32 i;
    ConstLane(LaneVector *v, s32 n) : vector(v), i(n) {}
    void operator=(f32 value) const { vector->q = simd_Vector_with(vector->q, i, value); }
    operator f32() const { return readLane(vector->q, i); }
};

static inline ConstLane elementOf(boss_DebugItemVectorElement *item)
{
    return ConstLane((LaneVector *)item->vector, item->axis);
}

/* matching device: min.s and max.s as statements, so that what they compare is computed in the order of the game. */
static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline VuFloats scaleVector(VuFloats v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }
static inline VuFloats addVectors(VuFloats a, VuFloats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline VuFloats subtractVectors(VuFloats a, VuFloats b) { return __builtin_mips5900_vsub(15, a, b, a); }

/* x*x + y*y + z*z in all four elements. */
static inline VuFloats squaredLength(VuFloats v)
{
    VuFloats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline VuFloats normalizeVector(VuFloats v)
{
    VuFloats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, v);
    return d;
}

/* The point v in the space of a matrix with the rows m. */
static inline VuFloats transformPoint(const VuFloats *m, VuFloats v)
{
    VuFloats sum = __builtin_mips5900_vmulbc(15, m[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m[1], v, 2, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, sum, m[3], v, 8, v);
}

static inline f32 rootOfX(VuFloats v)
{
    f32 x, root;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    /* matching device: .set noreorder keeps the assembler from moving the root behind the return. */
    asm("nop\n\tnop\n\t.set noreorder\n\tsqrt.s %0,%1\n\t.set reorder" : "=f"(root) : "f"(x));
    return root;
}

/* matching device: vector() with the pair x, y first. */
static inline u128 packXyFirst(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The vector with w = 1. */
static inline u128 asPoint(const u128 &v)
{
    u128 copy = v;
    VuWords high;
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(copy));
    high = __builtin_mips5900_prot3w(high);
    high = (VuWords)__builtin_mips5900_pcpyld((VuDoublewords)high, (VuDoublewords)copy);
    return (u128)high;
}

static inline VuFloats pointOf(VuWords v)
{
    VuWords high;
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (VuFloats)__builtin_mips5900_pcpyld((VuDoublewords)high, (VuDoublewords)v);
}

/* The point between a and b: a for part = 0, b for part = 1. */
static inline VuFloats mixPoints(VuWords a, VuWords b, f32 part)
{
    VuFloats from = pointOf(a);
    VuFloats to = pointOf(b);
    VuFloats x = __builtin_mips5900_vmulf(15, from, 1.0f - part, from);
    VuFloats y = __builtin_mips5900_vmulf(15, to, part, to);
    return __builtin_mips5900_vadd(15, x, y, x);
}

static inline VuFloats mixVectors(VuFloats a, VuFloats b, f32 part)
{
    return addVectors(scaleVector(a, 1.0f - part), scaleVector(b, part));
}

/* matching device: a vector from two pairs of numbers. */
static inline VuWords packPair(f32 a, f32 b)
{
    VuWords pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(b), "r"(a));
    return pair;
}

static inline VuFloats joinPairs(VuWords xy, VuWords zw) { return (VuFloats)__builtin_mips5900_ppacw(zw, xy); }

/* matching device: the compiler refuses to cast the result of an inline function directly. */
static inline s128 bitsOf(VuFloats v) { return (s128)v; }

static inline f32 lowFloat(s128 v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline VuFloats addPoints(const VuFloats &a, const VuFloats &b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline DebugPainter *debugPainter()
{
    if (!D_0072C6C8) {
        DbgDraw_construct(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    return &D_0072C6E0;
}

static inline void drawLine(DebugPainter *painter, const VuFloats &from, const VuFloats &fromColor, const VuFloats &to,
                            const VuFloats &toColor)
{
    /* matching device: the end is read first, so that the start is loaded before it. */
    VuFloats end = to;
    VuFloats start = from;
    DbgDraw_addLine(painter, start, fromColor, end, toColor);
}

extern "C" {

/* ---- the parameter pages of an object ---- */

/* The constructor of boss_DebugPages, called directly: new would add code for an exception. */
void constructPages(boss_DebugPages *self) throw() asm("_ZN15boss_DebugPagesC1Ev");

void boss_DebugMenus_construct_base(boss_DebugMenus *self)
{
    self->menus = new boss_DebugPages;
}

void boss_DebugMenus_construct(boss_DebugMenus *self) throw()
{
    boss_DebugPages *pages = (boss_DebugPages *)_Znwj(sizeof(boss_DebugPages));
    constructPages(pages);
    self->menus = pages;
}

void boss_DebugMenus_destruct_base(boss_DebugMenus *self)
{
    delete (boss_DebugPages *)self->menus;
}

void boss_DebugMenus_destruct(boss_DebugMenus *self)
{
    delete (boss_DebugPages *)self->menus;
}

/* Some bosses give up their pages before the object itself is deleted. */
void boss_DebugMenus_release(boss_DebugMenus *self)
{
    delete (boss_DebugPages *)self->menus;
    self->menus = 0;
}

static inline boss_DebugPages *pagesOf(boss_DebugMenus *self) { return (boss_DebugPages *)self->menus; }

void boss_DebugMenus_addBool(boss_DebugMenus *self, Entity *owner, s32 page, const char *text, bool *value)
{
    DebugMenuItems_add(&pagesOf(self)->menu[page], (const DebugMenuItem &)boss_DebugItemBool(owner, text, value));
}

void boss_DebugMenus_addFloat(boss_DebugMenus *self, f32 step, f32 least, f32 greatest, Entity *owner, s32 page,
                              const char *text, f32 *value)
{
    DebugMenuItems_add(&pagesOf(self)->menu[page],
                  (const DebugMenuItem &)boss_DebugItemFloat(owner, text, value, step, least, greatest));
}

void boss_DebugMenus_addVectorElement(boss_DebugMenus *self, Entity *owner, s32 page, const char *text, u128 *vector, s32 axis,
                                      s32 step, s32 least, s32 greatest)
{
    DebugMenuItems_add(&pagesOf(self)->menu[page],
                  (const DebugMenuItem &)boss_DebugItemVectorElement(owner, text, vector, axis, step, least, greatest));
}

void boss_DebugMenus_addInt(boss_DebugMenus *self, Entity *owner, s32 page, const char *text, s32 *value, s32 step, s32 least,
                            s32 greatest)
{
    DebugMenuItems_add(&pagesOf(self)->menu[page],
                  (const DebugMenuItem &)boss_DebugItemInt(owner, text, value, step, least, greatest));
}

void boss_DebugMenus_setTitle(boss_DebugMenus *self, s32 page, const char *title)
{
    pagesOf(self)->title[page] = title;
}

const char *boss_DebugMenus_getTitle(boss_DebugMenus *self, s32 page) throw()
{
    return pagesOf(self)->title[page];
}

s32 boss_DebugMenus_getSize(boss_DebugMenus *self, s32 page) throw()
{
    return pagesOf(self)->menu[page].size();
}

s32 boss_DebugMenus_getCount(boss_DebugMenus *) throw()
{
    return DEBUG_PAGE_COUNT;
}

/* Adds the lines of a page to a menu. The menu clones them once more, and the first clones are never deleted. */
void boss_DebugMenus_copyPage(boss_DebugMenus *self, s32 page, DebugMenu *menu)
{
    for (s32 i = 0; i < pagesOf(self)->menu[page].size(); i++) {
        DebugMenuItem *item = DebugMenuItems_get(&pagesOf(self)->menu[page], i);
        menu->add(*item->clone());
    }
}

/* ---- boss_Puppet: how it is made ---- */

/* A puppet that gets its matrix from the boss. The model has the name of the first motion's file. */
static inline __attribute__((always_inline)) void constructPuppet(boss_Puppet *self, void *owner, const simd::Octaword *key, const boss_Motion *motions,
                                   s32 motionCount)
{
    simd::Octaword name, model;
    simd::Octaword *out = &model;
    /* matching device: one zero in t7 for the lower half of both vectors and the upper half of the direction. */
    register f32 zero asm("t7") = 0.0f;
    s128 xy = m2c_ee_ppacw_bits(zero, zero);
    s128 zw = m2c_ee_ppacw_bits(zero, 1.0f);
    s128 forward = m2c_ee_ppacw(zw, xy);
    name.lo = key->lo;
    name.hi = key->hi;
    Octaword_fromText(out, motions->path);
    s128 origin = m2c_ee_ppacw(xy, xy);
    Puppet_construct_base(self, owner, (u128)origin, (u128)forward, &name, out);
    Matrix_construct(&self->matrix);
    self->motions = motions;
    self->motionCount = motionCount;
    *(const void ***)&self->motionEnd = boss_PuppetListener_vtable;
    self->row = 0;
    boss_Puppet_init(self);
    self->placement = PUPPET_BY_MATRIX;
    self->unknown_176 = false;
}

void boss_Puppet_construct_base(boss_Puppet *self, void *owner, const simd::Octaword *name, const boss_Motion *motions,
                                s32 motionCount)
{
    constructPuppet(self, owner, name, motions, motionCount);
}

void boss_Puppet_construct(boss_Puppet *self, void *owner, const simd::Octaword *name, const boss_Motion *motions,
                           s32 motionCount)
{
    constructPuppet(self, owner, name, motions, motionCount);
}

static inline void constructPuppetAt(boss_Puppet *self, void *owner, u128 position, u128 direction,
                                     const simd::Octaword *name, const boss_Motion *motions, s32 motionCount)
{
    simd::Octaword model;
    Octaword_fromText(&model, motions->path);
    Puppet_construct_base(self, owner, position, direction, name, &model);
    Matrix_construct(&self->matrix);
    self->motions = motions;
    self->motionCount = motionCount;
    *(const void ***)&self->motionEnd = boss_PuppetListener_vtable;
    self->row = 0;
    boss_Puppet_init(self);
    self->unknown_176 = false;
    self->placement = PUPPET_BY_DIRECTION;
}

/* A puppet that stands where position and direction say. */
void boss_Puppet_constructAt_base(boss_Puppet *self, void *owner, u128 position, u128 direction, const simd::Octaword *name,
                                  const boss_Motion *motions, s32 motionCount)
{
    constructPuppetAt(self, owner, position, direction, name, motions, motionCount);
}

void boss_Puppet_constructAt(boss_Puppet *self, void *owner, u128 position, u128 direction, const simd::Octaword *name,
                             const boss_Motion *motions, s32 motionCount)
{
    constructPuppetAt(self, owner, position, direction, name, motions, motionCount);
}

/* The end of all constructors: a unit matrix, and the puppet listens to its own motions. */
void boss_Puppet_init(boss_Puppet *self)
{
    self->phase = PUPPET_SINGLE;
    self->listener = &self->motionEnd;
    UnitMatrix unit = unitMatrix();
    self->matrix.row[0].q = (u128)unit.x;
    self->matrix.row[1].q = (u128)unit.y;
    self->matrix.row[2].q = (u128)unit.z;
    self->matrix.row[3].q = (u128)unit.w;
}

/* ---- boss_Puppet: each frame ---- */

void boss_Puppet_placeModel(boss_Puppet *self)
{
    switch (self->placement) {
    case PUPPET_BY_MATRIX:
        Puppet_preDraw(self);
        Model_setMatrix(self->model, &self->matrix);
        break;
    case PUPPET_BY_DIRECTION:
        Puppet_preDraw(self);
        break;
    }
}

/* Motion 0 with a length counts as none: probably it stands for an animator that plays nothing yet. */
bool boss_Puppet_hasPlayed(boss_Puppet *self, const char *name)
{
    if (self->motionEnd.played) {
        if (name == 0)
            return true;
        void *animator = boss_Puppet_animatorOf(self);
        if ((f32)Animator_getMotionId(animator, 0) != 0.0f || Animator_getLength(animator, 0) == 0.0f) {
            s32 played = self->playedMotion;
            if (boss_Puppet_findMotion(self, name) == played)
                return true;
        }
    }
    return false;
}

/* The name in the table for a motion of the library, or its name in the library if the table does not have it. */
const char *boss_Puppet_nameMotion(boss_Puppet *self, s32 motion)
{
    const char *path = MotionTable_getNameText(getMotionTable(), motion);
    if (strcmp(self->motions[self->row].path, path) == 0)
        return self->motions[self->row].name;
    for (s32 i = 0; i < self->motionCount; i++) {
        if (strcmp(self->motions[i].path, path) == 0)
            return self->motions[i].name;
    }
    return path;
}

/* Advances the motion by one frame: a single one, or the pair with the changes to it and back. After the end of a motion
 * the next one begins, if the table names one. */
void boss_Puppet_update(boss_Puppet *self)
{
    self->motionEnd.played = false;
    if (self->paused)
        return;
    if (self->phase == PUPPET_SINGLE) {
        Puppet_update(self);
    } else {
        void *animator = boss_Puppet_animatorOf(self);
        f32 blend = Animator_getWeight(animator, 2);
        f32 step = game_pictureTime * self->rate;
        switch (self->phase) {
        case PUPPET_SINGLE:
            break;
        case PUPPET_TO_PAIR: {
            s32 ended = Animator_advance(animator, self->looped, 0, step);
            Animator_advance(animator, self->looped, 1, step);
            if (ended)
                self->motionEnd.played = true;
            f32 none = 0.0f;
            Animator_setWeight(animator, 1, self->pairWeight);
            blend -= __builtin_fabsf(self->fadeRate * self->rate);
            if (blend < none) {
                blend = none;
                f32 time0 = Animator_getTime(animator, 0);
                f32 time1 = Animator_getTime(animator, 1);
                /* matching device: lets the first motion be read before the animator is passed. */
                asm("" : "+f"(time1));
                s32 first = Animator_getMotionId(animator, 0);
                Animator_set2Motions(animator, first, Animator_getMotionId(animator, 1), blend);
                Animator_setTime(animator, 0, time0);
                Animator_setTime(animator, 1, time1);
                Animator_setWeight(animator, 1, self->pairWeight);
                self->phase = PUPPET_PAIR;
            }
            Animator_setWeight(animator, 2, blend);
            break;
        }
        case PUPPET_PAIR: {
            Animator_setWeight(animator, 2, 0.0f);
            s32 ended = Animator_advance(animator, self->looped, 1, step);
            Animator_advance(animator, self->looped, 0, step);
            if (ended)
                self->motionEnd.played = true;
            Animator_setWeight(animator, 1, self->pairWeight);
            break;
        }
        case PUPPET_FROM_PAIR:
            if (Animator_advance(animator, self->looped, 2, step))
                self->motionEnd.played = true;
            Animator_setWeight(animator, 1, self->pairWeight);
            blend += __builtin_fabsf(self->fadeRate * self->rate);
            Animator_setWeight(animator, 2, blend);
            if (blend > 1.0f) {
                s32 motion = Animator_getMotionId(animator, 2);
                f32 time = Animator_getTime(animator, 2);
                Animator_setMotion(animator, motion);
                Animator_setFirstTime(animator, time);
                self->phase = PUPPET_SINGLE;
                self->slots[1].motion = self->slots[0].motion = motion;
                self->slots[1].time = self->slots[0].time = time;
            }
            break;
        }
    }
    if (self->motionEnd.played) {
        self->playedMotion = Animator_getMotionId(boss_Puppet_animatorOf(self), 0);
        const char *next = boss_Puppet_getNextMotion(self, self->row);
        if (next) {
            if (strcmp(next, "") == 0)
                boss_Puppet_playRow(self, (self->row + 1) % self->motionCount);
            else
                boss_Puppet_play(self, next);
        }
    }
}

/* ---- boss_Puppet: the table of motions ---- */

/* The number of a motion in the library, or -1 if the table does not have the name. */
s32 boss_Puppet_findMotion(boss_Puppet *self, const char *name) throw()
{
    for (s32 i = 0; i < self->motionCount; i++) {
        if (strcmp(self->motions[i].name, name) == 0) {
            void *library = getMotionTable();
            simd::Octaword path;
            Octaword_fromText(&path, self->motions[i].path);
            return MotionTable_find(library, &path);
        }
    }
    return -1;
}

const char *boss_Puppet_findMotionPath(boss_Puppet *self, const char *name)
{
    for (s32 i = 0; i < self->motionCount; ++i) {
        if (!strcmp(self->motions[i].name, name))
            return self->motions[i].path;
    }
    return "";
}

/* The row of a motion, or -1. */
s32 boss_Puppet_findRow(boss_Puppet *self, const char *name)
{
    for (s32 i = 0; i < self->motionCount; ++i) {
        if (!strcmp(self->motions[i].name, name))
            return i;
    }
    return -1;
}

const char *boss_Puppet_findNextMotion(boss_Puppet *self, const char *name)
{
    for (s32 i = 0; i < self->motionCount; ++i) {
        if (!strcmp(self->motions[i].name, name))
            return self->motions[i].next;
    }
    return "";
}

/* Looks the motion of a row up in the library. Nothing uses the number that it finds. */
void boss_Puppet_lookUpMotion(boss_Puppet *self, s32 row)
{
    void *library = getMotionTable();
    simd::Octaword path;
    Octaword_fromText(&path, self->motions[row].path);
    MotionTable_find(library, &path);
}

const char *boss_Puppet_getMotionPath(boss_Puppet *self, s32 row)
{
    return self->motions[row].path;
}

const char *boss_Puppet_getNextMotion(boss_Puppet *self, s32 row)
{
    return self->motions[row].next;
}

const char *boss_Puppet_getMotionName(boss_Puppet *self, s32 row)
{
    return self->motions[row].name;
}

/* ---- boss_Puppet: playing ---- */

void boss_Puppet_play(boss_Puppet *self, const char *name)
{
    boss_Puppet_playRow(self, boss_Puppet_findRow(self, name));
}

void boss_Puppet_playRow(boss_Puppet *self, s32 row)
{
    simd::Octaword path;
    self->row = row;
    Octaword_fromText(&path, boss_Puppet_getMotionPath(self, row));
    Puppet_setMotion(self, &path, 1, 0, 0.0f);
    const boss_Motion *motions = self->motions;
    u32 offset = (u32)self->row << 4;
    /* matching device: computes the offset of the row before phase is cleared. */
    asm volatile("" : : "r"(offset));
    self->phase = PUPPET_SINGLE;
    self->looped = ((const boss_Motion *)(offset + (u32)motions))->looped;
}

/* Turns from a single motion over to a pair within the time of fadeRate, or changes the pair at once if one plays already. */
void boss_Puppet_playPair(boss_Puppet *self, const char *firstName, const char *secondName)
{
    s32 first = boss_Puppet_findMotion(self, firstName);
    s32 second = boss_Puppet_findMotion(self, secondName);
    void *animator = boss_Puppet_animatorOf(self);
    /* matching device: puts the name for the search of the row into a1 on both ways. */
    register const char *name asm("a1");
    s32 phase;

    if (!self->phase) {
        f32 time = Animator_getTime(animator, 0);
        Animator_set3Motions(animator, first, second, Animator_getMotionId(animator, 0));
        Animator_setTime(animator, 2, time);
        Animator_setWeight(animator, 2, 1.0f);
        name = firstName;
        phase = PUPPET_TO_PAIR;
    } else {
        f32 weight = Animator_getWeight(animator, 1);
        Animator_set2Motions(animator, first, second, 0.0f);
        Animator_setWeight(animator, 1, weight);
        name = firstName;
        phase = PUPPET_PAIR;
    }
    self->phase = phase;
    s32 row = boss_Puppet_findRow(self, name);
    self->row = row;
    self->looped = self->motions[row].looped;
}

/* From a pair over to a single motion within fadeSeconds. Without a pair it just begins the motion. */
void boss_Puppet_fadeTo(boss_Puppet *self, const char *name)
{
    if (self->phase == PUPPET_SINGLE) {
        boss_Puppet_play(self, name);
        return;
    }
    s32 motion = boss_Puppet_findMotion(self, name);
    void *animator = boss_Puppet_animatorOf(self);
    s32 first = Animator_getMotionId(animator, 0);
    s32 second = Animator_getMotionId(animator, 1);
    f32 firstTime = Animator_getTime(animator, 0);
    f32 secondTime = Animator_getTime(animator, 1);
    f32 weight = Animator_getWeight(animator, 1);
    Animator_set3Motions(animator, first, second, motion);
    Animator_setTime(animator, 0, firstTime);
    Animator_setTime(animator, 1, secondTime);
    Animator_setTime(animator, 2, 0.0f);
    Animator_setWeight(animator, 1, weight);
    Animator_setWeight(animator, 2, 0.0f);
    self->phase = PUPPET_FROM_PAIR;
    self->fadeRate = 1.0f / (game_pictureRate * self->fadeSeconds);
    s32 row = boss_Puppet_findRow(self, name);
    self->row = row;
    self->looped = self->motions[row].looped;
}

/* ---- boss_Puppet: nodes and slots ---- */

s32 boss_Puppet_findNode(boss_Puppet *self, const char *node)
{
    simd::Octaword name;
    void *animator = boss_Puppet_animatorOf(self);
    Octaword_fromText(&name, node);
    return Animator_lookUpNode(animator, &name, 0);
}

}

/* The place of the puppet, with the rows in the order in which the game copies them. */
struct PlaceMatrix {
    VuWords x, y, z;
    u128 w;
    PlaceMatrix() {}
    /* matching device: the last row is read first. */
    PlaceMatrix(const PlaceMatrix &m) { w = m.w; x = m.x; y = m.y; z = m.z; }
};

static inline PlaceMatrix placeMatrix(u128 position)
{
    PlaceMatrix m;
    Matrix_construct(&m);
    /* matching device: w is filled in two steps between the steps that build the other rows. */
    VuFloats w;
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuWords unitW = (VuWords)vuUnitW;
    w = __builtin_mips5900_vmove(7, (VuFloats)position, w);
    VuWords turned = __builtin_mips5900_prot3w(unitW);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords high = __builtin_mips5900_pcpyud(zero, (VuDoublewords)turned);
    VuDoublewords y = __builtin_mips5900_pcpyud(high, zero);
    m.y = (VuWords)y;
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    m.w = (u128)w;
    m.x = x;
    VuWords z = __builtin_mips5900_prot3w(x);
    m.z = z;
    return PlaceMatrix(m);
}

/* The vector with another y or w. */
static inline u128 withY(u128 v, f32 y)
{
    VuWords low;
    /* matching device: replaces y and keeps the other three words. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((VuDoublewords)v, (VuDoublewords)v), (VuDoublewords)low);
}

static inline VuWords withW(VuWords v, f32 w)
{
    VuWords high;
    /* matching device: the upper pair from z and the low word of w. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (VuWords)__builtin_mips5900_pcpyld((VuDoublewords)high, (VuDoublewords)v);
}

extern "C" {

/* The matrix of the model in the world: the one that the boss gave it, or one from position, direction and scale. */
WorldMatrix boss_Puppet_getMatrix(const boss_Puppet *self)
{
    switch (self->placement) {
    case PUPPET_BY_MATRIX:
        return self->matrix;
    case PUPPET_BY_DIRECTION: {
        /* matching device: both the packed and the float view of each vector stay in use. */
        u128 direction = self->direction;
        VuFloats forward = (VuFloats)direction;
        u128 upward = withY(0, 1.0f);
        VuFloats up = (VuFloats)upward;
        VuFloats side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(up, forward), forward, up);
        VuWords sideRow = withW((VuWords)side, 0.0f);
        VuWords forwardRow = withW((VuWords)direction, 0.0f);
        WorldMatrix axes = makeRows((u128)sideRow, upward, (u128)forwardRow, (u128)vuUnitW);
        return multiplyMatrices(multiplyMatrices(placeMatrix(self->position), axes), scaleMatrix(self->scale));
    }
    default:
        return unsetMatrix();
    }
}

/* A node in the world. */
WorldMatrix boss_Puppet_getNodeMatrix(boss_Puppet *self, const char *node)
{
    return boss_getPointMatrix(self->model, node);
}

/* These two only call the two behind them. */
WorldMatrix boss_Puppet_getNodeInModel(boss_Puppet *self, const char *node)
{
    return boss_Puppet_copyNodeInModel(self, node);
}

WorldMatrix boss_Puppet_getNodeInModelAt(boss_Puppet *self, s32 node)
{
    return boss_Puppet_copyNodeInModelAt(self, node);
}

WorldMatrix boss_Puppet_copyNodeInModel(boss_Puppet *self, const char *node)
{
    return boss_Puppet_copyNodeInModelAt(self, boss_Puppet_findNode(self, node));
}

WorldMatrix boss_Puppet_copyNodeInModelAt(boss_Puppet *self, s32 node)
{
    return Animator_getModelMtxArray(boss_Puppet_animatorOf(self))[node];
}

WorldMatrix boss_Puppet_copyMarkPlaceAt(boss_Puppet *self, s32 node);

/* Another matrix of a node, read from the data at 0x108 of the model; nothing calls these two. */
WorldMatrix boss_Puppet_copyMarkPlace(boss_Puppet *self, const char *node)
{
    return boss_Puppet_copyMarkPlaceAt(self, boss_Puppet_findNode(self, node));
}

/* Copies the matrix of a mark of the model by index, relative to its joint, not to the model or the world; only the
 * variant by name uses it. */
WorldMatrix boss_Puppet_copyMarkPlaceAt(boss_Puppet *self, s32 node)
{
    WorldMatrix matrix;
    Matrix_construct(&matrix);
    matrix = *LocatorSet_getLocal(Model_getMarks(self->model), node);
    return matrix;
}

const char *boss_Puppet_getCurrentMotion(boss_Puppet *self)
{
    return self->motions[self->row].name;
}

const char *boss_Puppet_getRowName(boss_Puppet *self, s32 row) throw()
{
    return self->motions[row].name;
}

f32 boss_Puppet_getTime(boss_Puppet *self, s32 slot)
{
    return Animator_getTime(boss_Puppet_animatorOf(self), slot);
}

/* boss_Puppet_setTime stands here in the game: src/game/bosses/camera/ */

f32 boss_Puppet_getLength(boss_Puppet *self, s32 slot)
{
    return Animator_getLength(boss_Puppet_animatorOf(self), slot);
}

s32 boss_Puppet_getMotion(boss_Puppet *self, s32 slot)
{
    return Animator_getMotionId(boss_Puppet_animatorOf(self), slot);
}

const char *boss_Puppet_getMotionText(boss_Puppet *self, s32 slot)
{
    s32 motion = Animator_getMotionId(boss_Puppet_animatorOf(self), slot);
    return MotionTable_getNameText(getMotionTable(), motion);
}

f32 boss_Puppet_getWeight(boss_Puppet *self, s32 slot)
{
    return Animator_getWeight(boss_Puppet_animatorOf(self), slot);
}

void *boss_Puppet_getAnimator(boss_Puppet *self)
{
    return boss_Puppet_animatorOf(self);
}

SceneryModel *boss_Puppet_getModel(boss_Puppet *self)
{
    return self->model;
}

/* ---- the control camera ---- */

void boss_ControlCamera_setEye(u128 position)
{
    boss_controlCamera->now[0] = position;
}

void boss_ControlCamera_setTarget(u128 target)
{
    boss_controlCamera->now[1] = target;
}

void boss_ControlCamera_setViewAngle(f32 degrees)
{
    boss_controlCamera->viewAngle = degrees;
}

void boss_ControlCamera_moveEye(u128 position, f32 seconds)
{
    boss_controlCamera->goal[0] = position;
    boss_controlCamera->seconds[0] = seconds;
}

void boss_ControlCamera_moveTarget(u128 target, f32 seconds)
{
    boss_controlCamera->goal[1] = target;
    boss_controlCamera->seconds[1] = seconds;
}

/* Puts the target at this distance from the camera, in the same direction as before. */
void boss_ControlCamera_setDistance(f32 distance)
{
    boss_ControlCamera *camera = boss_controlCamera;
    /* matching device: these registers of the vector unit hold the direction, the camera and the length. */
    register VuFloats direction asm("vf1") = (VuFloats &)camera->now[1];
    register VuFloats sum asm("vf2") = (VuFloats &)camera->now[0];
    register VuFloats length asm("vf4");
    direction = __builtin_mips5900_vsub(15, direction, sum, direction);
    length = __builtin_mips5900_vmul(15, direction, direction, length);
    length = __builtin_mips5900_vaddbc(11, length, length, 2, length);
    length = __builtin_mips5900_vaddbc(15, length, length, 4, length);
    /* matching device: 1 / length and the product with it as one statement. */
    asm("vrsqrt Q,$vf0w,%1x\n\tvwaitq\n\tvmulq.xyzw %0,%2,Q" : "=j"(length) : "j"(length), "j"(direction));
    direction = __builtin_mips5900_vmulf(15, length, distance, direction);
    asm("vadd.xyzw %0,%1,%2" : "=j"(sum) : "j"(sum), "j"(direction));
    (VuFloats &)camera->now[1] = sum;
}

f32 boss_ControlCamera_getDistance(void)
{
    boss_ControlCamera *camera = boss_controlCamera;
    VuFloats d;
    d = __builtin_mips5900_vsub(15, (VuFloats)camera->now[1], (VuFloats)camera->now[0], d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return rootOfX(d);
}

u128 boss_ControlCamera_getEye(void)
{
    return boss_controlCamera->now[0];
}

u128 boss_ControlCamera_getTarget(void)
{
    return boss_controlCamera->now[1];
}

WorldMatrix boss_identityMatrix(void)
{
    return identityMatrix();
}

/* An empty function with room for a matrix. */
void boss_camera_doNothing(void)
{
    u8 unused[0x40];
}

/* Shows where the control camera is, or its target if it is the current one; and for each of its two points on the way the
 * goal, a line to it and the seconds left. */
void boss_ControlCamera_draw(void)
{
    char text[256];
    DebugPainter *painter = debugPainter();
    Camera *current = cameras_getCurrent();
    if (current != boss_controlCamera) {
        DbgDraw_addMarker(painter, (VuFloats)boss_controlCamera->now[0], D_00649200, 1.0f);
        DbgDraw_addMarker(painter, (VuFloats)boss_controlCamera->now[1], D_00649220, 1.0f);
    } else {
        DbgDraw_addMarker(painter, (VuFloats)((boss_ControlCamera *)current)->now[1], D_00649240, 0.5f);
    }
    if (boss_controlCamera->seconds[0] > 0.2f) {
        DbgDraw_addMarker(painter, (VuFloats)boss_controlCamera->goal[0], D_006492B0, 1.0f);
        drawLine(painter, (VuFloats &)boss_controlCamera->now[0], D_00649200, (VuFloats &)boss_controlCamera->goal[0], D_006492B0);
        sprintf(text, "%2.2f\n", boss_controlCamera->seconds[0]);
        DbgDraw_addTextWithDepth(painter, addPoints((VuFloats &)boss_controlCamera->goal[0], (VuFloats)packXyFirst(0.0f, 2.0f, 0.0f, 0.0f)), text, -1);
    }
    if (boss_controlCamera->seconds[1] > 0.2f) {
        DbgDraw_addMarker(painter, (VuFloats)boss_controlCamera->goal[1], D_006492C0, 1.0f);
        drawLine(painter, (VuFloats &)boss_controlCamera->now[1], D_00649220, (VuFloats &)boss_controlCamera->goal[1], D_006492E0);
        sprintf(text, "%2.2f\n", boss_controlCamera->seconds[1]);
        DbgDraw_addTextWithDepth(painter, addPoints((VuFloats &)boss_controlCamera->goal[1], (VuFloats)packXyFirst(0.0f, 2.0f, 0.0f, 0.0f)), text, -1);
    }
}

/* ---- tables ---- */

u128 boss_readCameraPoint(const char *name, const char *suffix) throw()
{
    char row[0x20];
    void *table = configPool_findTable("boss_camera_tbl.exdb", Exdbboss_float_tbl_getTypeName());
    strcpy(row, name);
    strcat(row, suffix);
    return boss_FloatTable_getVectorByName(table, row);
}

/* Reads the settings of the camera of the player from boss_situetion_camera.exdb and hands them over. */
void boss_FightCamera_load(void)
{
    FloatTableRow *row = Exdbboss_float_tbl_getRow(configPool_findTable("boss_situetion_camera.exdb", Exdbboss_float_tbl_getTypeName()), 0);
    boss_fightCameraSettings.distance = row->value[0];
    boss_fightCameraSettings.eyeHeight = row->value[1];
    boss_fightCameraSettings.targetHeight = row->value[2];
    boss_fightCameraSettings.distanceFactor = row->value[3];
    boss_fightCameraSettings.targetForward = row->value[4];
    boss_fightCameraSettings.targetSide = row->value[5];
    boss_fightCameraSettings.eyeSide = row->value[6];
    boss_fightCameraSettings.eyeForward = row->value[7];
    boss_FightCamera_apply();
    /* matching device: keeps the last call from becoming a jump. */
    asm("");
}

boss_FightCameraSettings *boss_FightCamera_getSettings(void) throw()
{
    return &boss_fightCameraSettings;
}

void boss_FightCameraSettings_construct_base(boss_FightCameraSettings *self)
{
    self->distance = 55.0f;
    self->distanceFactor = 2.0f;
    self->targetHeight = 16.0f;
    self->targetForward = 1.0f;
    self->targetSide = 0.15f;
    self->eyeHeight = 27.0f;
    self->eyeSide = 0.2f;
    self->eyeForward = 0.3f;
}

void boss_FightCameraSettings_construct(boss_FightCameraSettings *self)
{
    self->distance = 55.0f;
    self->distanceFactor = 2.0f;
    self->targetHeight = 16.0f;
    self->targetForward = 1.0f;
    self->targetSide = 0.15f;
    self->eyeHeight = 27.0f;
    self->eyeSide = 0.2f;
    self->eyeForward = 0.3f;
}

/* Gives the camera of the player an object that writes the settings into it. */
void boss_FightCamera_apply(void)
{
    if (boss_fightCameraSetupMade == 0) {
        boss_fightCameraSetup.name = D_006BA480;
        boss_fightCameraSetup.priority = 150;
        boss_fightCameraSetup.table = boss_FightCameraSetup_vtable;
        boss_fightCameraSetupMade = 1;
    }
    Camera_addRequest(playerCamera_find(), &boss_fightCameraSetup);
}

/* ---- the cameras of each fight ---- */

static inline void addBattleCamera(const char *name, s32 rule)
{
    boss_BattleCamera *camera = (boss_BattleCamera *)_Znwj(0x110);
    boss_BattleCamera_construct(camera, name, rule);
    cameras_add(camera);
}

/* The camera of the white and the yellow boss. */
static inline void addUsualCamera()
{
    boss_BattleCamera *camera = (boss_BattleCamera *)_Znwj(0x110);
    boss_BattleCamera_construct(camera, "battle", BATTLE_CAMERA_Z);
    cameras_add(camera);
}

static inline void addControlCamera()
{
    boss_ControlCamera *camera = (boss_ControlCamera *)_Znwj(0xF0);
    boss_ControlCamera_construct(camera);
    cameras_add(camera);
}

/* name is memory for the 32 bytes of a name, which one function uses for all its cameras. */
static inline void constructCamera(Camera *camera, simd::Octaword &name, const char *text)
{
    Octaword_fromText(&name, text);
    Camera_construct_base(camera, &name);
}

static inline void setTable(Camera *camera, const void **table) { *(const void ***)camera = table; }

static inline void addFixedCamera(simd::Octaword &name, const char *text, bool keepsText = false)
{
    Camera *camera = (Camera *)_Znwj(0xA0);
    constructCamera(camera, name, text);
    if (keepsText)
        /* matching device: keeps the text in a register of its own. */
        asm("" : "+r"(text));
    setTable(camera, boss_FixedCamera_vtable);
    u128 position = boss_readCameraPoint(text, "_cam");
    u128 target = boss_readCameraPoint(text, "_ref");
    camera->position = position;
    camera->target = target;
    cameras_add(camera);
}

void boss_createCamerasWhite(void)
{
    addUsualCamera();
}

void boss_createCamerasBlue(void)
{
    simd::Octaword name;
    boss_FightCamera_load();
    boss_DuelCamera *duel = (boss_DuelCamera *)_Znwj(0xA0);
    constructCamera(duel, name, "Duel");
    setTable(duel, boss_DuelCamera_vtable);
    duel->position = vector(0.0f, 20.0f, 0.0f, 0.0f);
    duel->target = simd_Vector_make(0.0f, 0.0f, 850.0f, 0.0f);
    duel->unknown_94 = 0.0f;
    cameras_add(duel);
    addControlCamera();
    addFixedCamera(name, "returnFix");
}

void boss_createCamerasYellow(void)
{
    simd::Octaword name;
    boss_JanetCamera *janet = (boss_JanetCamera *)_Znwj(0x210);
    constructCamera(janet, name, "Janet");
    setTable(janet, boss_JanetCamera_vtable);
    u128 a = simd_Vector_make(230.0f, 100.0f, 0.0f, 0.0f);
    u128 b = simd_Vector_make(120.0f, 100.0f, 0.0f, 0.0f);
    u128 c = simd_Vector_make(60.0f, 100.0f, 0.0f, 0.0f);
    Matrix_construct(&janet->positionCurve);
    Matrix_construct(&janet->positionCurve.basis[4]);
    Curve_setThreePoints(&janet->positionCurve, a, b, c, 1);
    u128 d = simd_Vector_make(180.0f, 80.0f, 0.0f, 0.0f);
    u128 e = simd_Vector_make(70.0f, 80.0f, 0.0f, 0.0f);
    u128 f = simd_Vector_make(-30.0f, 80.0f, 0.0f, 0.0f);
    Curve_construct(&janet->targetCurve, d, e, f, 1);
    janet->position = simd_Vector_make(240.0f, 90.0f, 0.0f, 0.0f);
    janet->target = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    janet->time = 0.0f;
    cameras_add(janet);

    Camera *mix = (Camera *)_Znwj(0xA0);
    constructCamera(mix, name, "Janet3");
    setTable(mix, boss_JanetMixCamera_vtable);
    boss_janetMixCamera = mix;
    cameras_add(mix);
    addFixedCamera(name, "Janet2");
    addControlCamera();
    addUsualCamera();
    addUsualCamera();
    boss_FightCamera_load();
    boss_FightCamera_apply();
    /* matching device: keeps the last call from becoming a jump. */
    asm("");
}

void boss_createCamerasPink(void)
{
    simd::Octaword name;
    Camera *camera = (Camera *)_Znwj(0xA0);
    constructCamera(camera, name, "Fix");
    setTable(camera, boss_FixedCamera_vtable);
    u128 position = boss_readCameraPoint("Fix", "_cam");
    u128 target = boss_readCameraPoint("Fix", "_ref");
    camera->position = position;
    camera->target = target;
    cameras_add(camera);

    boss_PinkBattleCamera *nearCamera = (boss_PinkBattleCamera *)_Znwj(sizeof(boss_PinkBattleCamera));
    boss_BattleCamera_construct_base(nearCamera, "near", BATTLE_CAMERA_Z);
    setTable(nearCamera, boss_PinkBattleCamera_vtable);
    nearCamera->unknown_120 = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    nearCamera->playerAtStart = boss_getPlayerPosition();
    cameras_add(nearCamera);

    boss_PinkBattleCamera *farCamera = (boss_PinkBattleCamera *)_Znwj(sizeof(boss_PinkBattleCamera));
    boss_BattleCamera_construct_base(farCamera, "far", BATTLE_CAMERA_Z);
    setTable(farCamera, boss_PinkBattleCamera_vtable);
    farCamera->unknown_120 = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    farCamera->playerAtStart = boss_getPlayerPosition();
    cameras_add(farCamera);

    addControlCamera();
}

void boss_createCamerasRed(void)
{
    simd::Octaword name;
    boss_RedCamera *red = (boss_RedCamera *)_Znwj(0xD0);
    constructCamera(red, name, "RedCamera");
    setTable(red, boss_RedCamera_vtable);
    red->focus = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    red->direction = simd_Vector_make(0.0f, 0.0f, -1.0f, 0.0f);
    cameras_add(red);

    addControlCamera();

    addFixedCamera(name, "FixCamera");

    boss_BattleCamera3 *third = (boss_BattleCamera3 *)_Znwj(0xA0);
    constructCamera(third, name, "BattleCamera3");
    setTable(third, boss_BattleCamera3_vtable);
    third->shakeTime = third->shake = 0.0f;
    cameras_add(third);

    addBattleCamera("BattleCamera2", BATTLE_CAMERA_X);

    boss_RedStillCamera *still = (boss_RedStillCamera *)_Znwj(0xC0);
    constructCamera(still, name, "RedCamera");
    setTable(still, boss_RedStillCamera_vtable);
    still->unknown_B0 = still->unknown_A0 = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    cameras_add(still);
}

void boss_createCamerasGoliac(void)
{
    simd::Octaword name;
    boss_ControlCamera *control = (boss_ControlCamera *)_Znwj(0xF0);
    boss_ControlCamera_construct(control);

    boss_LaneCamera *first = (boss_LaneCamera *)_Znwj(0xE0);
    constructCamera(first, name, "LaneCamera1");
    setTable(first, boss_LaneCamera_vtable);
    boss_Motion_construct(&first->path, "sp1_a_cam1_mot_o");
    first->startX = 200.0f;
    first->endX = -200.0f;
    first->seconds = 1.0f;
    first->node = boss_Motion_findTrack(&first->path, "sp1_a_cam1");
    cameras_add(first);

    boss_LaneCamera *second = (boss_LaneCamera *)_Znwj(0xE0);
    constructCamera(second, name, "LaneCamera2");
    setTable(second, boss_LaneCamera_vtable);
    boss_Motion_construct(&second->path, "sp1_a_cam1_mot_o");
    second->startX = 200.0f;
    second->endX = -400.0f;
    second->seconds = 1.5f;
    second->node = boss_Motion_findTrack(&second->path, "sp1_a_cam1");
    cameras_add(second);

    addFixedCamera(name, "FixCamera");
    cameras_add(control);
}

void boss_createCamerasGoliac2(void)
{
    simd::Octaword name;
    addControlCamera();
    addFixedCamera(name, "WeakL");
    addFixedCamera(name, "WeakR");
}

/* The second fight (stage specter2) has one camera more. */
void boss_createCamerasSpecter(void)
{
    simd::Octaword name;
    addFixedCamera(name, "DemoFixCamera");
    addFixedCamera(name, "AttackFixCamera");
    addFixedCamera(name, "AttackFixCamera2");
    addBattleCamera("BattleCamera", BATTLE_CAMERA_Z);
    addControlCamera();

    boss_TripleAttackCamera *triple = (boss_TripleAttackCamera *)_Znwj(0xC0);
    constructCamera(triple, name, "triAttack");
    setTable(triple, boss_TripleAttackCamera_vtable);
    triple->fromPlayer = boss_readCameraPoint("triAttack", "_cam");
    triple->targetFromPlayer = boss_readCameraPoint("triAttack", "_ref");
    cameras_add(triple);

    const StageName *stage = stage_getAreaName();
    VuWords low = D_006BA5D0.low;
    VuWords high = D_006BA5D0.high;
    VuWords mask;
    /* matching device: the comparison of the stage with "specter2", of which only the bytes with text count. The order of the
     * loads and stores is that of the game. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(low));
    asm("sq %1,%0" : "=m"(name.lo) : "r"(low), "r"(mask));
    asm("" : "+r"(high) : "m"(name.lo));
    name.hi = (u128)high;
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask), "m"(name.hi));
    VuWords data;
    asm("lq %0,%1" : "=r"(data) : "m"(stage->low), "r"(mask));
    data = (VuWords)__builtin_mips5900_pand((VuDoublewords)data, (VuDoublewords)mask);
    VuWords equal = __builtin_mips5900_pceqw(data, low);
    s32 same;
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equal));
    s32 found = 0;
    if (same)
        found = simd_matchesPattern(stage->high, high) != 0;
    if ((u8)found) {
        simd::Octaword last;
        addFixedCamera(last, "sp2StartFix", true);
    }
}

/* The camera that shows the antenna. The fight begins with it. */
void boss_createCameraAntenna(void)
{
    simd::Octaword name;
    Camera *camera = (Camera *)_Znwj(0xA0);
    constructCamera(camera, name, "antenna");
    setTable(camera, boss_FixedCamera_vtable);
    u128 position = boss_readCameraPoint("antenna", "_cam");
    u128 target = boss_readCameraPoint("antenna", "_ref");
    camera->position = position;
    camera->target = target;
    cameras_add(camera);
    boss_switchCamera("antenna", 0.0f);
    /* matching device: keeps the last call from becoming a jump. */
    asm("");
}

void boss_FightCamera_staticInit(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0)
        boss_FightCameraSettings_construct(&boss_fightCameraSettings);
}

/* Writes the settings into the camera of the player. */
void boss_FightCameraSetup_apply(void *, SituationCameraFields *camera)
{
    boss_FightCameraSettings *settings = boss_FightCamera_getSettings();
    f32 a, b;
    camera->distance = settings->distance;
    camera->distanceFactor = settings->distanceFactor;
    camera->targetHeight = settings->targetHeight;
    camera->eyeHeight = settings->eyeHeight;
    a = settings->targetSide;
    b = settings->targetForward;
    camera->targetSide = a;
    camera->targetForward = b;
    b = settings->eyeForward;
    a = settings->eyeSide;
    camera->eyeForward = b;
    camera->eyeSide = a;
}

void boss_FightCamera_globalInit(void)
{
    boss_FightCamera_staticInit(1, 0xFFFF);
}

/* ---- inline functions: the lines of the parameter pages ---- */

void boss_DebugItemBool_delete(boss_DebugItemBool *self)
{
    self->boss_DebugItemBool::~boss_DebugItemBool();
    _ZdlPv(self);
}

void boss_DebugItemBool_destruct(boss_DebugItemBool *self)
{
    self->boss_DebugItemBool::~boss_DebugItemBool();
}

DebugMenuPlainItem *boss_DebugItemBool_clone(const boss_DebugItemBool *self)
{
    return new boss_DebugItemBool(self->owner, self->label, self->value);
}

const char *boss_DebugItemBool_getValue(boss_DebugItemBool *self, char *buffer)
{
    if (!EntityHandle_isValid(&self->owner))
        return "無効";
    strcpy(buffer, *self->value ? "true" : "false");
    return buffer;
}

void boss_DebugItemBool_decrease(boss_DebugItemBool *self)
{
    if (EntityHandle_isValid(&self->owner))
        *self->value = false;
}

void boss_DebugItemBool_increase(boss_DebugItemBool *self)
{
    if (EntityHandle_isValid(&self->owner))
        *self->value = true;
}

void boss_DebugItemInt_delete(boss_DebugItemInt *self)
{
    self->boss_DebugItemInt::~boss_DebugItemInt();
    _ZdlPv(self);
}

void boss_DebugItemInt_destruct(boss_DebugItemInt *self)
{
    self->boss_DebugItemInt::~boss_DebugItemInt();
}

DebugMenuPlainItem *boss_DebugItemInt_clone(const boss_DebugItemInt *self)
{
    return new boss_DebugItemInt(self->owner, self->label, self->value, self->step, self->least, self->greatest);
}

const char *boss_DebugItemInt_getValue(boss_DebugItemInt *self, char *buffer)
{
    if (!EntityHandle_isValid(&self->owner))
        return "無効";
    sprintf(buffer, "%d", *self->value);
    return buffer;
}

void boss_DebugItemInt_decrease(boss_DebugItemInt *self)
{
    if (EntityHandle_isValid(&self->owner)) {
        s32 *value = self->value;
        *value -= self->step;
        if (*value < self->least)
            *value = self->least;
    }
}

void boss_DebugItemInt_increase(boss_DebugItemInt *self)
{
    if (EntityHandle_isValid(&self->owner)) {
        s32 *value = self->value;
        *value += self->step;
        if (self->greatest < *value)
            *value = self->greatest;
    }
}

void boss_DebugItemFloat_delete(boss_DebugItemFloat *self)
{
    self->boss_DebugItemFloat::~boss_DebugItemFloat();
    _ZdlPv(self);
}

void boss_DebugItemFloat_destruct(boss_DebugItemFloat *self)
{
    self->boss_DebugItemFloat::~boss_DebugItemFloat();
}

DebugMenuPlainItem *boss_DebugItemFloat_clone(const boss_DebugItemFloat *self)
{
    return new boss_DebugItemFloat(self->owner, self->label, self->value, self->step, self->least, self->greatest);
}

const char *boss_DebugItemFloat_getValue(boss_DebugItemFloat *self, char *buffer)
{
    if (!EntityHandle_isValid(&self->owner))
        return "無効";
    sprintf(buffer, "%4.3f", *self->value);
    return buffer;
}

void boss_DebugItemFloat_decrease(boss_DebugItemFloat *self)
{
    if (EntityHandle_isValid(&self->owner)) {
        f32 *value = self->value;
        *value -= self->step;
        if (*value < self->least)
            *value = self->least;
    }
}

void boss_DebugItemFloat_increase(boss_DebugItemFloat *self)
{
    if (EntityHandle_isValid(&self->owner)) {
        f32 *value = self->value;
        *value += self->step;
        if (self->greatest < *value)
            *value = self->greatest;
    }
}

void boss_DebugItemVectorElement_delete(boss_DebugItemVectorElement *self)
{
    self->boss_DebugItemVectorElement::~boss_DebugItemVectorElement();
    _ZdlPv(self);
}

void boss_DebugItemVectorElement_destruct(boss_DebugItemVectorElement *self)
{
    self->boss_DebugItemVectorElement::~boss_DebugItemVectorElement();
}

DebugMenuPlainItem *boss_DebugItemVectorElement_clone(const boss_DebugItemVectorElement *self)
{
    return new boss_DebugItemVectorElement(self->owner, self->label, self->vector, self->axis, self->step, self->least,
                                           self->greatest);
}

const char *boss_DebugItemVectorElement_getValue(boss_DebugItemVectorElement *self, char *buffer)
{
    if (!EntityHandle_isValid(&self->owner))
        return "無効";
    ConstLane element((LaneVector *)self->vector, self->axis);
    sprintf(buffer, "%4.3f", (f32)element);
    return buffer;
}

void boss_DebugItemVectorElement_decrease(boss_DebugItemVectorElement *self)
{
    if (EntityHandle_isValid(&self->owner)) {
        elementOf(self) = (f32)elementOf(self) - self->step;
        if (elementOf(self) < self->least)
            elementOf(self) = self->least;
    }
}

void boss_DebugItemVectorElement_increase(boss_DebugItemVectorElement *self)
{
    if (EntityHandle_isValid(&self->owner)) {
        elementOf(self) = (f32)elementOf(self) + self->step;
        if (elementOf(self) > self->greatest)
            elementOf(self) = self->greatest;
    }
}
}

/* Eight empty menus. */
boss_DebugPages::boss_DebugPages() throw()
{
    for (s32 i = 0; i < DEBUG_PAGE_COUNT; i++)
        title[i] = boss_debugNoTitle;
}

extern "C" {

/* ---- inline functions: matrices, and the listener of a puppet ---- */

/* The loop is what is left of the constructors of four rows. */
void Matrix_setRows(WorldMatrix *self, u128 x, u128 y, u128 z, u128 w)
{
    s32 i = 3;
    while (i--) {
    }
    self->row[0].q = x;
    self->row[1].q = y;
    self->row[2].q = z;
    self->row[3].q = w;
}

void boss_PuppetListener_onMotionSet(boss_PuppetListener *)
{
}

void boss_PuppetListener_onClipEnd(boss_PuppetListener *)
{
}

void boss_PuppetListener_onSignal(boss_PuppetListener *)
{
}

void boss_PuppetListener_onMotionEnd(boss_PuppetListener *self)
{
    self->played = true;
}

/* ---- inline functions: the cameras ---- */

void boss_FixedCamera_destruct(boss_FixedCamera *self)
{
    self->boss_FixedCamera::~boss_FixedCamera();
}

void boss_FixedCamera_delete(boss_FixedCamera *self)
{
    self->boss_FixedCamera::~boss_FixedCamera();
    _ZdlPv(self);
}

void boss_TripleAttackCamera_destruct(boss_TripleAttackCamera *self)
{
    self->boss_TripleAttackCamera::~boss_TripleAttackCamera();
}

void boss_TripleAttackCamera_delete(boss_TripleAttackCamera *self)
{
    self->boss_TripleAttackCamera::~boss_TripleAttackCamera();
    _ZdlPv(self);
}

void boss_JanetCamera_destruct(boss_JanetCamera *self)
{
    self->boss_JanetCamera::~boss_JanetCamera();
}

void boss_JanetCamera_delete(boss_JanetCamera *self)
{
    self->boss_JanetCamera::~boss_JanetCamera();
    _ZdlPv(self);
}

void boss_BattleCamera_destruct_base(boss_BattleCamera *self)
{
    self->boss_BattleCamera::~boss_BattleCamera();
}

void boss_PinkBattleCamera_delete(boss_BattleCamera *self)
{
    self->boss_BattleCamera::~boss_BattleCamera();
    _ZdlPv(self);
}

void boss_RedCamera_destruct(boss_RedCamera *self)
{
    self->boss_RedCamera::~boss_RedCamera();
}

void boss_RedCamera_delete(boss_RedCamera *self)
{
    self->boss_RedCamera::~boss_RedCamera();
    _ZdlPv(self);
}

void boss_RedStillCamera_destruct(boss_RedStillCamera *self)
{
    self->boss_RedStillCamera::~boss_RedStillCamera();
}

void boss_RedStillCamera_delete(boss_RedStillCamera *self)
{
    self->boss_RedStillCamera::~boss_RedStillCamera();
    _ZdlPv(self);
}

void boss_DuelCamera_destruct(boss_DuelCamera *self)
{
    self->boss_DuelCamera::~boss_DuelCamera();
}

void boss_DuelCamera_delete(boss_DuelCamera *self)
{
    self->boss_DuelCamera::~boss_DuelCamera();
    _ZdlPv(self);
}

void boss_LaneCamera_destruct(boss_LaneCamera *self)
{
    self->boss_LaneCamera::~boss_LaneCamera();
}

void boss_LaneCamera_delete(boss_LaneCamera *self)
{
    self->boss_LaneCamera::~boss_LaneCamera();
    _ZdlPv(self);
}

void Curve_construct(Curve *self, u128 a, u128 b, u128 c, s32 mode)
{
    Matrix_construct(self);
    Matrix_construct(&self->basis[4]);
    Curve_setThreePoints(self, a, b, c, mode);
}

void Camera_onEnter(Camera *, Camera *)
{
}

void Camera_onLeave(Camera *)
{
}

void Camera_update(Camera *)
{
}

void Camera_step(Camera *)
{
}

s32 Camera_getInterface(Camera *)
{
    return 0;
}

s32 CameraRequest_isActive(void *)
{
    return 1;
}

/* boss_ControlCamera_construct stands here in the game: src/game/bosses/camera/ */

static inline void constructBattleCamera(boss_BattleCamera *self, const char *text, s32 rule)
{
    simd::Octaword name;
    Octaword_fromText(&name, text);
    Camera_construct_base(self, &name);
    self->rule = (boss_BattleCameraRule)rule;
    setTable(self, boss_BattleCamera_vtable);
    self->positionFrom = boss_readCameraPoint(text, "_camMin");
    self->positionTo = boss_readCameraPoint(text, "_camMax");
    self->targetFrom = boss_readCameraPoint(text, "_refMin");
    self->targetTo = boss_readCameraPoint(text, "_refMax");
    self->boxLow = boss_readCameraPoint(text, "_posMin");
    self->boxHigh = boss_readCameraPoint(text, "_posMax");
}

void boss_BattleCamera_construct_base(boss_BattleCamera *self, const char *text, s32 rule)
{
    constructBattleCamera(self, text, rule);
}

void boss_BattleCamera_construct(boss_BattleCamera *self, const char *text, s32 rule)
{
    constructBattleCamera(self, text, rule);
}

/* part says for x, y and z how far the player is on the way from boxLow to boxHigh, 0 to 1. The rule may let the height of the
 * camera follow x or z instead of y. Entry 7 of the table is getSubject. */
void boss_BattleCamera_update(boss_BattleCamera *self)
{
    if (D_00635548)
        return;
    f32 part[3];
    LaneVector player = (*(LaneVector (***)(boss_BattleCamera *))self)[7](self);
    for (s32 i = 0; i < 3; i++) {
        f32 range = lanes(self->boxHigh)[i] - lanes(self->boxLow)[i];
        if (range != 0.0f)
            part[i] = (player[i] - lanes(self->boxLow)[i]) / range;
        else
            part[i] = 0.0f;
    }
    switch (self->rule) {
    case BATTLE_CAMERA_X:
        part[1] = part[0];
        break;
    case BATTLE_CAMERA_Z:
        part[1] = part[2];
        break;
    case BATTLE_CAMERA_3:
        break;
    }
    LaneVector position, target;
    for (s32 i = 0; i < 3; i++) {
        part[i] = smaller(larger(part[i], 0.0f), 1.0f);
        position[i] = (lanes(self->positionTo)[i] - lanes(self->positionFrom)[i]) * part[i] + lanes(self->positionFrom)[i];
        target[i] = (lanes(self->targetTo)[i] - lanes(self->targetFrom)[i]) * part[i] + lanes(self->targetFrom)[i];
    }
    self->position = position.q;
    self->target = target.q;
}

u128 boss_BattleCamera_getSubject(boss_BattleCamera *)
{
    return *(u128 *)&getPlayer()->position;
}

f32 boss_BattleCamera_virtual_20(boss_BattleCamera *, f32 value)
{
    return value;
}

void boss_TripleAttackCamera_update(boss_TripleAttackCamera *self)
{
    VuFloats sum;
    sum = (VuFloats)boss_getPlayerPosition();
    sum = __builtin_mips5900_vadd(15, sum, (VuFloats)self->fromPlayer, sum);
    self->position = (u128)sum;
    sum = (VuFloats)boss_getPlayerPosition();
    sum = __builtin_mips5900_vadd(15, sum, (VuFloats)self->targetFromPlayer, sum);
    self->target = (u128)sum;
}

/* x of the player from -120 to 120 is the way along the curves, from the end to the beginning; z from -90 to 90 gives z of
 * both points from -60 to 60. */
void boss_JanetCamera_update(boss_JanetCamera *self)
{
    LaneVector player = (LaneVector &)getPlayer()->position;
    f32 x = player[0] + 120.0f;
    x *= 1.0f / 240.0f;
    f32 near = larger(smaller(x, 1.0f), 0.0f);
    f32 z = player[2] + 90.0f;
    self->positionCurve.valid = 0;
    z *= 1.0f / 180.0f;
    self->time = 1.0f - near;
    self->positionCurve.time = self->time;
    LaneVector position;
    position.q = Curve_calculatePoint(&self->positionCurve);
    position[2] = -60.0f + z * 120.0f;
    self->position = position.q;
    self->targetCurve.time = self->time;
    self->targetCurve.valid = 0;
    LaneVector target;
    target.q = Curve_calculatePoint(&self->targetCurve);
    target[2] = -60.0f + z * 120.0f;
    self->target = target.q;
    self->time += 0.01f;
    if (self->time >= 1.0f)
        self->time = 0.0f;
}
}

inline boss_JanetMixCamera::~boss_JanetMixCamera()
{
    boss_janetMixCamera = 0;
}

extern "C" {

void boss_JanetMixCamera_destruct(boss_JanetMixCamera *self)
{
    self->boss_JanetMixCamera::~boss_JanetMixCamera();
}

void boss_JanetMixCamera_delete(boss_JanetMixCamera *self)
{
    self->boss_JanetMixCamera::~boss_JanetMixCamera();
    _ZdlPv(self);
}

void boss_JanetMixCamera_update(boss_JanetMixCamera *self)
{
    f32 part = boss_getFraction(playerPosition()[0], -200.0f, -100.0f);
    simd::Octaword name;
    Octaword_fromText(&name, "Janet2");
    Camera *from = cameras_find(&name);
    Octaword_fromText(&name, "Janet");
    Camera *to = cameras_find(&name);
    if (from && to) {
        VuFloats position = mixPoints((VuWords)from->position, (VuWords)to->position, part);
        (VuFloats &)self->target = mixPoints((VuWords)from->target, (VuWords)to->target, part);
        (VuFloats &)self->position = position;
    }
}

/* The camera stays 45 units behind the player and 20 above, and turns by at most 0.05 radians a frame (less, the nearer
 * it gets) towards a point 20 units from the red boss, on the side of the middle. Within 40 units of the wall (80 units from the middle) it follows less. */
void boss_RedCamera_update(boss_RedCamera *self)
{
    s128 place = (s128)boss_getPlayerPosition();
    simd::Octaword name;
    Octaword_fromText(&name, "Red");
    Entity *boss = entities_find(&name);
    if (!boss)
        return;
    VuFloats position = boss->position;
    VuFloats goal = addVectors(position, scaleVector((VuFloats)boss_getDirectionToPlayer((u128)position), -20.0f));
    VuFloats &focus = (VuFloats &)self->focus;
    focus = addVectors(focus, scaleVector(scaleVector(subtractVectors(goal, focus), 2.0f), game_pictureTime));
    f32 length = __builtin_sqrtf(lowFloat(bitsOf(squaredLength((VuFloats)place))));
    if (length > 80.0f)
        place = bitsOf(scaleVector((VuFloats)place, 1.0f - (length - 80.0f) * (1.0f / 40.0f) * 0.1f));
    VuFloats direction = (VuFloats)self->direction;
    place = bitsOf(addVectors(subtractVectors((VuFloats)place, scaleVector(direction, 45.0f)), (VuFloats)packXyFirst(0.0f, 20.0f, 0.0f, 0.0f)));
    VuFloats look = normalizeVector((VuFloats)withY((u128)bitsOf(subtractVectors(focus, (VuFloats)place)), 0.0f));
    self->direction = boss_rotateByAngle((u128)direction, (u128)look, 0.05f);
    VuFloats forward = normalizeVector((VuFloats)withY(self->direction, 0.0f));
    self->direction = (u128)bitsOf(forward);
    self->position = (u128)place;
    (VuFloats &)self->target = addVectors(addVectors((VuFloats)place, scaleVector(forward, 80.0f)), (VuFloats)packXyFirst(0.0f, -15.0f, 0.0f, 0.0f));
}

/* z of the player from 100 to -100 moves the camera back from the middle to z = -160; then the shake. */
void boss_BattleCamera3_update(boss_BattleCamera3 *self)
{
    if (D_00635548)
        return;
    /* The four points share their pairs of numbers. */
    VuWords height = packPair(0.0f, 25.0f);
    VuWords back = packPair(-160.0f, 0.0f);
    VuWords ahead = packPair(160.0f, 0.0f);
    /* matching device: the pair of zeros stands in s0 and waits for the first pair, which the statement does not use. */
    register VuWords none asm("$16");
    asm("ppacw %0,%1,%1" : "=r"(none) : "r"(0.0f), "r"(height));
    VuFloats farPosition = joinPairs(height, back);
    VuFloats nearPosition = joinPairs(height, none);
    VuFloats nearTarget = joinPairs(none, ahead);
    VuFloats farTarget = joinPairs(none, none);
    LaneVector player = (LaneVector &)getPlayer()->position;
    f32 part = 1.0f - (ConstLane(&player, 2) + 100.0f) * 0.005f;
    part = smaller(larger(0.0f, part), 1.0f);
    VuFloats &position = (VuFloats &)self->position;
    position = mixVectors(nearPosition, farPosition, part);
    (VuFloats &)self->target = mixVectors(nearTarget, farTarget, part);
    if (self->shakeTime >= 0.0f) {
        f32 frameTime = game_pictureTime;
        VuFloats direction = normalizeVector(randomDirectionInSpace());
        position = addVectors(pointOf((VuWords)position), scaleVector(direction, self->shake));
        self->shake -= self->shake / self->shakeTime * frameTime;
        self->shakeTime -= frameTime;
    }
}

void boss_BattleCamera3_destruct(boss_BattleCamera3 *self)
{
    self->boss_BattleCamera3::~boss_BattleCamera3();
}

void boss_BattleCamera3_delete(boss_BattleCamera3 *self)
{
    self->boss_BattleCamera3::~boss_BattleCamera3();
    _ZdlPv(self);
}


void boss_RedStillCamera_update(boss_RedStillCamera *)
{
}

/* z of the player from 375 to 775 becomes z from 310 to 710; x from -80 to 80 becomes -60 to 60. */
void boss_DuelCamera_update(boss_DuelCamera *self)
{
    LaneVector player = (LaneVector &)getPlayer()->position;
    LaneVector position;
    f32 x = player[0];
    f32 z = player[2];
    f32 y = player[1];
    z = larger(smaller((z - 375.0f) * (1.0f / 400.0f), 1.0f), 0.0f);
    y = y * (1.0f / 400.0f);
    x = (x + 80.0f) * (1.0f / 160.0f);
    position.q = asPoint(self->position);
    position[2] = z * 400.0f + 310.0f;
    position[0] = x * 120.0f + -60.0f;
    position[1] = y * 400.0f + 20.0f;
    self->position = position.q;
}

/* The place on the path comes from x of the player; the target is 20 units in front of the node.
 * game_pictureTime * 60 is 1 at 60 frames a second. */
void boss_LaneCamera_update(boss_LaneCamera *self)
{
    self->path.time = boss_getFraction(playerPosition()[0], self->startX, self->endX) * self->seconds * game_pictureTime * 60.0f;
    WorldMatrix matrix;
    boss_Motion_getMatrix(&matrix, &self->path, self->node);
    VuFloats ahead = (VuFloats)packXyFirst(0.0f, 0.0f, -20.0f, 1.0f);
    VuFloats sum = transformPoint((VuFloats *)&matrix, ahead);
    (VuFloats &)self->position = (VuFloats &)matrix.row[3];
    (VuFloats &)self->target = sum;
}

void boss_ControlCamera_destruct(boss_ControlCamera *self)
{
    self->boss_ControlCamera::~boss_ControlCamera();
}

void boss_ControlCamera_delete(boss_ControlCamera *self)
{
    self->boss_ControlCamera::~boss_ControlCamera();
    _ZdlPv(self);
}

/* Moves one point by the part of the way that one frame has of the time left. */
static inline void approachGoal(boss_ControlCamera *self, s32 i, f32 frameTime)
{
    f32 seconds = self->seconds[i];
    if (seconds > 0.0f) {
        VuFloats now = (VuFloats)self->now[i];
        VuFloats goal = (VuFloats)self->goal[i];
        VuFloats way = __builtin_mips5900_vsub(15, goal, now, goal);
        way = __builtin_mips5900_vmulf(15, way, 1.0f / seconds, way);
        way = __builtin_mips5900_vmulf(15, way, frameTime, way);
        self->now[i] = (u128)__builtin_mips5900_vadd(15, now, way, now);
        self->seconds[i] = seconds - frameTime;
    }
}

/* It moves on while the debug menu stops the bosses. */
void boss_ControlCamera_update(boss_ControlCamera *self)
{
    f32 frameTime = game_pictureTime;
    approachGoal(self, 0, frameTime);
    approachGoal(self, 1, frameTime);
    self->position = self->now[0];
    self->target = self->now[1];
}

void boss_BattleCamera_delete(boss_BattleCamera *self)
{
    self->boss_BattleCamera::~boss_BattleCamera();
    _ZdlPv(self);
}

void boss_BattleCamera_destruct(boss_BattleCamera *self)
{
    self->boss_BattleCamera::~boss_BattleCamera();
}
}
