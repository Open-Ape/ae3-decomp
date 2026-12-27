/*
 * What all bosses share, part 4: the genie of the player, places of player and camera, the hits that a boss deals and the
 * shapes at which it can be hit.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"
#include "game/bosses/boss_vu.h"

/* The genie of the costume that dances: the part "genie" of its entity. */
struct Genie {
    virtual void setEnabled(s32 enabled);   /* 0x00 */
    virtual s32 reaches(u128 point);        /* 0x04: it dances, and the point is at most 100 units away */
    virtual void unknown_08();
    virtual void returnToPlayer();          /* 0x0C: to a place 25 units before the player */
    f32 time;                               /* 0x04: seconds of the dance, 0 to 10; -1 before it */
};

/* The entity of the genie, as far as the bosses use it. */
struct GenieEntity {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual Genie *query(u128 part);        /* 0x08 */
    u8 pad04[0x30 - 0x04];
    simd::Vector position;                  /* 0x30 */
};

/* The part "player" of the player. */
struct PlayerControl {
    virtual s32 getState() = 0;             /* 0x00 */
};

struct Player {
    virtual void unknown_00() = 0;
    virtual void unknown_04() = 0;
    virtual PlayerControl *query(u128 part) = 0;            /* 0x08 */
    virtual s32 getMatrix(u128 point, WorldMatrix *out) = 0; /* 0x0C */
    u8 pad04[0x30 - 0x04];
    u128 position;                          /* 0x30 */
};

struct PlayCamera {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void unknown_08();
    virtual void unknown_0C();
    virtual void unknown_10();
    virtual void unknown_14();
    virtual void reset();                   /* 0x18: behind the player (probably) */
};

/* A row of monkeyprofile.exdb. */
struct MonkeyProfile {
    u8 pad00[0x3B8];
    s32 number;                             /* 0x3B8 */
};

/* The settings, moved on by the number of a monkey. */
struct MonkeyFlag {
    u8 pad00[0xCC];
    u8 known;                               /* 0xCC */
};

/* The debug display draws with it. Built on first use. */
struct DebugDraw {
    u8 data[0x10];
};

/* A copy of a name as the list of monkeys takes it. */
struct NameCopy {
    s128 part[2];
    NameCopy(const NameCopy &name) { part[0] = name.part[0]; part[1] = name.part[1]; }
};

/* matching device: a hit as plain quadwords, for the order in which it is copied. */
struct HitBits {
    u128 part[5];
};

/* The objects that a shape touches, found by the constructors below. */
struct HitTargets {
    void *entries;
    s32 count;
    u8 found;
    ~HitTargets();
};

extern "C" {
extern const char D_006B9970[];             /* the Japanese for "basic values" */
extern const char D_006B9990[];             /* the Japanese for "greatest HP" */
extern const u128 D_006B99B0;               /* "genie" */
extern const u128 D_006B99D0;               /* "target0" */
extern const u128 D_006B9850;               /* "player" */
extern const f32 D_0070C5B8;                /* 10 seconds */
extern u8 playerStatus[];                     /* the settings; monkeys that were caught from 0xCC */
extern s32 D_0064991C;                      /* the costume of the player, 0 for none */
extern u8 preference_hideAll, preference_boss_debug;           /* the debug display is hidden; it shows the hits */
extern u128 D_00649110;                     /* the color of the debug display */
extern s8 D_0072C6C8;                       /* D_0072C6E0 is constructed */
extern DebugDraw D_0072C6E0; /* shared by all debug drawings */

simd::Octaword Octaword_fromText(const char *text);

/* debug menus: the name of a menu, and a number with the steps, the limits and the place of the value */
void boss_DebugMenus_setTitle(boss_DebugMenus *menus, s32 menu, const char *name); /* names a menu */
void boss_DebugMenus_addFloat(boss_DebugMenus *menus, f32 step, f32 low, f32 high, void *owner, s32 menu, const char *name, f32 *value); /* adds a number */

GenieEntity *getGenie(void);           /* or 0 */
GenieEntity *entities_find(const simd::Octaword *name); /* any entity by its name, or 0 */
Player *getPlayer(void);

u128 simd_Vector_with(u128 v, s32 lane, f32 value); /* the vector with another x, y, z or w */
/* enters a target (kind, name and place) into the list for the gadget that finds monkeys */
void transmitters_add(s32 kind, const NameCopy &name, TranslationRows place);

void *configPool_findTable(const char *file, void *type); /* opens a file; type makes the table */
void *ExdbMonkeyProfile_getTypeName(void); /* the type of monkeyprofile */
MonkeyProfile *ExdbMonkeyProfile_findRow(void *table, const simd::Octaword *name); /* a row by its name, or 0 */

void cameras_changeByName(const simd::Octaword *camera, s32 mode, f32 seconds); /* changes to a camera by its name */
void cameras_change(void *camera, s32 mode, f32 seconds); /* changes to a camera */
Entity *cameras_getCurrent(void);                /* the present camera */
PlayCamera *playerCamera_findInterface(void);            /* the camera that follows the player */
void *playerCamera_find(void);                  /* its entity */
s32 isSlingshot(Entity *entity);          /* whether its name is "slingshot" */

/* find the objects at a point, a sphere, a line and a capsule */
void FoundObjects_constructAtPoint(HitTargets *self, u128 point, Entity *source, u8 mask) throw(); /* point */
void FoundObjects_constructInSphere(HitTargets *self, u128 point, f32 radius, Entity *source, u8 mask) throw(); /* sphere */
void FoundObjects_constructOnLine(HitTargets *self, u128 from, u128 to, Entity *source, u8 mask) throw(); /* line */
void FoundObjects_constructInCapsule(HitTargets *self, u128 from, u128 to, f32 radius, Entity *source, u8 mask) throw(); /* capsule */
void EntityHitList_destruct(HitTargets *self) throw(); /* the destructor */

/* enter shapes for the tests above */
void collision_addBox(s32 mask, u128 position, const WorldMatrix *rotation, u128 size, Entity *owner, s32 number); /* box */
void collision_addSphere(s32 mask, u128 position, f32 radius, Entity *owner, s32 number); /* sphere */
void collision_addCapsule(s32 mask, u128 position, f32 radius, u128 direction, Entity *owner, s32 number); /* capsule */

s32 Animator_findNode(void *model, const simd::Octaword *bone); /* the number of a bone */
WorldMatrix *Animator_getLocalMtxArray(void *model);    /* the matrices of all bones, each relative to the one above */

/* the debug display */
void DbgDraw_construct(DebugDraw *self) throw(); /* the constructor */
void DbgDraw_addLine(DebugDraw *self, u128 from, u128 color, u128 to, u128 toColor); /* a line */
void DbgDraw_addBox(DebugDraw *self, const WorldMatrix *box, u128 color, s32 mode); /* a box */
void DbgDraw_addCylinderBetween(DebugDraw *self, u128 from, u128 to, u128 color, s32 mode, f32 radius); /* a capsule */
void DbgDraw_addSphere(DebugDraw *self, u128 center, u128 color, s32 mode, f32 radius); /* a sphere */
void DbgDraw_addMarker(DebugDraw *self, u128 point, u128 color, f32 size); /* a point */
void DbgDraw_addCapsule(DebugDraw *self, u128 from, u128 to, u128 color, f32 radius); /* a capsule */
}

struct PointTargets : HitTargets {
    PointTargets(u128 point, Entity *source) { FoundObjects_constructAtPoint(this, point, source, 4); }
};
struct SphereTargets : HitTargets {
    SphereTargets(u128 point, Entity *const &source, const f32 &radius) { FoundObjects_constructInSphere(this, point, radius, source, 4); }
};
struct LineTargets : HitTargets {
    LineTargets(u128 from, u128 to, Entity *source) { FoundObjects_constructOnLine(this, from, to, source, 4); }
};
struct CapsuleTargets : HitTargets {
    CapsuleTargets(u128 from, u128 to, Entity *const &source, const f32 &radius) { FoundObjects_constructInCapsule(this, from, to, radius, source, 4); }
};
inline HitTargets::~HitTargets() { EntityHitList_destruct(this); }

extern "C" {
/* In common_state.cpp: call onHit of all targets. 1 if one of them was the player and took the hit. */
s32 boss_PointTargets_hit(PointTargets targets, Entity *source, HitBits hit) throw();
s32 boss_LineTargets_hit(LineTargets targets, Entity *source, HitBits hit) throw();
s32 boss_SphereTargets_hit(SphereTargets targets, Entity *source, HitBits hit) throw();
s32 boss_CapsuleTargets_hit(CapsuleTargets targets, Entity *source, HitBits hit) throw();
}


struct PointVector;

/* One lane of a vector: the vector's address and the lane number. */
struct Lane {
    const PointVector *const vector;
    const s32 lane;
    Lane(const PointVector *v, s32 i) : vector(v), lane(i) {}
    operator f32() const;
};

struct PointVector {
    VuFloats v;
    PointVector(VuFloats a) { v = a; }
    PointVector(u128 a) { v = (VuFloats)a; }
    Lane operator[](s32 i) const { return Lane(this, i); }
};

static inline VuFloats operator-(const PointVector &a, const PointVector &b)
{
    return __builtin_mips5900_vsub(15, a.v, b.v, a.v);
}

inline Lane::operator f32() const
{
    VuFloats t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(lane * 4), "r"(vector->v));
    return lowFloat(t);
}

extern "C" {

/* Adds the energy and the greatest energy to the first debug menu of a boss. */
void boss_Energy_addToDebugMenu(boss_Energy *self, void *owner, boss_DebugMenus *menus)
{
    f32 step, low, high;
    boss_DebugMenus_setTitle(menus, 0, D_006B9970);
    step = 5.0f;
    low = -100.0f;
    high = 1000.0f;
    boss_DebugMenus_addFloat(menus, step, low, high, owner, 0, "HP", &self->energy);
    boss_DebugMenus_addFloat(menus, step, low, high, owner, 0, D_006B9990, &self->full);
}

/* The genie that dances for the player, or 0. */
Genie *boss_getGenie(void)
{
    GenieEntity *entity = getGenie();
    Genie *genie = 0;
    if (entity)
        genie = entity->query(D_006B99B0);
    return genie;
}

/* How long the genie has danced, from 0 to 10 seconds; -1 if it does not dance yet or if there is none. */
f32 boss_getGenieTime(void)
{
    Genie *genie = boss_getGenie();
    f32 time = -1.0f;
    if (genie)
        time = genie->time;
    return time;
}

s32 boss_isGenieThere(void)
{
    return boss_getGenie() != 0;
}

s32 boss_isGenieDancing(void)
{
    s32 result = 1;
    if (!(boss_getGenieTime() >= 0.0f))
        result = 0;
    return result;
}

/* Whether the dance has reached its 10 seconds, so that the closing wave comes. Nobody calls it. */
s32 boss_isGenieDanceComplete(void)
{
    s32 result = 1;
    if (boss_getGenieTime() != D_0070C5B8)
        result = 0;
    return result;
}

/* Whether the genie dances and the point is within its 100 units: a boss there has to dance too. */
s32 boss_isInGenieReach(u128 point)
{
    Genie *genie = boss_getGenie();
    s32 result = 0;
    if (genie)
        result = genie->reaches(point) & 0xFF;
    return result;
}

/* Whether the genie is within 20 units of the named object and more than 5 units higher. Nobody calls it. */
s32 boss_isGenieAbove(const char *name)
{
    simd::Octaword key = Octaword_fromText(name);
    GenieEntity *object = entities_find(&key);
    if (object == 0)
        return 0;
    GenieEntity *genie = getGenie();
    if (genie == 0)
        return 0;
    f32 distance = length(PointVector((u128 &)object->position) - PointVector((u128 &)genie->position));
    f32 height = PointVector((u128 &)genie->position)[1] - PointVector((u128 &)object->position)[1];
    bool close = distance < 20.0f;
    bool above = height > 5.0f;
    return close & above;
}

/* 0 without a genie. */
f32 boss_getDistanceToGenie(simd::Vector point)
{
    GenieEntity *genie = getGenie();
    f32 distance = 0.0f;
    if (genie)
        distance = length(difference(point, genie->position));
    return distance;
}

/* The origin without a genie. */
VuWords boss_getGeniePosition(void)
{
    GenieEntity *genie = getGenie();
    if (genie == 0)
        return packVector(0.0f, 0.0f, 0.0f, 0.0f);
    return (VuWords)genie->position;
}

/* The demos of a boss switch the genie off while they run ... */
void boss_disableGenie(void)
{
    Genie *genie = boss_getGenie();
    if (genie)
        genie->setEnabled(0);
}

/* ... and on again at the end. */
void boss_enableGenie(void)
{
    Genie *genie = boss_getGenie();
    if (genie)
        genie->setEnabled(1);
}

/* When the boss is beaten: the genie also comes back to the player. */
void boss_enableAndRecallGenie(void)
{
    Genie *genie = boss_getGenie();
    if (genie) {
        genie->setEnabled(1);
        genie->returnToPlayer();
    }
}

/* Whether the camera sees a point: the angle about Y between its view and the way to the point is at most limit (radians).
 * Attacks from outside the picture are left out. */
s32 boss_isInView(u128 point, f32 limit)
{
    LaneOf viewY, wayY;
    u128 view = boss_getViewDirection();
    u128 way = boss_getDirection(boss_getCameraPosition(), point);
    viewY.vector = &view;
    viewY.lane = 1;
    view = simd_Vector_with(*viewY.vector, viewY.lane, 0.0f);
    wayY.vector = &way;
    wayY.lane = 1;
    way = simd_Vector_with(*wayY.vector, wayY.lane, 0.0f);
    f32 angle = boss_getAngleBetween(view, way);
    if (angle < -limit || limit < angle)
        return 0;
    return 1;
}

/* Writes in every frame where the monkey of a boss is, under the name of its profile (ape_spe_00), into the list from which
 * the gadget for finding monkeys (tag tg_rad) picks the one to which the camera turns. Number 1 or 2 is the kind of the target. */
void boss_enterMonkey(u128 position, const NameCopy &name)
{
    NameCopy copy(name);
    transmitters_add(1, copy, translationRows(position));
}

void boss_enterMonkey2(u128 position, const NameCopy &name)
{
    NameCopy copy(name);
    transmitters_add(2, copy, translationRows(position));
}

u128 boss_getPlayerPosition(void)
{
    return getPlayer()->position;
}

/* The point of the player that weapons aim at. Nobody calls it. */
u128 boss_getPlayerTarget(void)
{
    WorldMatrix m;
    Matrix_construct(&m);
    getPlayer()->getMatrix(D_006B99D0, &m);
    return m.row[3].q;
}

s32 boss_isLongerThan(simd::Vector v, f32 limit)
{
    return limit < length(v);
}

/* Shortens a vector to about the length limit. It is exact only if the vector was hardly longer: it subtracts the share by
 * which it was too long. Keeps bosses inside their arena (90 or 700 units around the origin). */
simd::Vector boss_limitLength(simd::Vector v, f32 limit)
{
    VuFloats excess;
    f32 share = length(v) / limit - 1.0f;
    excess = __builtin_mips5900_vmulf(15, v, share, excess);
    return difference(v, excess);
}

/* Marks a monkey as met or caught in the settings, for the collection. */
void boss_markMonkey(const simd::Octaword *name)
{
    simd::Octaword copy = *name;
    MonkeyProfile *profile = ExdbMonkeyProfile_findRow(configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName()), &copy);
    if (profile)
        ((MonkeyFlag *)(playerStatus + profile->number))->known = 1;
}

/* Moves to a camera of the stage within some seconds; 0 cuts. */
void boss_switchCamera(const char *name, f32 seconds)
{
    simd::Octaword camera = Octaword_fromText(name);
    cameras_changeByName(&camera, 0, seconds);
}

simd::Octaword boss_getCameraName(void)
{
    return cameras_getCurrent()->name;
}

/* Back to the camera that follows the player, from its first position. */
void boss_resetPlayCamera(f32 seconds)
{
    playerCamera_findInterface()->reset();
    cameras_change(playerCamera_find(), 0, seconds);
}

/* Nobody calls it. */
void boss_switchToPlayCamera(f32 seconds)
{
    cameras_change(playerCamera_find(), 0, seconds);
}

/* Whether an entity, such as the source of a hit, is the slingshot while the player wears costume 6. Nobody calls it. */
s32 boss_isSlingshotOfCostume6(Entity *entity)
{
    s32 result = 0;
    if (isSlingshot(entity) != 0)
        result = D_0064991C == 6;
    return result;
}

/* Bosses ignore hits, and demos do not begin, while the player lies beaten. */
bool boss_isPlayerAlive(void)
{
    Player *player = getPlayer();
    {
        PlayerControl *control = player->query(D_006B9850);
        if (control && control->getState() == PLAYER_DIE)
            return false;
    }
    return true;
}

/* The same number in all four lanes. */
static inline u128 splat(f32 x)
{
    VuWords pair;
    /* matching device: pack the bits of the float twice. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return bits(__builtin_mips5900_ppacw(pair, pair));
}

void boss_HitList_addPoint(boss_HitList *self, u128 point, Entity *source, Hit hit)
{
    boss_HitRequest request(hit, point, splat(0.0f), 0.0f, source, HIT_POINT);
    boss_HitList_add(self, &request);
}

void boss_HitList_addSphere(boss_HitList *self, u128 point, Entity *source, Hit hit, f32 radius)
{
    boss_HitRequest request(hit, point, splat(0.0f), radius, source, HIT_SPHERE);
    boss_HitList_add(self, &request);
}

void boss_HitList_addCapsule(boss_HitList *self, u128 from, u128 to, Entity *source, f32 radius, Hit hit)
{
    boss_HitRequest request(hit, from, to, radius, source, HIT_CAPSULE);
    boss_HitList_add(self, &request);
}

void boss_HitList_addLine(boss_HitList *self, u128 from, u128 to, Entity *source, Hit hit)
{
    boss_HitRequest request(hit, from, to, 0.0f, source, HIT_LINE);
    boss_HitList_add(self, &request);
}

/* Called by interact. The field hit tells afterwards whether the player was hit. */
void boss_HitList_deliver(boss_HitList *self)
{
    s32 i;
    self->hit = false;
    for (i = 0; i < self->count; i++) {
        if (boss_HitRequest_deliver(&self->request[i]) != 0)
            self->hit = true;
    }
    self->count = 0;
}

}

boss_HitList::boss_HitList()
{
    count = 0;
    hit = false;
}

extern "C" {

void boss_HitList_clear(boss_HitList *self)
{
    self->count = 0;
    self->hit = false;
}

/* Hits every object that the shape touches. 1 if the player was among them and took the hit. */
s32 boss_HitRequest_deliver(boss_HitRequest *self)
{
    bool hit = false;
    switch (self->shape) {
    case HIT_POINT:
        hit = boss_PointTargets_hit(PointTargets(self->from, self->source), self->source, (HitBits &)self->hit);
        break;
    case HIT_LINE:
        hit = boss_LineTargets_hit(LineTargets(self->from, self->to, self->source), self->source, (HitBits &)self->hit);
        break;
    case HIT_SPHERE:
        hit = boss_SphereTargets_hit(SphereTargets(self->from, self->source, self->radius), self->source, (HitBits &)self->hit);
        break;
    case HIT_CAPSULE:
        hit = boss_CapsuleTargets_hit(CapsuleTargets(self->from, self->to, self->source, self->radius), self->source, (HitBits &)self->hit);
        break;
    }
    return hit;
}

static inline s32 debugShowsHits()
{
    s32 shows = 0;
    if (preference_boss_debug != 0)
        shows = preference_hideAll == 0;
    return (u8)shows;
}

void boss_HitList_drawDebug(boss_HitList *self)
{
    if (debugShowsHits()) {
        for (s32 i = 0; i < self->count; i++)
            boss_HitRequest_drawDebug(&self->request[i]);
    }
}

/* The 48-byte records of the bones and their parents. */
struct Bone {
    u8 pad00[0x20];
    s32 parent;             /* 0x20: -1 for the root */
    u8 pad24[0xC];
};

struct Skeleton {
    u8 pad00[0x10];
    Bone *bones;
};

struct BoneModel {
    u8 pad00[0xC0];
    Skeleton skeleton;
};

/* A model with its place in the world. */
struct Puppet {
    u8 pad00[0x50];
    WorldMatrix world;      /* 0x50 */
    u8 pad90[0xFC - 0x90];
    BoneModel *model;       /* 0xFC */
};

}

static inline WorldMatrix operator*(const WorldMatrix &a, const WorldMatrix &b) { return multiplyMatrices(a, b); }

extern "C" {

/* The place of a bone in the world. */
WorldMatrix boss_getBoneMatrix(void *puppet, s32 bone)
{
    Puppet *self = (Puppet *)puppet;
    BoneModel *model = self->model;
    Skeleton *skeleton = &model->skeleton;
    WorldMatrix *poses = Animator_getLocalMtxArray(model);
    WorldMatrix result = poses[bone];
    if (skeleton->bones[bone].parent != -1) {
        do {
            bone = skeleton->bones[bone].parent;
            result = poses[bone] * result;
        } while (skeleton->bones[bone].parent != -1);
    }
    result = self->world * result;
    return result;
}

WorldMatrix boss_getBoneMatrixByName(Puppet *puppet, const char *bone)
{
    void *model = puppet->model;
    simd::Octaword name = Octaword_fromText(bone);
    return boss_getBoneMatrix(puppet, Animator_findNode(model, &name));
}

static inline DebugDraw *debugDraw()
{
    if (!D_0072C6C8) {
        DbgDraw_construct(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    return &D_0072C6E0;
}

void boss_HitRequest_drawDebug(boss_HitRequest *self)
{
    DebugDraw *draw = debugDraw();
    /* matching device: form the address once, before the switch. */
    asm("" : "+r"(draw));

    switch (self->shape) {
    case HIT_POINT:
        DbgDraw_addMarker(draw, self->from, D_00649110, 1.0f);
        return;
    case HIT_CAPSULE: {
        u128 to = self->to;
        u128 from = self->from;
        DbgDraw_addCapsule(draw, from, to, D_00649110, self->radius);
        return;
    }
    case HIT_SPHERE:
        DbgDraw_addSphere(draw, self->from, D_00649110, 0, self->radius);
        return;
    case HIT_LINE: {
        u128 to = self->to;
        DbgDraw_addLine(draw, self->from, D_00649110, to, D_00649110);
        return;
    }
    }
}

static inline void constructShapes(boss_ShapeList *self)
{
    boss_Shape *shape = self->shape;
    s32 left = 7;
    do {
        left--;
        Matrix_construct(&shape->rotation);
        shape++;
    } while (left != -1);
    self->count = 0;
}

void boss_ShapeList_construct_base(boss_ShapeList *self)
{
    constructShapes(self);
}

void boss_ShapeList_construct(boss_ShapeList *self)
{
    constructShapes(self);
}

void boss_ShapeList_clear(boss_ShapeList *self)
{
    self->count = 0;
}

/* Called by doPreDraw: in this frame others can hit the boss at these shapes. */
void boss_ShapeList_enter(boss_ShapeList *self)
{
    for (s32 i = 0; i < self->count; i++)
        boss_Shape_enter(&self->shape[i]);
    self->count = 0;
}

void boss_ShapeList_addBox(boss_ShapeList *self, s32 mask, u128 position, const WorldMatrix *rotation, u128 size, Entity *owner, s32 number)
{
    boss_Shape_setBox(&self->shape[self->count], mask, position, rotation, size, owner, number);
    self->count++;
}

void boss_ShapeList_addSphere(boss_ShapeList *self, s32 mask, u128 position, Entity *owner, s32 number, f32 radius)
{
    boss_Shape_setSphere(&self->shape[self->count], mask, position, owner, number, radius);
    self->count++;
}

/* Nobody calls it. */
void boss_ShapeList_addCapsule(boss_ShapeList *self, s32 mask, u128 position, u128 direction, Entity *owner, s32 number, f32 radius)
{
    boss_Shape_setCapsule(&self->shape[self->count], mask, position, direction, owner, number, radius);
    self->count++;
}

void boss_Shape_setBox(boss_Shape *self, s32 mask, u128 position, const WorldMatrix *rotation, u128 size, Entity *owner, s32 number)
{
    self->mask = mask;
    self->position = position;
    self->rotation = *rotation;
    self->size = size;
    self->owner = owner;
    self->number = number;
    self->kind = SHAPE_BOX;
}

void boss_Shape_setSphere(boss_Shape *self, s32 mask, u128 position, Entity *owner, s32 number, f32 radius)
{
    self->mask = mask;
    self->position = position;
    self->radius = radius;
    self->owner = owner;
    self->number = number;
    self->kind = SHAPE_SPHERE;
}

void boss_Shape_setCapsule(boss_Shape *self, s32 mask, u128 position, u128 direction, Entity *owner, s32 number, f32 radius)
{
    self->mask = mask;
    self->position = position;
    self->direction = direction;
    self->radius = radius;
    self->owner = owner;
    self->number = number;
    self->kind = SHAPE_CAPSULE;
}

void boss_Shape_enter(boss_Shape *self)
{
    switch (self->kind) {
    case SHAPE_BOX:
        collision_addBox(self->mask, self->position, &self->rotation, self->size, self->owner, self->number);
        break;
    case SHAPE_SPHERE:
        collision_addSphere(self->mask, self->position, self->radius, self->owner, self->number);
        break;
    case SHAPE_CAPSULE:
        collision_addCapsule(self->mask, self->position, self->radius, self->direction, self->owner, self->number);
        break;
    }
}

void boss_ShapeList_drawDebug(boss_ShapeList *self)
{
    if (debugShowsHits()) {
        for (s32 i = 0; i < self->count; i++)
            boss_Shape_drawDebug(&self->shape[i]);
    }
}

struct DiagonalRows {
    VuFloats row[4];
    DiagonalRows() {}
};

struct Diagonal {
    VuFloats x, y, z, w;
};

/* matching device: scaleMatrix with the three rows in one register at a time. */
static inline Diagonal diagonal(u128 scale)
{
    DiagonalRows m;
    Diagonal result;
    Matrix_construct(&m);
    result.w = vuUnitW;
    VuFloats s = (VuFloats)scale;
    VuFloats z = __builtin_mips5900_vsub(11, s, s, s);
    VuFloats x = __builtin_mips5900_vsub(14, s, s, s);
    s = __builtin_mips5900_vsub(13, s, s, s);
    m.row[1] = s;
    m.row[0] = x;
    m.row[2] = z;
    m.row[3] = vuUnitW;
    result.x = m.row[0];
    result.y = m.row[1];
    result.z = m.row[2];
    return result;
}

/* Draws the shape in the color of the debug display: a box, a sphere or a capsule. */
void boss_Shape_drawDebug(boss_Shape *self)
{
    DebugDraw *draw = debugDraw();
    switch (self->kind) {
    case SHAPE_BOX: {
        WorldMatrix box = multiplyMatrices(multiplyMatrices(translationOf(self->position), self->rotation), diagonal(self->size));
        DbgDraw_addBox(draw, &box, D_00649110, 0);
        break;
    }
    case SHAPE_SPHERE:
        DbgDraw_addSphere(draw, self->position, D_00649110, 0, self->radius);
        break;
    case SHAPE_CAPSULE: {
        VuFloats from = (VuFloats)self->position;
        VuFloats to = __builtin_mips5900_vadd(15, from, (VuFloats)self->direction, from);
        DbgDraw_addCylinderBetween(draw, (u128)from, (u128)to, D_00649110, 0, self->radius);
        break;
    }
    }
}

}
