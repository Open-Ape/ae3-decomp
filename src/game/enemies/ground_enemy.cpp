/*
 * The enemies on foot as objects of the game world: EnemyEntity_default, the part "enemy" with which others set it up and start it, and the part
 * "monkey_hanger" of those that carry a monkey through the air. See ground_enemy.h for how such an enemy begins, lives and ends.
 */
#include "game/enemies/ground_enemy.h"
#include "game/enemies/action_vector.h"
#include "game/enemies/state_machine_code.h"
#include "name_compare.h"

using simd::Octaword;
using simd::Vector;

struct Model;                           /* a model in a scene, without a puppet */
struct NameTable;                       /* values by names of up to 31 letters */

/* What has been read of one table with clips of colors (column clutanim_exdb). */
struct ColorTable {
    u8 pad00[0x38];
    const ClutClip **lists;             /* 0x38 */
    s32 count;                          /* 0x3C */

    const ClutClip *get(s32 number) const { return number < count ? lists[number] : 0; }
};

enum { COLORS_OF_LIGHTS = 0, COLORS_OF_KEY = 2 };       /* the lists of a ColorTable */

extern "C" {
extern const u128 enemy_NAME_enemy, enemy_NAME_monkey_hanger, enemy_NAME_finishblow;    /* parts */
extern const u128 enemy_NAME_target0, enemy_NAME_snap;                                  /* points of getMatrix */

/* the options */
extern const Octaword enemy_NAME_appearance_type, enemy_NAME_leave_type, enemy_NAME_walk_velocity, enemy_NAME_jump_stride;
extern const Octaword enemy_NAME_enter_stride, enemy_NAME_ambush_type, enemy_NAME_TARGET, enemy_NAME_AMBUSH_NAV2, enemy_NAME_FIT_HEIGHT;
extern const Octaword enemy_NAME_MONKEY, enemy_NAME_ROOT_TAG2, enemy_NAME_LEADER, enemy_NAME_MODEL;

extern const Octaword enemy_NAME_zak_gnd_nrm;           /* the row of enemyconf.exdb for all of them */
extern const Octaword enemy_NAME_enemy_noname;          /* the name of all enemies that a manager creates */
extern const Octaword enemy_NAME_spawn;                 /* a word for ambush_type */
extern const Octaword enemy_NAME_enemy_landing_point;   /* a value of the stage: where the next enemy lands (manager.cpp) */
extern const Octaword enemy_NAME_mark_apehanger, enemy_NAME_mark_ape;   /* marks: where the rope is tied, and the end of the rope */
extern const char enemy_classTag[];                     /* "Enemy" */
extern const char groundEnemy_ropeModel[];              /* "zak_sky_apehanger" */
extern const char groundEnemy_keyTexture[];             /* "meka_zenmai_o" */
extern const char *const groundEnemy_moveLetters[];     /* move_option: the Japanese letters for walk, fly and float; GroundEnemy::Movement */
extern const char *const groundEnemy_moveLetterFly;     /* the second one of them */
extern const char *const D_006A6644;                    /* idle_option: "stands still" */

extern s32 enemyCount;                  /* how many enemies below EnemyEntity there are */
extern f32 game_pictureTime;                  /* seconds since the last frame */
extern void *stagePlaceholders;                /* the named points of the stage */
extern void *navGraph_enemies;                /* the mesh of the stage */

Octaword Octaword_fromText(const char *text) throw();
s32 strncmp(const char *a, const char *b, u32 count) throw();
f32 atoff(const char *text);
void *memcpy(void *to, const void *from, u32 size);

/* the tables of the enemies; what is used is counted */
void enemyResources_use() throw();
void enemyResources_release() throw();
const EnemyConfig *enemy_System_findConfigOrDefault(const Octaword &name) throw();                 /* a row of enemyconf.exdb */
EnemyProfile *enemy_System_findProfileOrDefault(const Octaword *type) throw();                      /* a row of enemyprof.exdb */
enemy::MotionTable *enemy_System_acquireAnimSequences(const Octaword *table, u8 complete) throw();  /* complete: 0: others are added to it */
void enemy_System_findAnimStarts(enemy::MotionTable *motions, const Octaword *table) throw(); /* adds the motions of another table */
void enemy_System_releaseAnimSequences(const enemy::MotionTable *motions) throw();
ColorTable *enemy_System_acquireClutSequences(const Octaword *table) throw();
void enemy_System_releaseClutSequences(void *colors) throw();
void *enemy_System_getAnimAttributeTable();                                                          /* the table with the speeds of motions */

/* the stage */
u128 enemy_dropToGround(const Vector *point) throw();
s32 *enemyPoints_acquireAreaTriangles(const char *name, s32 *count);                               /* the triangles of the mesh with this name */
StagePoint *PlaceholderTable_find(void *points, const Octaword &name);
s32 enemy_System_countPlaces(const u128 *tag);                                             /* how many points begin with the tag */
s32 enemy_System_collectPlaces(const u128 *tag, StagePoint **points, u8 sorted);             /* writes them into a list */
NavTriangle *NavGraph_findTriangle(void *mesh, u128 point);                             /* the triangle at a point */
const char *NavTriangle_getAreaName(NavTriangle *triangle);                               /* the name of its part of the mesh */
NameTable *getStageValues();                                                     /* the values that scripts and others keep for a stage */
void Variables_getText(Octaword *out, NameTable *table, const Octaword *name);      /* what stands under this name; 0: nothing */
NameTable **getAreaValues() throw();                                            /* the flags of the area, as in the script function area_get_flag */
void Variables_setNumber(NameTable **table, const Octaword *name, s32 value) throw();
Entity *entities_find(const Octaword *name);
void Entity_kill(Entity *self) throw();

/* GroundEnemy, gnd_enemy.h */
void GroundEnemy_initialize(enemy::GroundEnemy *self, Entity *entity, GroundEnemyPart *part, const EnemyConfig *config, EnemyProfile *profile,
                   Puppet *puppet, enemy::MotionTable *motions, ColorTable *colors, NavTriangle **ambushTriangles, s32 ambushTriangleCount,
                   NavTriangle *triangle, NavWalker *walker) throw();           /* initialize */
void GroundEnemy_setAppearanceType(enemy::GroundEnemy *self, const char *appearance);
void GroundEnemy_setLeaveType(enemy::GroundEnemy *self, const char *leaving);
void GroundEnemy_createBehavior(enemy::GroundEnemy *self);                                   /* makes the behavior */
void GroundEnemy_deleteBehavior(enemy::GroundEnemy *self) throw();                           /* deletes it */
void GroundEnemy_enterMesh(enemy::GroundEnemy *self);                                   /* looks for its place on the mesh */
void GroundEnemy_startInitialState(enemy::GroundEnemy *self);                                   /* begins: appears or stands there */
s32 GroundEnemy_onHit(enemy::GroundEnemy *self, Entity *source, s32 shape, const Hit *hit);
void GroundEnemy_onTouch(enemy::GroundEnemy *self, Entity *other, s32 otherShape, s32 shape, const u128 *point);
void enemy_Drill_show(enemy::DrillPart *self, s32 shown, u8 restoresSize);         /* shows or hides a drill */

/* Puppet: game/models/puppet.h has the names in the comments */
void Puppet_construct(Puppet *self, Entity *owner, u128 position, u128 direction, const Octaword &model, const Octaword &motion);  /* construct */
void Puppet_destruct(Puppet *self) throw();                                       /* destruct */
void Puppet_disable(Puppet *self);                                               /* disable */
void Puppet_play(Puppet *self, const AnimClip *clip, u32 layer, s32 now);     /* play */
void Puppet_addShapes(Puppet *self, const Octaword *set);                          /* addShapes: shapes for hit tests and marks from a set */
void Puppet_addCollision(Puppet *self, const EnemyProfile *profile);                  /* addCollision: the set with the name of the type */
void Puppet_setCulling(Puppet *self, s32 on);                                       /* setCulling */
void Puppet_setDetailRange(Puppet *self, s32 level, f32 nearest, f32 farthest);         /* setDetailRange */
void Puppet_reserveEffects(Puppet *self, s32 count);                                    /* reserveSounds */
void Puppet_reserveSounds(Puppet *self, s32 count);                                    /* reserveEffects */
s32 Puppet_findMark(Puppet *self, const Octaword *mark);                          /* the number of a mark; -1: not there */
s32 Puppet_getMarkMatrix(Puppet *self, s32 mark, EnemyMatrix *out);                    /* where a mark is */
EnemyMatrix Puppet_markMatrixByName(Puppet *self, const Octaword &mark) throw();          /* the same by its name */
const Octaword *enemy_getCenterMarkName();                                                /* "mark_center": the middle of a model */
void Puppet_show(Puppet *self, s32 shown) throw();                            /* show */
s32 Puppet_isOnScreen(Puppet *self, s32 checksZone);                                /* isOnScreen */
s32 Puppet_replaceTextureNumber(Puppet *self, s32 texture, s32 other);                        /* replaceTextureNumber */
f32 getEnemyScale();                                                            /* the size of all enemies, a number of the debug menu */

/* the rope */
Model *Scene_createModel(void *scene, const Octaword &model, EnemyMatrix *place, s32) throw();
void Scene_deleteModel(void *scene, Model *item) throw();                       /* takes it out of the scene */
void *Model_getMarks(Model *item);                                           /* its marks */
s32 LocatorSet_getMatrixByName(void *marks, const Octaword *mark, EnemyMatrix *out);
void **getShapeFiles() throw();                                                 /* all sets of shapes and marks */
void ShapeFiles_applyTo(void **sets, const Octaword &set, Model *item) throw();
}

inline EnemyEntity::EnemyEntity(const char *className, s32 size, const Octaword &name, s32 kind) throw()
    : Entity(className, size, name, kind), system(this)
{
    getEnemyList()->append(this);
    ++enemyCount;
}

inline EnemyEntity::~EnemyEntity() throw()
{
    getEnemyList()->remove(this);
}

namespace enemy {
namespace zak_gnd {

/* Machine::setTracer without the store. A machine without a tracer gets one that does nothing. */
inline Tracer *tracerOrNone(Tracer *tracer)
{
    static Tracer nobody;
    return tracer ? tracer : &nobody;
}

}
}

/* EnemyProfile with the constructor of the game, which does nothing. */
struct OwnProfile : EnemyProfile {
    OwnProfile() throw();
};

/* A sequence of motions that a layer of a puppet plays (PuppetLayer in game/models/puppet.h). */
struct PuppetSequence {
    const void *clip, *nextClip;        /* 0: none */
    const void *clipRef, *nextClipRef;  /* the same for the other kind of list */
    u8 pad10[0x4C - 0x10];
};

/* Two members of a puppet that game/enemies/puppet.h leaves out. */
struct PuppetInScene {
    u8 pad00[0x18];
    void *scene;                        /* 0x18: in which it stands */
    u8 pad1C[0xD8 - 0x1C];
    PuppetSequence layers[2];           /* 0xD8 */
};

static inline void *sceneOf(Puppet *puppet) { return ((PuppetInScene *)puppet)->scene; }

static inline bool isSame(const Octaword &a, const Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

/* isSame with the name read from the object.
 * matching device: the second half of the wanted name is stored only after the first halves have been compared. */
static inline bool isSameNow(u128 low, const u128 &high, const Octaword &wanted, Octaword &copy)
{
    bool same = false;
    u128 lo = wanted.lo, hi = wanted.hi;
    copy.lo = lo;
    s32 first;
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(first) : "r"(equalWords(low, lo)), "m"(copy.hi));
    copy.hi = hi;
    if (first)
        same = sameName(high, hi);
    return same;
}

static inline bool isAmbush(const EnemyProfile &profile, const Octaword &type)
{
    return sameName(profile.ambush_type.lo, type.lo) && sameName(profile.ambush_type.hi, type.hi);
}

static inline bool hasOtherAmbush(const EnemyProfile &profile, const Octaword &type) { return !isAmbush(profile, type); }

/* isSame for the first one of a list of options.
 * matching device: the answer is cleared only after the first halves have been compared. */
static inline bool isSameFirst(const Octaword &a, const Octaword &b)
{
    u64 difference = nameDifference(a.lo, b.lo);
    s32 first, both;
    asm("sltiu %0,%2,1" : "=r"(first), "=r"(both) : "r"(difference));
    both = false;
    if (first)
        both = sameName(a.hi, b.hi) != 0;
    return (u8)both;
}

/* matching device: by value and by reference, so that both halves are read from the object. */
static inline bool isEmpty(u128 low, const u128 &high)
{
    return emptyName(low) && emptyName(high);
}

static inline f32 lengthOf(Floats v) { return __builtin_sqrtf(lengthSquared(v)); }

/*
 * Makes the enemy without a model: everything that is known from its type. scale is the size in three directions. It does nothing in the stage
 * until start of the part "enemy" has been called.
 */
EnemyEntity_default::EnemyEntity_default(const Octaword &name, const char *typeName, Vector where, Vector towards, Vector scale) throw()
    : EnemyEntity(enemy_classTag, sizeof(EnemyEntity_default), name, ENTITY_ENEMY), enemyPart(this), hangerPart(this),
      ownsProfile(false), ownsAmbush(false), fresh(true)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    enemyResources_use();
    const Octaword *kind = &type;
    type = EnemyType(typeName);
    direction = towards;
    const EnemyConfig *config = enemy_System_findConfigOrDefault(EnemyType(enemy_NAME_zak_gnd_nrm));
    EnemyProfile *profile = enemy_System_findProfileOrDefault(kind);
    for (s32 i = 0; i < 3; ++i) {
        if (!strncmp((const char *)&profile->move_option, groundEnemy_moveLetters[i], 3)) {
            self.movement = i;
            break;
        }
    }
    if (!strncmp((const char *)&profile->move_option, groundEnemy_moveLetterFly, 3)) {
        self.flies = true;
        self.height = getY(subtractQuads(where, enemy_dropToGround(&where)));
        if (self.height == 0.0f)
            self.height = 20.0f;
    } else {
        self.flies = false;
        self.height = 0.0f;
    }
    self.wantedHeight = self.height;
    self.followsGround = true;
    self.groundReach = 15.0f;
    position = where;
    self.rider.set(0);
    self.hanger = 0;

    enemy::MotionTable *motions;
    const Octaword *special = &profile->animation_sp_exdb;
    /* matching device: the name is read after the store above. */
    asm("" : "=m"(profile->animation_sp_exdb.lo) : "m"(self.hanger), "m"(profile->animation_sp_exdb.lo));
    if (isEmpty(profile->animation_sp_exdb.lo, profile->animation_sp_exdb.hi)) {
        motions = enemy_System_acquireAnimSequences(&profile->animation_exdb, 1);
    } else {
        motions = enemy_System_acquireAnimSequences(special, 0);
        enemy_System_findAnimStarts(motions, &profile->animation_exdb);
        enemy_System_findAnimStarts(motions, special);
    }
    ColorTable *colors = 0;
    const Octaword *colorName = &profile->clutanim_exdb;
    if (!isEmpty(profile->clutanim_exdb.lo, profile->clutanim_exdb.hi))
        colors = enemy_System_acquireClutSequences(colorName);
    model = profile->model_exdb;
    Vector size = { withW(scale, 1.0f) };
    self.scale = size;
    GroundEnemy_initialize(&self, this, &enemyPart, config, profile, 0, motions, colors, 0, 0, 0, 0);

    if (colors) {
        self.keyColors.initialize(groundEnemy_keyTexture, false, true);
        ClutAnimation_setClip(&self.keyColors, colors->get(COLORS_OF_KEY) + 2);
    }
    const Octaword *texture = &profile->clutanim_texture;
    if (!isEmpty(profile->clutanim_texture.lo, profile->clutanim_texture.hi)) {
        self.blinking.initialize((const char *)texture, false, false);
        ClutAnimation_setClip(&self.blinking, colors->get(COLORS_OF_LIGHTS));
    }
    self.leader = Octaword_fromText(0);
    self.unknown_150 = 0;
    self.root = Octaword_fromText(0);
    self.points = 0;
}

EnemyEntity_default::~EnemyEntity_default() throw()
{
    delete[] self.points;
    if (ownsProfile)
        delete self.profile;
    if (self.hanger)
        Scene_deleteModel(sceneOf(self.puppet), (Model *)self.hanger);
    GroundEnemy_deleteBehavior(&self);
    Puppet *puppet = self.puppet;
    if (puppet) {
        Puppet_destruct(puppet);
        operator delete(puppet);
    }
    enemy_System_releaseAnimSequences(self.motions);
    enemy_System_releaseClutSequences(self.colors);
    if (self.ambushTriangles)
        enemyPoints_releaseAreaTriangles((s32 *)self.ambushTriangles);
    enemyResources_release();
}

/* "enemy": see GroundEnemyPart; "monkey_hanger"; "finishblow": what has come off after the last hit (EnemyDebris). */
void *EnemyEntity_default::doQuery(u128 part)
{
    if (sameName(part, enemy_NAME_enemy))
        return &enemyPart;
    if (sameName(part, enemy_NAME_monkey_hanger))
        return &hangerPart;
    return nameDifference(part, enemy_NAME_finishblow) == 0 ? &self.debris : 0;
}

/* The texture with the color table that was filled last. matching device: the place of the slot is worked out in bytes. */
static inline s32 textureOf(const ClutSlot *slots, s32 current)
{
    return ((const ClutSlot *)((const u8 *)slots + ((u32)current << 3)))->texture;
}

/* Whether the option MONKEY gave no name. matching device: the address of the name is taken between the two tests. */
static inline bool hasNoMonkey(const EnemyEntity_default *enemy, const Octaword *&name)
{
    u128 low = enemy->self.monkey.lo;
    bool empty = false;
    s32 first = emptyNameAsm4(low);
    name = &enemy->self.monkey;
    if (first)
        empty = emptyNameAsm4(enemy->self.monkey.hi);
    return empty;
}

/* In the first frame the enemy finds the monkey of its option MONKEY, which is created together with it. */
void EnemyEntity_default::doPreDraw()
{
    if (fresh) {
        const Octaword *monkey;
        if (!hasNoMonkey(this, monkey))
            EntityHandle_assign((EntityHandle *)&self.rider, entities_find(monkey));
    }
    Puppet *puppet = self.puppet;
    u128 size = self.scale;
    f32 factor = getEnemyScale();
    const ClutAnimation *colors = &self.keyColors;      /* matching device: only the number of the slot is read through it. */
    puppet->scale = scaleQuad(size, factor);
    if (self.keyColors.ready) {
        s32 texture = self.keyColors.source;
        Puppet_replaceTextureNumber(self.puppet, texture, textureOf(self.keyColors.slots, colors->current));
    }
    colors = &self.blinking;
    if (self.blinking.ready) {
        s32 texture = self.blinking.source;
        Puppet_replaceTextureNumber(self.puppet, texture, textureOf(self.blinking.slots, colors->current));
    }
    if (self.puppet)
        position = self.puppet->position;
    self.machine.process->preDraw(&self.machine);
}

/* Acts on others only where the stage is in use. */
void EnemyEntity_default::doInteract()
{
    if (self.puppet->zoneState)
        self.machine.process->interact(&self.machine);
}

/*
 * One frame. An enemy in a part of the stage that is not in use stands still, unless it is dead or updatesUnseen is set. Enemies with the name
 * "enemy_noname", those of a manager, go away when the player leaves them behind: 300 units away and out of sight for 3 seconds.
 */
void EnemyEntity_default::doUpdate()
{
    Octaword noname;
    if (isSameNow(name.lo, name.hi, enemy_NAME_enemy_noname, noname)) {
        if (lengthOf(subtract(getPlayer()->position, self.puppet->position)) > 300.0f && !Puppet_isOnScreen(self.puppet, 1)) {
            self.lostTime -= game_pictureTime;
            if (self.lostTime < 0.0f) {
                EnemyInterface *part = &enemyPart;
                part->remove(true);
            }
        } else {
            self.lostTime = 3.0f;
        }
    }
    if (self.life <= 0.0f || self.puppet->zoneState) {
        ClutAnimation *colors = &self.keyColors;
        if (self.keyColors.ready) {
            self.keyColors.share = self.keys[0].spinner.pulse;
            ClutAnimation_update(colors);
        }
        colors = &self.blinking;
        if (self.blinking.ready)
            ClutAnimation_update(colors);
        self.machine.process->update(&self.machine);
    } else if (self.updatesUnseen) {
        self.machine.process->update(&self.machine);
    }
    fresh = false;
}

static inline s32 passHit(enemy::GroundEnemy *self, Entity *source, const s32 &shape, const Hit *hit)
{
    return GroundEnemy_onHit(self, source, shape, hit);
}

s32 EnemyEntity_default::doOnHit(Entity *source, s32 shape, const Hit *hit)
{
    return passHit(&self, source, shape, hit);
}

void EnemyEntity_default::doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    GroundEnemy_onTouch(&self, other, otherShape, shape, &point);
}

/* "target0", "snap": the middle of the model, for those who aim at it. */
bool EnemyEntity_default::doGetMatrix(u128 point, Matrix *out)
{
    if (sameName(point, enemy_NAME_target0) || sameName(point, enemy_NAME_snap)) {
        *(EnemyMatrix *)out = self.center;
        return true;
    }
    return false;
}

void EnemyEntity_default::doOnKill()
{
    Puppet_disable(self.puppet);
}

/* ---- the part "enemy" ---- */

/* The number of the present state: enemy->self.machine.state->getId().
 * matching device: the pointer to the state is loaded twice, once for its table of virtual functions and once for the call. */
static inline s32 presentState(EnemyEntity_default *enemy)
{
    typedef s32 (*GetId)(enemy::zak_gnd::State *);
    enemy::zak_gnd::State *volatile *place = &enemy->self.machine.state;
    enemy::zak_gnd::State *first = *place;
    enemy::zak_gnd::State *state = *place;
    const GetId *table = *(const GetId *volatile *)first;
    return table[2](state);
}

s32 GroundEnemyPart::getReturnCode()
{
    return 0;
}

const Octaword *GroundEnemyPart::getType()
{
    return &owner->type;
}

OwnProfile::OwnProfile() throw()
{
}

/* The settings of this enemy alone. All enemies of a type share the row of the table, until an option changes one of them. */
inline EnemyProfile *GroundEnemyPart::changeProfile()
{
    if (!owner->ownsProfile) {
        EnemyProfile *copy = new OwnProfile;
        memcpy(copy, owner->self.profile, sizeof(EnemyProfile));
        EnemyEntity_default *enemy = owner;
        enemy->self.profile = copy;
        enemy->ownsProfile = true;
    }
    return owner->self.profile;
}

/* Takes one option, whatever count says. The options are listed at the class. */
void GroundEnemyPart::setOptions(s32 count, const EnemyOption *option)
{
    EnemyType name(option->name);
    for (s32 i = 0; i < count; ++i) {}
    if (isSameFirst(name, EnemyType(enemy_NAME_appearance_type))) {
        GroundEnemy_setAppearanceType(&owner->self, option->value);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_leave_type))) {
        GroundEnemy_setLeaveType(&owner->self, option->value);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_walk_velocity))) {
        changeProfile()->walk_velocity = atoff(option->value);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_jump_stride))) {
        changeProfile()->jump_stride = atoff(option->value);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_enter_stride))) {
        changeProfile()->enter_stride = atoff(option->value);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_ambush_type))) {
        EnemyProfile *profile = changeProfile();
        profile->ambush_type = EnemyType(option->value);
        profile->idle_option = EnemyType(D_006A6644);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_TARGET))) {
        StagePoint *point = PlaceholderTable_find(stagePlaceholders, EnemyType(option->value));
        owner->self.landingPoint = point->position;
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_AMBUSH_NAV2))) {
        EnemyEntity_default *enemy = owner;
        if (!enemy->ownsAmbush) {
            enemy->self.ambushTriangles = (NavTriangle **)enemyPoints_acquireAreaTriangles(option->value, &enemy->self.ambushTriangleCount);
            owner->ownsAmbush = true;
        }
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_FIT_HEIGHT))) {
        owner->self.height = atoff(option->value);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_MONKEY))) {
        owner->self.monkey = EnemyType(option->value);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_ROOT_TAG2))) {
        owner->self.root = EnemyType(option->value);
        owner->self.unknown_150 = 1;
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_LEADER))) {
        owner->self.leader = EnemyType(option->value);
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_MODEL)))
        owner->model = EnemyType(option->value);
}

void GroundEnemyPart::setGenerator(void *generator)
{
    owner->self.generator = generator;
}

void GroundEnemyPart::setListener(void *listener)
{
    owner->self.listener = listener;
}

void *GroundEnemyPart::getListener()
{
    return owner->self.listener;
}

bool GroundEnemyPart::skipAppearance()
{
    GroundEnemy_enterMesh(&owner->self);
    return true;
}

/*
 * Called once, after the options. Makes the model, finds the triangle of the mesh where the enemy stands, makes the behavior and brings the state
 * machine to its first real state: Appearance or Idle. With ROOT_TAG it also collects the points of its march.
 */
void GroundEnemyPart::start()
{
    Puppet *puppet = (Puppet *)operator new(sizeof(Puppet));
    u128 position = owner->position;
    Octaword text = Octaword_fromText(0);
    Puppet_construct(puppet, owner, position, owner->direction, owner->model, text);
    Puppet_play(puppet, owner->self.motions->get(enemy::MOTION_INIT), 0, 1);
    puppet->stopped = false;
    puppet->playsEvents = true;
    Puppet_addShapes(puppet, &owner->self.profile->mark_sensor);
    EnemyProfile *profile = owner->self.profile;
    if (profile->wall_collision)
        Puppet_addCollision(puppet, profile);
    Puppet_setCulling(puppet, 1);
    Puppet_setDetailRange(puppet, 0, 0.0f, 1000.0f);
    puppet->attributes = enemy_System_getAnimAttributeTable();
    Puppet_reserveEffects(puppet, 2);
    Puppet_reserveSounds(puppet, 2);
    puppet->adaptsInterval = true;
    puppet->hasShadow = false;
    puppet->rests = false;
    owner->self.centerMark = Puppet_findMark(puppet, enemy_getCenterMarkName());
    if (owner->self.centerMark < 0)
        owner->self.centerMark = 0;

    NavTriangle *triangle = 0;
    EnemyMatrix center;
    Puppet_getMarkMatrix(puppet, owner->self.centerMark, &center);
    Floats base = (Floats)puppet->position.quad;
    Floats offset = __builtin_mips5900_vsub(15, (Floats)center.row[3].quad, base, (Floats)center.row[3].quad);
    EnemyEntity_default *enemy = owner;
    puppet->rests = true;
    enemy->self.puppet = puppet;
    enemy->self.centerOffset = offset;
    if (!enemy->self.flies)
        enemy->self.height = 0.0f;

    /* The ones with "spawn" and those that jump in are not on the mesh yet. */
    text = enemy_NAME_spawn;
    /* matching device: a struct of one byte keeps the answer in a byte. */
    struct {
        bool yes;
    } standsOnMesh = { hasOtherAmbush(*enemy->self.profile, text) && enemy->self.appearance != enemy::GroundEnemy::APPEARS_WITH_JUMP };
    if (standsOnMesh.yes) {
        triangle = NavGraph_findTriangle(navGraph_enemies, enemy->position);
        if (triangle) {
            Vector point;
            Vector *start = &point;     /* matching device: the address before the copy. */
            *start = owner->position;
            NavWalker_start(&owner->walker, triangle, start, 5.0f);
            EnemyEntity_default *placed = owner;
            Octaword part = Octaword_fromText(NavTriangle_getAreaName(triangle));
            placed->self.place = part;
        }
    }
    EnemyEntity_default *landing = owner;
    {
        NameTable *properties = getStageValues();
        Octaword key = enemy_NAME_enemy_landing_point;
        Variables_getText(&text, properties, &key);     /* no text here: its first half is the place as a vector */
    }
    EnemyEntity_default *placed = owner;
    /* matching device: written through a union, so that the two others are stored after it. */
    union Place {
        u128 point;
    };
    ((Place *)&landing->self.landingPoint)->point = text.lo;
    placed->self.walker = &placed->walker;
    placed->self.triangle = triangle;
    GroundEnemy_createBehavior(&placed->self);
    EnemyEntity_default *logged = owner;
    logged->self.machine.tracer = enemy::zak_gnd::tracerOrNone(&logged->log);
    owner->self.machine.dispatch(enemy::zak_gnd::EVENT_RESET);

    if (!isEmpty(owner->self.root.lo, owner->self.root.hi)) {
        u128 tag = owner->self.root.lo;
        owner->self.pointCount = enemy_System_countPlaces(&tag);
        owner->self.points = new StagePoint *[owner->self.pointCount];
        /* matching device: read as a vector, so that the list is stored before. */
        u128 sameTag = (u128)*(const m2c_ee_v4si *)&owner->self.root.lo;
        enemy_System_collectPlaces(&sameTag, owner->self.points, 1);
    }
    GroundEnemy_startInitialState(&owner->self);
}

/*
 * Takes the enemy out of the stage: hides it, sets the flag of the area that has its name, so that scripts can see that it is gone, and tells the
 * producer that made it. kill: the object ends as well.
 */
void GroundEnemyPart::remove(bool kill)
{
    Puppet_show(owner->self.puppet, 0);
    Variables_setNumber(getAreaValues(), &owner->name, 1);
    GeneratorInterface *generator = (GeneratorInterface *)owner->self.generator;
    if (generator)
        generator->removeOne();
    if (kill) {
        Entity_kill(owner);
        asm("");    /* matching device: returns here itself, without a jump into Entity_kill. */
    }
}

/* Makes it attack now, if its state allows it. kind is kept in attackKind, but the state Attack only clears it. */
void GroundEnemyPart::attack(s32 kind)
{
    owner->self.attackKind = kind;
    owner->self.machine.dispatch(enemy::zak_gnd::EVENT_ATTACK);
}

/* true: somebody else moves the enemy now (state Puppet): its own motions stop and its drills are shown in full size. false: it begins anew. */
void GroundEnemyPart::hold(bool held)
{
    if (held) {
        if (presentState(owner) != enemy::zak_gnd::STATE_PUPPET) {
            PuppetInScene *puppet = (PuppetInScene *)owner->self.puppet;
            puppet->layers[0].clip = puppet->layers[0].nextClip = 0;
            puppet->layers[0].clipRef = puppet->layers[0].nextClipRef = 0;
            puppet->layers[1].clip = puppet->layers[1].nextClip = 0;
            puppet->layers[1].clipRef = puppet->layers[1].nextClipRef = 0;
            enemy_Drill_show(&owner->self.drills[0], 1, 1);
            enemy_Drill_show(&owner->self.drills[1], 1, 1);
            owner->self.usesSpecialAttack = true;
            owner->self.machine.dispatch(enemy::zak_gnd::EVENT_PUPPET);
        }
    } else if (presentState(owner) == enemy::zak_gnd::STATE_PUPPET) {
        owner->self.usesSpecialAttack = false;
        owner->self.machine.dispatch(enemy::zak_gnd::EVENT_RESET);
    }
}

bool GroundEnemyPart::isHeld()
{
    return presentState(owner) == enemy::zak_gnd::STATE_PUPPET;
}

Puppet *GroundEnemyPart::getPuppet()
{
    return owner->self.puppet;
}

const Octaword *GroundEnemyPart::getPlace()
{
    return &owner->self.place;
}

/* The enemy notices the player at once. Has an effect only once, until it is idle again. */
void GroundEnemyPart::encounter()
{
    if (!owner->self.wasAlerted) {
        owner->self.machine.dispatch(enemy::zak_gnd::EVENT_ENCOUNTER);
        owner->self.wasAlerted = true;
    }
}

/* An enemy with the option LEADER copies the points of its leader with it. */
void *GroundEnemyPart::getMembers(s32 *count)
{
    *count = owner->self.pointCount;
    return owner->self.points;
}

s32 GroundEnemyPart::getMemberCount()
{
    return owner->self.unknown_150;
}

/* ---- the part "monkey_hanger" ---- */

/* A monkey takes hold: the rope appears at its mark below the enemy. */
void GroundHangerPart::attach(Entity *monkey)
{
    owner->self.rider.set(monkey);
    Puppet *puppet = owner->self.puppet;
    EnemyType rope(groundEnemy_ropeModel);
    EnemyEntity_default *enemy = owner;
    EnemyMatrix place = Puppet_markMatrixByName(puppet, EnemyType(enemy_NAME_mark_apehanger));
    enemy->self.hanger = Scene_createModel(sceneOf(puppet), rope, &place, 0);
    ShapeFiles_applyTo(getShapeFiles(), rope, (Model *)owner->self.hanger);
}

void GroundHangerPart::detach()
{
    owner->self.rider.set(0);
    *((u8 *)owner->self.hanger + 0x30) = 0;     /* the model is not drawn any more */
}

/* Where a mark is. */
static inline EnemyMatrix placeOf(void *marks, const Octaword &mark)
{
    EnemyMatrix place;
    LocatorSet_getMatrixByName(marks, &mark, &place);
    return place;
}

/* The end of the rope; without a rope the middle of the enemy. */
void GroundHangerPart::getPlace(EnemyMatrix *out)
{
    if (owner->self.hanger) {
        *out = placeOf(Model_getMarks((Model *)owner->self.hanger), EnemyType(enemy_NAME_mark_ape));
    } else {
        *out = owner->self.center;
    }
}

/* A walker that is not on the mesh. */
NavWalker::NavWalker() throw() : triangle(0)
{
}

inline EnemyLink::EnemyLink() throw() : previous(0), next(0)
{
}
