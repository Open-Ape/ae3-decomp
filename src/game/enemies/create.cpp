/*
 * Makes enemies: EnemyEntity_create turns the name of a type into an object. Here are also the objects themselves (what an enemy is as an entity), the
 * parts by which others know them, and everything that the state machines need once: the first states, the tracers, the log.
 *
 * The objects are described in enemy_entity.h, the states in the headers <enemy>_states.h.
 */
#include "game/enemies/puppet.h"
#include "game/enemies/enemy_entity.h"
#include "game/enemies/gnd_states.h"
#include "game/enemies/gunpod_states.h"
#include "game/enemies/hit_level_states.h"
#include "game/enemies/rider_states.h"
#include "game/enemies/shield_states.h"
#include "game/enemies/state_machine_code.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

extern "C" {
/* names of parts */
extern const u128 enemy_NAME_enemy_system;
extern const u128 enemy_NAME_enemy;
extern const u128 enemy_NAME_generator;
extern const u128 enemy_NAME_enemy_elephant;
extern const u128 enemy_NAME_monkey_ride;
extern const u128 enemy_NAME_Trigger;
extern const u128 enemy_NAME_enemy_powloader;
extern const u128 enemy_NAME_enemy_shield;
extern const u128 enemy_NAME_enemy_butanko;
extern const u128 enemy_NAME_enemy_thief;
extern const u128 enemy_NAME_enemy_camera;

/* names of options; each of the four functions that compare them has its own */
extern const simd::Octaword enemy_NAME_GEN_PARAM, enemy_NAME_GEN_TARGET;
extern const simd::Octaword enemy_NAME_GEN_PARAM2, enemy_NAME_GEN_TARGET2;
extern const simd::Octaword enemy_NAME_GEN_PARAM3, enemy_NAME_GEN_TARGET3, enemy_NAME_AMBUSH_NAV, enemy_NAME_ROOT_TAG;
extern const simd::Octaword enemy_NAME_GEN_PARAM4, enemy_NAME_GEN_TARGET4;

/* the original names of the events and states, for the log */
extern const char *zak_sky_nrm_eventNames[];
extern const char *zak_sky_nrm_stateNames[];
extern const char *zak_gnd_eventNames[];
extern const char *zak_gnd_stateNames[];
extern const char *zak_btk_eventNames[];
extern const char *zak_btk_stateNames[];
extern const char *zak_kiz_eventNames[];
extern const char *zak_kiz_stateNames[];
extern const char *zak_zou_eventNames[];
extern const char *zak_zou_stateNames[];
extern const char *zak_gen_eventNames[];
extern const char *zak_gen_stateNames[];
extern const char *zak_srb_nrm_eventNames[];
extern const char *zak_srb_nrm_stateNames[];
extern const char *zak_ape_ufo_eventNames[];
extern const char *zak_ape_ufo_stateNames[];
extern const char *zak_pow_eventNames[];
extern const char *zak_pow_stateNames[];
extern const char *shield_eventNames[];
extern const char *shield_stateNames[];
extern const char *zak_shi_eventNames[];
extern const char *zak_shi_stateNames[];
extern const char *zak_dro_eventNames[];
extern const char *zak_dro_stateNames[];

extern const char enemy_classTag[];           /* "Enemy": the class of all enemies */
extern s32 enemyCount;                  /* how many enemies below EnemyEntity there are */

/* Every enemy uses the tables of the settings and motions; with the last one they go. */
void enemyResources_use() throw();
void enemyResources_release() throw();

simd::Octaword Octaword_fromText(const char *) throw();
void Entity_kill(Entity *self);
void EnemyGenerator_request(void *generator, s32 count);     /* EnemyGenerator: so many enemies are to come */
s32 *enemyPoints_acquireAreaTriangles(const char *name, s32 *count);   /* the triangles of the stage with this name */
u128 quadword_fromText(const char *text);               /* a name of up to 15 letters */
extern void *stagePlaceholders;                            /* the named points of the stage */
StagePoint *PlaceholderTable_find(void *points, const simd::Octaword &name);

s32 strcmp(const char *, const char *);
void EnemyEntity_default_construct(Entity *self, const simd::Octaword &name, const char *type, simd::Vector position, simd::Vector direction,
                                   simd::Vector scale);
}

/* What the first thing is that a line through the stage meets. */
struct GroundHit {
    simd::Vector point;
    u8 pad10[0x2C - 0x10];
    bool found;                         /* 0x2C */
};
extern "C" void LineHit_construct(GroundHit *out, simd::Floats start, simd::Floats end, s32 options, Entity *without, s32 kinds);

static inline bool isSame(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

/* isSame for the last one of two options.
 * matching device: the second half of the name is copied only after the first halves have been compared. */
static inline bool isSameLast(const simd::Octaword &a, const simd::Octaword &option, simd::Octaword &copy)
{
    u128 low = option.lo;
    u128 high = option.hi;
    copy.lo = low;
    u128 packed;
    asm("pceqw %0,%1,%2; ppach %0,$0,%0" : "=r"(packed) : "r"(a.lo), "r"(low));
    u64 different;
    asm("nor %0,$0,%1" : "=r"(different) : "r"(packed));
    s32 same;
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(different));
    asm("" : "+r"(high) : "r"(same), "m"(copy.lo));
    copy.hi = high;
    return same && sameName(a.hi, copy.hi);
}

inline EnemyEntity::EnemyEntity(const char *className, s32 size, const simd::Octaword &name, s32 kind) throw()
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
namespace zak_sky_nrm { ENEMY_SET_TRACER_INLINE }
namespace zak_srb_nrm { ENEMY_SET_TRACER_INLINE }
namespace zak_ape_ufo { ENEMY_SET_TRACER_INLINE }
}

namespace enemy {

inline GroundGeneratorMachine::GroundGeneratorMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* Zak_gen_nrm, which lets other enemies come out of its body. */
EnemyEntity_zak_gen_nrm::EnemyEntity_zak_gen_nrm(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : Entity(enemy_classTag, sizeof(EnemyEntity_zak_gen_nrm), name, ENTITY_ENEMY), enemyPart(this), generatorPart(this)
{
    fresh = true;
    enemyResources_use();
    type = EnemyType(typeName);
    position = where;
    machine.self.initialize(this, name, type, where, direction, scale);
}

EnemyEntity_zak_gen_nrm::~EnemyEntity_zak_gen_nrm() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_gen_nrm::query(u128 part)
{
    if (sameName(part, enemy_NAME_enemy))
        return &enemyPart;
    return nameDifference(part, enemy_NAME_generator) == 0 ? &generatorPart : 0;
}

void EnemyEntity_zak_gen_nrm::onTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_gen_nrm::onHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_gen_nrm::preDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    position = machine.self.puppet->position;
    machine.preDraw();
}

void EnemyEntity_zak_gen_nrm::interact()
{
    machine.interact();
}

void EnemyEntity_zak_gen_nrm::update()
{
    machine.update();
}

namespace enemy {

inline SkyGeneratorMachine::SkyGeneratorMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* Zak_gen_sky, which flies and drops other enemies. */
EnemyEntity_zak_gen_sky::EnemyEntity_zak_gen_sky(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : Entity(enemy_classTag, sizeof(EnemyEntity_zak_gen_sky), name, ENTITY_ENEMY), enemyPart(this), generatorPart(this)
{
    fresh = true;
    enemyResources_use();
    type = EnemyType(typeName);
    position = where;
    machine.self.initialize(this, name, type, where, direction, scale);
}

EnemyEntity_zak_gen_sky::~EnemyEntity_zak_gen_sky() throw()
{
    machine.self.releasePoints();
    enemyResources_release();
}

void *EnemyEntity_zak_gen_sky::query(u128 part)
{
    if (sameName(part, enemy_NAME_enemy))
        return &enemyPart;
    return nameDifference(part, enemy_NAME_generator) == 0 ? &generatorPart : 0;
}

void EnemyEntity_zak_gen_sky::onTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_gen_sky::onHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_gen_sky::preDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    position = machine.self.puppet->position;
    machine.preDraw();
}

void EnemyEntity_zak_gen_sky::interact()
{
    machine.interact();
}

void EnemyEntity_zak_gen_sky::update()
{
    machine.update();
}

namespace enemy {

inline ElephantMachine::ElephantMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* The elephants zak_zou_nrm and zak_zou_man. */
EnemyEntity_zak_zou_nrm::EnemyEntity_zak_zou_nrm(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : Entity(enemy_classTag, sizeof(EnemyEntity_zak_zou_nrm), name, ENTITY_ENEMY), elephantPart(this), ridePart(this)
{
    fresh = true;
    enemyResources_use();
    type = EnemyType(typeName);
    position = where;
    machine.self.initialize(this, name, type, where, direction, scale);
    machine.process = &machine.self;
    machine.process->start(&machine);
}

EnemyEntity_zak_zou_nrm::~EnemyEntity_zak_zou_nrm() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_zou_nrm::query(u128 part)
{
    if (sameName(part, enemy_NAME_enemy_elephant))
        return &elephantPart;
    if (sameName(part, enemy_NAME_monkey_ride))
        return &ridePart;
    if (sameName(part, enemy_NAME_Trigger))
        return &triggerPart;
    return machine.self.query(part);
}

bool EnemyEntity_zak_zou_nrm::getMatrix(u128 point, Matrix *out)
{
    enemy::zak_zou::Machine *running = &machine;
    return machine.self.getMatrix(running, point, out);
}

void EnemyEntity_zak_zou_nrm::onTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_zou_nrm::onHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_zou_nrm::preDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    position = machine.self.puppet->position;
    machine.preDraw();
    triggerPart.on = machine.self.triggered;
}

void EnemyEntity_zak_zou_nrm::interact()
{
    machine.interact();
}

void EnemyEntity_zak_zou_nrm::update()
{
    machine.update();
}

namespace enemy {

inline PowerLoaderMachine::PowerLoaderMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* Zak_pow_nrm, the walking machine that a monkey drives. */
EnemyEntity_zak_pow_nrm::EnemyEntity_zak_pow_nrm(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : EnemyEntity(enemy_classTag, sizeof(EnemyEntity_zak_pow_nrm), name, ENTITY_ENEMY), powerLoaderPart(this), ridePart(this)
{
    fresh = true;
    enemyResources_use();
    type = EnemyType(typeName);
    position = where;
    machine.self.initialize(this, name, type, where, direction, scale);
    machine.process = &machine.self;
    machine.process->start(&machine);
}

EnemyEntity_zak_pow_nrm::~EnemyEntity_zak_pow_nrm() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_pow_nrm::doQuery(u128 part)
{
    if (sameName(part, enemy_NAME_enemy_powloader))
        return &powerLoaderPart;
    if (sameName(part, enemy_NAME_monkey_ride))
        return &ridePart;
    return machine.self.query(part);
}

bool EnemyEntity_zak_pow_nrm::doGetMatrix(u128 point, Matrix *out)
{
    enemy::zak_pow::Machine *running = &machine;
    return machine.self.getMatrix(running, point, out);
}

void EnemyEntity_zak_pow_nrm::doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_pow_nrm::doOnHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_pow_nrm::doPreDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    enemy::PowerLoaderMachine *running = &machine;
    if (!machine.self.alive) {
        Entity_kill(this);
        return;
    }
    position = machine.self.puppet->position;
    running->preDraw();
}

void EnemyEntity_zak_pow_nrm::doInteract()
{
    machine.interact();
}

void EnemyEntity_zak_pow_nrm::doUpdate()
{
    if (fresh)
        meetPlayer();
    machine.update();
}

namespace enemy {

inline ShieldRobotMachine::ShieldRobotMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* Zak_shi_nrm, the robot with an electric shield. */
EnemyEntity_zak_shi_nrm::EnemyEntity_zak_shi_nrm(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : EnemyEntity(enemy_classTag, sizeof(EnemyEntity_zak_shi_nrm), name, ENTITY_ENEMY), enemyPart(this), shieldPart(this)
{
    fresh = true;
    enemyResources_use();
    type = EnemyType(typeName);
    position = where;
    machine.self.initialize(this, name, type, where, direction, scale);
    machine.process = &machine.self;
    machine.process->start(&machine);
}

EnemyEntity_zak_shi_nrm::~EnemyEntity_zak_shi_nrm() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_shi_nrm::doQuery(u128 part)
{
    if (sameName(part, enemy_NAME_enemy))
        return &enemyPart;
    return nameDifference(part, enemy_NAME_enemy_shield) == 0 ? &shieldPart : 0;
}

bool EnemyEntity_zak_shi_nrm::doGetMatrix(u128 point, Matrix *out)
{
    enemy::zak_shi::Machine *running = &machine;
    return machine.self.getMatrix(running, 0, point, out);
}

void EnemyEntity_zak_shi_nrm::doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_shi_nrm::doOnHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_shi_nrm::doPreDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    enemy::ShieldRobotMachine *running = &machine;
    if (!machine.self.alive) {
        Entity_kill(this);
        return;
    }
    position = machine.self.puppet->position;
    running->preDraw();
}

void EnemyEntity_zak_shi_nrm::doInteract()
{
    machine.interact();
}

void EnemyEntity_zak_shi_nrm::doUpdate()
{
    machine.update();
}

namespace enemy {

inline ButankoMachine::ButankoMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* The pigs zak_btk_nrm, zak_btk_hlm and zak_btk_bak. */
EnemyEntity_zak_btk_nrm::EnemyEntity_zak_btk_nrm(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : EnemyEntity(enemy_classTag, sizeof(EnemyEntity_zak_btk_nrm), name, ENTITY_ENEMY), butankoPart(this)
{
    fresh = true;
    enemyResources_use();
    type = EnemyType(typeName);
    position = where;
    machine.self.initialize(this, name, type, where, direction, scale);
    machine.process = &machine.self;
    machine.process->start(&machine);
}

EnemyEntity_zak_btk_nrm::~EnemyEntity_zak_btk_nrm() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_btk_nrm::doQuery(u128 part)
{
    if (sameName(part, enemy_NAME_enemy_butanko))
        return &butankoPart;
    return machine.self.query(part);
}

bool EnemyEntity_zak_btk_nrm::doGetMatrix(u128 point, Matrix *out)
{
    enemy::zak_btk::Machine *running = &machine;
    return machine.self.getMatrix(running, 0, point, out);
}

void EnemyEntity_zak_btk_nrm::doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_btk_nrm::doOnHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_btk_nrm::doPreDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    enemy::ButankoMachine *running = &machine;
    if (!machine.self.alive) {
        Entity_kill(this);
        return;
    }
    position = machine.self.puppet->position;
    running->preDraw();
}

void EnemyEntity_zak_btk_nrm::doInteract()
{
    if (!fresh)
        machine.interact();
}

void EnemyEntity_zak_btk_nrm::doUpdate()
{
    if (!fresh)
        machine.update();
}

namespace enemy {

inline ThiefMachine::ThiefMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* The thieves zak_dro_yel, zak_dro_gre and zak_dro_red. */
EnemyEntity_zak_dro_yel::EnemyEntity_zak_dro_yel(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : EnemyEntity(enemy_classTag, sizeof(EnemyEntity_zak_dro_yel), name, ENTITY_ENEMY), thiefPart(this)
{
    fresh = true;
    enemyResources_use();
    type = EnemyType(typeName);
    position = where;
    machine.self.initialize(this, name, type, where, direction, scale);
    machine.process = &machine.self;
    machine.process->start(&machine);
}

EnemyEntity_zak_dro_yel::~EnemyEntity_zak_dro_yel() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_dro_yel::doQuery(u128 part)
{
    if (sameName(part, enemy_NAME_enemy_thief))
        return &thiefPart;
    return machine.self.query(part);
}

bool EnemyEntity_zak_dro_yel::doGetMatrix(u128 point, Matrix *out)
{
    enemy::zak_dro::Machine *running = &machine;
    return machine.self.getMatrix(running, 0, point, out);
}

void EnemyEntity_zak_dro_yel::doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_dro_yel::doOnHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_dro_yel::doPreDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    enemy::ThiefMachine *running = &machine;
    if (!machine.self.alive) {
        Entity_kill(this);
        return;
    }
    position = machine.self.puppet->position;
    running->preDraw();
}

void EnemyEntity_zak_dro_yel::doInteract()
{
    machine.interact();
}

void EnemyEntity_zak_dro_yel::doUpdate()
{
    machine.update();
}

namespace enemy {

inline CameraMachine::CameraMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* The flying cameras zak_kiz_cam and zak_kiz_lgt. */
EnemyEntity_zak_kiz_cam::EnemyEntity_zak_kiz_cam(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : Entity(enemy_classTag, sizeof(EnemyEntity_zak_kiz_cam), name, ENTITY_ENEMY), cameraPart(this)
{
    fresh = true;
    enemyResources_use();
    type = EnemyType(typeName);
    position = where;
    machine.self.initialize(this, name, type, where, direction, scale);
    machine.process = &machine.self;
    machine.process->start(&machine);
}

EnemyEntity_zak_kiz_cam::~EnemyEntity_zak_kiz_cam() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_kiz_cam::query(u128 part)
{
    if (sameName(part, enemy_NAME_enemy_camera))
        return &cameraPart;
    return machine.self.query(part);
}

bool EnemyEntity_zak_kiz_cam::getMatrix(u128 point, Matrix *out)
{
    enemy::zak_kiz::Machine *running = &machine;
    return machine.self.getMatrix(running, 0, point, out);
}

void EnemyEntity_zak_kiz_cam::onTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_kiz_cam::onHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_kiz_cam::preDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    enemy::CameraMachine *running = &machine;
    if (!machine.self.alive) {
        Entity_kill(this);
        return;
    }
    position = machine.self.puppet->position;
    running->preDraw();
}

void EnemyEntity_zak_kiz_cam::interact()
{
    machine.interact();
}

void EnemyEntity_zak_kiz_cam::update()
{
    machine.update();
}

namespace enemy {

MonkeyRobotMachine::MonkeyRobotMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* Zak_srb_nrm, the robot with a monkey in it. */
EnemyEntity_zak_srb_nrm::~EnemyEntity_zak_srb_nrm() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_srb_nrm::query(u128 part)
{
    return machine.self.query(part);
}

bool EnemyEntity_zak_srb_nrm::getMatrix(u128 point, Matrix *out)
{
    enemy::zak_srb_nrm::Machine *running = &machine;
    return machine.self.getMatrix(running, 0, point, out);
}

void EnemyEntity_zak_srb_nrm::onTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_srb_nrm::onHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_srb_nrm::preDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    position = machine.self.puppet->position;
    machine.preDraw();
}

void EnemyEntity_zak_srb_nrm::interact()
{
    machine.interact();
}

void EnemyEntity_zak_srb_nrm::update()
{
    machine.update();
}

namespace enemy {

MonkeyUfoMachine::MonkeyUfoMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* Zak_ape_ufo, a monkey in a flying saucer. */
EnemyEntity_zak_ape_ufo::~EnemyEntity_zak_ape_ufo() throw()
{
    enemyResources_release();
}

void *EnemyEntity_zak_ape_ufo::query(u128 part)
{
    return machine.self.query(part);
}

bool EnemyEntity_zak_ape_ufo::getMatrix(u128 point, Matrix *out)
{
    enemy::zak_ape_ufo::Machine *running = &machine;
    return machine.self.getMatrix(running, 0, point, out);
}

void EnemyEntity_zak_ape_ufo::onTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_zak_ape_ufo::onHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_zak_ape_ufo::preDraw()
{
    if (fresh) {
        meetPlayer();
        fresh = false;
    }
    enemy::MonkeyUfoMachine *running = &machine;
    if (!machine.self.alive) {
        Entity_kill(this);
        return;
    }
    position = machine.self.puppet->position;
    running->preDraw();
}

void EnemyEntity_zak_ape_ufo::interact()
{
    machine.interact();
}

void EnemyEntity_zak_ape_ufo::update()
{
    machine.update();
}

namespace enemy {

SkyEnemyMachine::SkyEnemyMachine() throw()
    : self(this)
{
    s32 *&depth = log.depth;    /* matching device: the address of the member before its value. */
    depth = &self.logDepth;
    setTracer(&log);
}

} // namespace enemy

/* The enemy with the settings zak_sky_nrm; its type is called "base". */
EnemyEntity_base::~EnemyEntity_base() throw()
{
    enemyResources_release();
}

void *EnemyEntity_base::doQuery(u128 part)
{
    return machine.self.query(part);
}

bool EnemyEntity_base::doGetMatrix(u128 point, Matrix *out)
{
    enemy::zak_sky_nrm::Machine *running = &machine;
    return machine.self.getMatrix(running, 0, point, out);
}

void EnemyEntity_base::doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    machine.onTouch(other, otherShape, shape, point);
}

s32 EnemyEntity_base::doOnHit(Entity *source, s32 shape, const Hit *hit)
{
    return machine.onHit(source, shape, hit);
}

void EnemyEntity_base::doPreDraw()
{
    if (fresh) {
        machine.self.findLeader();
        meetPlayer();
        fresh = false;
    }
    enemy::SkyEnemyMachine *running = &machine;
    if (!machine.self.alive) {
        Entity_kill(this);
        return;
    }
    position = machine.self.puppet->position;
    running->preDraw();
}

void EnemyEntity_base::doInteract()
{
    machine.interact();
}

void EnemyEntity_base::doUpdate()
{
    machine.update();
}

/* The list of all enemies. */
EnemyLink *EnemyList::linkOf(EnemyEntity *enemy)
{
    return &enemy->link;
}

void EnemyList::append(EnemyEntity *enemy)
{
    EnemyLink *own = linkOf(enemy);
    if (own->previous != 0 || own->next != 0)
        return;
    if (first == 0) {
        own->next = enemy;
        own->previous = enemy;
        first = enemy;
        return;
    }
    EnemyLink *front = linkOf(first);
    EnemyLink *last = linkOf(front->previous);
    own->previous = front->previous;
    own->next = first;
    front->previous = enemy;
    last->next = enemy;
}

EnemyEntity *EnemyList::next(EnemyEntity *enemy)
{
    if (enemy == 0)
        return first;
    EnemyEntity *result = linkOf(enemy)->next;
    return result == first ? 0 : result;
}

void EnemyList::remove(EnemyEntity *enemy)
{
    EnemyLink *own = linkOf(enemy);
    if (own->previous && own->next) {
        if (own->previous == enemy) {
            first = 0;
        } else {
            EnemyLink *before = linkOf(own->previous);
            EnemyLink *after = linkOf(own->next);
            if (first == enemy)
                first = own->next;
            before->next = own->next;
            after->previous = own->previous;
        }
        own->previous = 0;
        own->next = 0;
    }
}

EnemyList *getEnemyList()
{
    static EnemyList enemies;
    return &enemies;
}

EnemyLink::~EnemyLink() throw()
{
}

EnemyEntity *EnemySystem::next()
{
    return getEnemyList()->next(owner);
}

/* The base of the enemies that stand in the list. */
void *EnemyEntity::query(u128 part)
{
    if (sameName(part, enemy_NAME_enemy_system))
        return &system;
    return doQuery(part);
}

void EnemyEntity::preDraw() { doPreDraw(); }
void EnemyEntity::interact() { doInteract(); }
void EnemyEntity::update() { doUpdate(); }

s32 EnemyEntity::onHit(Entity *source, s32 shape, const Hit *hit)
{
    return doOnHit(source, shape, hit);
}

void EnemyEntity::onTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    doOnTouch(other, otherShape, shape, point);
}

bool EnemyEntity::getMatrix(u128 point, Matrix *out)
{
    return doGetMatrix(point, out);
}

void EnemyEntity::onKill()
{
    doOnKill();
    --enemyCount;
}

/* The part "enemy" of the producer on the ground. Its options: GEN_PARAM is the row of genprof.exdb, GEN_TARGET the point of the stage to which the
 * new enemies jump. */
const simd::Octaword *GroundGeneratorEnemyPart::getType()
{
    return &owner->type;
}

/* GEN_PARAM: the row of genprof.exdb that says what comes out; GEN_TARGET: the point of the stage where the new enemies jump to. */
void GroundGeneratorEnemyPart::setOptions(s32 count, const EnemyOption *option)
{
    EnemyType name(option->name);
    if (isSame(name, EnemyType(enemy_NAME_GEN_PARAM))) {
        enemy::GroundGenerator &self = owner->machine.self;
        self.setProfile(EnemyType(option->value));
        return;
    }
    EnemyType wanted;
    if (isSameLast(name, enemy_NAME_GEN_TARGET, wanted))
        owner->machine.self.target = PlaceholderTable_find(stagePlaceholders, EnemyType(option->value));
}

void GroundGeneratorEnemyPart::start()
{
    owner->machine.start();
}

void GroundGeneratorEnemyPart::attack(s32 count)
{
    owner->machine.dispatch(enemy::zak_gen::EVENT_GENERATION);
    EnemyGenerator_request(owner->machine.self.generator, count);
}

const simd::Octaword *GroundGeneratorEnemyPart::getPlace()
{
    static simd::Octaword nowhere = Octaword_fromText(0);
    return &nowhere;
}

/* GEN_PARAM: the row of genprof.exdb that says what comes out; GEN_TARGET: the point of the stage where the new enemies jump to. */
void GroundGeneratorPart::setOptions(s32 count, const EnemyOption *option)
{
    EnemyType name(option->name);
    if (isSame(name, EnemyType(enemy_NAME_GEN_PARAM2))) {
        enemy::GroundGenerator &self = owner->machine.self;
        self.setProfile(EnemyType(option->value));
        return;
    }
    EnemyType wanted;
    if (isSameLast(name, enemy_NAME_GEN_TARGET2, wanted))
        owner->machine.self.target = PlaceholderTable_find(stagePlaceholders, EnemyType(option->value));
}

void GroundGeneratorPart::setListener(void *listener)
{
    owner->machine.self.listener = listener;
}

void GroundGeneratorPart::removeOne()
{
    --owner->machine.self.livingCount;
}

s32 GroundGeneratorPart::getCount()
{
    return owner->machine.self.livingCount;
}

void GroundGeneratorPart::make(s32 count)
{
    owner->machine.dispatch(enemy::zak_gen::EVENT_GENERATION);
    EnemyGenerator_request(owner->machine.self.generator, count);
}

void GroundGeneratorPart::makeNow(s32 count)
{
    owner->machine.dispatch(enemy::zak_gen::EVENT_GENERATION);
    EnemyGenerator_request(owner->machine.self.generator, count);
}

/* The same for the producer in the air. */
const simd::Octaword *SkyGeneratorEnemyPart::getType()
{
    return &owner->type;
}

/* The same options, and AMBUSH_NAV: the name of the triangles of the stage over which it lies in wait; ROOT_TAG: the objects of its group. */
void SkyGeneratorEnemyPart::setOptions(s32 count, const EnemyOption *option)
{
    EnemyType name(option->name);
    if (isSame(name, EnemyType(enemy_NAME_GEN_PARAM3))) {
        enemy::SkyGenerator &self = owner->machine.self;
        self.setProfile(EnemyType(option->value));
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_GEN_TARGET3))) {
        owner->machine.self.target = PlaceholderTable_find(stagePlaceholders, EnemyType(option->value));
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_AMBUSH_NAV))) {
        if (!owner->machine.self.ambushPoints) {
            s32 points;
            s32 *found = enemyPoints_acquireAreaTriangles(option->value, &points);
            owner->machine.self.ambushPointCount = points;
            owner->machine.self.ambushPoints = found;
        }
        return;
    }
    if (isSame(name, EnemyType(enemy_NAME_ROOT_TAG))) {
        enemy::SkyGenerator &self = owner->machine.self;
        u128 tag = quadword_fromText(option->value);
        self.setMembers(&tag);
    }
}

void SkyGeneratorEnemyPart::start()
{
    owner->machine.start();
}

void SkyGeneratorEnemyPart::attack(s32 count)
{
    owner->machine.dispatch(enemy::zak_gen::EVENT_GENERATION);
    EnemyGenerator_request(owner->machine.self.generator, count);
}

const simd::Octaword *SkyGeneratorEnemyPart::getPlace()
{
    static simd::Octaword nowhere = Octaword_fromText(0);
    return &nowhere;
}

/* GEN_PARAM: the row of genprof.exdb that says what comes out; GEN_TARGET: the point of the stage where the new enemies jump to. */
void SkyGeneratorPart::setOptions(s32 count, const EnemyOption *option)
{
    EnemyType name(option->name);
    if (isSame(name, EnemyType(enemy_NAME_GEN_PARAM4))) {
        enemy::SkyGenerator &self = owner->machine.self;
        self.setProfile(EnemyType(option->value));
        return;
    }
    EnemyType wanted;
    if (isSameLast(name, enemy_NAME_GEN_TARGET4, wanted))
        owner->machine.self.target = PlaceholderTable_find(stagePlaceholders, EnemyType(option->value));
}

void SkyGeneratorPart::setListener(void *listener)
{
    owner->machine.self.listener = listener;
}

void SkyGeneratorPart::removeOne()
{
    --owner->machine.self.livingCount;
}

s32 SkyGeneratorPart::getCount()
{
    return owner->machine.self.livingCount;
}

void SkyGeneratorPart::make(s32 count)
{
    owner->machine.dispatch(enemy::zak_gen::EVENT_GENERATION);
    EnemyGenerator_request(owner->machine.self.generator, count);
}

void SkyGeneratorPart::makeNow(s32 count)
{
    owner->machine.dispatch(enemy::zak_gen::EVENT_GENERATION);
    EnemyGenerator_request(owner->machine.self.generator, count);
}

/* The parts of the elephants, of the power loader and of the robot with the shield. */
ElephantTriggerPart::~ElephantTriggerPart() throw()
{
}

bool ElephantRidePart::reserve()
{
    return owner->machine.self.hasFreeSeat;
}

void ElephantRidePart::board(const simd::Octaword *monkey, const simd::Octaword *model)
{
    owner->machine.board(monkey, model);
}

bool PowerLoaderRidePart::reserve()
{
    enemy::PowerLoaderMachine *running = &owner->machine;
    return running->self.reserve(running);
}

void PowerLoaderRidePart::board(const simd::Octaword *monkey, const simd::Octaword *model)
{
    owner->machine.board(monkey, model);
}

const simd::Octaword *ShieldRobotEnemyPart::getType()
{
    return &owner->type;
}

const simd::Octaword *ShieldRobotEnemyPart::getPlace()
{
    static simd::Octaword nowhere = Octaword_fromText(0);
    return &nowhere;
}

/* The type "manager": creates enemies at the points of the stage while the player plays (manager.cpp). */
EnemyEntity_manager::~EnemyEntity_manager() throw()
{
}

void *EnemyEntity_manager::query(u128 part)
{
    return manager.query(part);
}

void EnemyEntity_manager::preDraw()
{
    if (fresh)
        fresh = false;
    manager.preDraw();
}

void EnemyEntity_manager::interact()
{
    manager.interact();
}

void EnemyEntity_manager::update()
{
    manager.update();
}

/* The type "test": shows pictures from a list of files (0x0018B740 and the functions behind it). No stage uses it. */
EnemyEntity_test::~EnemyEntity_test() throw()
{
}

void *EnemyEntity_test::query(u128 part)
{
    return 0;
}

void EnemyEntity_test::preDraw()
{
    if (fresh)
        fresh = false;
    show.preDraw();
}

void EnemyEntity_test::interact()
{
    show.interact();
}

void EnemyEntity_test::update()
{
    show.update();
}

/* The enemy behind the given one in the list, 0 after the last one; for 0 the first one. */
EnemyEntity *enemyList_next(Entity *enemy)
{
    if (enemy == 0)
        return getEnemyList()->next(0);
    EnemySystem *system = (EnemySystem *)enemy->query(enemy_NAME_enemy_system);
    if (system == 0)
        return 0;
    EnemyEntity *following = system->next();
    EnemyEntity *first = getEnemyList()->next(0);
    /* matching device: keeps the result in t6. */
    register EnemyEntity *result asm("t6") = 0;
    if (following != first)
        result = following;
    return result;
}

inline EnemyLink::EnemyLink() throw() : previous(0), next(0)
{
}

MonkeyRobotTriggerPart::~MonkeyRobotTriggerPart() throw()
{
}

extern "C" {

/* The point with the height of another one. */
static inline u128 withHeightOf(u128 point, u128 other)
{
    /* matching device: the height goes through a general register. */
    register m2c_ee_v4si rotated asm("t7") = __builtin_mips5900_prot3w((m2c_ee_v4si)other);
    s32 y;
    m2c_ee_v4si low;
    asm("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "0"((m2c_ee_v4si)point));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((m2c_ee_v2di)point, (m2c_ee_v2di)point), (m2c_ee_v2di)low);
}

/* Moves a point down to the ground, if there is some within 100 units below it. */
u128 enemy_dropToGround(const simd::Vector *point)
{
    register simd::Floats unit asm("vf0");
    simd::Floats axis, down;
    GroundHit result;
    /* matching device: the two masked writes set all four lanes of (0, 1, 0, 0). */
    asm("" : "=j"(axis));
    axis = __builtin_mips5900_vsub(13, unit, unit, axis);
    axis = __builtin_mips5900_vaddbc(2, unit, unit, 8, axis);
    down = __builtin_mips5900_vmulf(15, axis, 100.0f, axis);
    simd::Floats end = __builtin_mips5900_vsub(15, (simd::Floats)point->quad, down, down);
    simd::Floats start = (simd::Floats)point->quad;
    LineHit_construct(&result, start, end, 0, 0, 0);
    if (result.found)
        return withHeightOf(*point, result.point);
    return *point;
}

/* An enemy on foot of the type "zak_gnd_nrm", of normal size. */
Entity *enemy_createOnFoot(const simd::Octaword &name, simd::Vector position, simd::Vector direction)
{
    Entity *enemy = (Entity *)operator new(0xB10);
    simd::Vector normal = { m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f) };
    EnemyEntity_default_construct(enemy, name, "zak_gnd_nrm", position, direction, normal);
    return enemy;
}

/*
 * Creates an enemy. type is the name of its type, as it stands in enemyprof.exdb; every type that is not named here is an enemy on foot (zak_gnd_...).
 * The third argument is not used.
 */
/* The enemy behind the given one in the list of all enemies, 0 after the last one; for 0 the first one. Only for enemies below EnemyEntity. */
Entity *enemy_next(Entity *enemy)
{
    return enemyList_next(enemy);
}

/* How many enemies of the list there are now. */
s32 enemy_getCount()
{
    return enemyCount;
}

/* The log of the state machines, without its texts: see state_machine.h. */
void enemyLog_indent(s32 *depth)
{
    s32 i = *depth;
    if (i > 0) {
        do
            i--;
        while (i != 0);
    }
}

void enemyLog_beginEvent(s32 *depth, const char *process, const char *state, const char *event)
{
    enemyLog_indent(depth);
    *depth += 1;
}

void enemyLog_endEvent(s32 *depth, const char *process, const char *state, const char *event, u8 allowed, u8 handled)
{
    *depth -= 1;
    enemyLog_indent(depth);
    asm("");    /* matching device: returns here itself, without a jump into enemyLog_indent. */
}

void enemyLog_transition(s32 *depth, const char *process, const char *from, const char *to, u8 allowed)
{
    enemyLog_indent(depth);
    asm("");    /* matching device: as above. */
}

}

/* What each state machine needs once: its first state, the tracer that does nothing, and the log. */
namespace enemy {

namespace zak_sky_nrm {
State *Machine::initialState() { return stateObject<State, Dormant>(); }
bool Tracer::mayEnter(Machine *machine, s32 from, s32 to) { return true; }
ENEMY_LOG(LogTracer, zak_sky_nrm_eventNames, zak_sky_nrm_stateNames)
}

namespace zak_gnd {
State *Machine::initialState() { return stateObject<State, Basic>(); }
ENEMY_LOG(LogTracer, zak_gnd_eventNames, zak_gnd_stateNames)
}

namespace zak_btk {
State *Machine::initialState() { return stateObject<State, Idle>(); }
ENEMY_SET_TRACER
ENEMY_LOG(LogTracer, zak_btk_eventNames, zak_btk_stateNames)
}

namespace zak_kiz {
State *Machine::initialState() { return stateObject<State, Idle>(); }
ENEMY_SET_TRACER
ENEMY_LOG(LogTracer, zak_kiz_eventNames, zak_kiz_stateNames)
}

namespace hit_level {
State *Machine::initialState() { return stateObject<State, Ready>(); }
bool Tracer::mayEnter(Machine *machine, s32 from, s32 to) { return true; }
}

namespace zak_zou {
State *Machine::initialState() { return stateObject<State, Dormant>(); }
ENEMY_SET_TRACER
ENEMY_LOG(LogTracer, zak_zou_eventNames, zak_zou_stateNames)
}

namespace zak_gen {
State *Machine::initialState() { return stateObject<State, Idle>(); }
ENEMY_SET_TRACER
ENEMY_LOG(LogTracer, zak_gen_eventNames, zak_gen_stateNames)
ENEMY_LOG(SkyLogTracer, zak_gen_eventNames, zak_gen_stateNames)
}

namespace gunpod {
State *Machine::initialState() { return stateObject<State, Dormant>(); }
bool Tracer::mayEnter(Machine *machine, s32 from, s32 to) { return true; }
}

namespace monkey_rider {
State *Machine::initialState() { return stateObject<State, Idle>(); }
bool Tracer::mayEnter(Machine *machine, s32 from, s32 to) { return true; }
}

namespace zak_srb_nrm {
State *Machine::initialState() { return stateObject<State, Dormant>(); }
ENEMY_LOG(LogTracer, zak_srb_nrm_eventNames, zak_srb_nrm_stateNames)
}

namespace zak_ape_ufo {
State *Machine::initialState() { return stateObject<State, Dormant>(); }
ENEMY_LOG(LogTracer, zak_ape_ufo_eventNames, zak_ape_ufo_stateNames)
}

namespace zak_pow {
State *Machine::initialState() { return stateObject<State, Dormant>(); }
ENEMY_SET_TRACER
ENEMY_LOG(LogTracer, zak_pow_eventNames, zak_pow_stateNames)
}

namespace shield {
State *Machine::initialState() { return stateObject<State, Idle>(); }
ENEMY_SET_TRACER
ENEMY_LOG(LogTracer, shield_eventNames, shield_stateNames)
}

namespace zak_shi {
State *Machine::initialState() { return stateObject<State, Idle>(); }
ENEMY_SET_TRACER
ENEMY_LOG(LogTracer, zak_shi_eventNames, zak_shi_stateNames)
}

namespace zak_dro {
State *Machine::initialState() { return stateObject<State, Idle>(); }
ENEMY_SET_TRACER
ENEMY_LOG(LogTracer, zak_dro_eventNames, zak_dro_stateNames)
}

} // namespace enemy
