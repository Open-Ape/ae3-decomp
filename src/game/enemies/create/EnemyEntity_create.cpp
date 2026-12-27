/*
 * Makes an enemy from the name of its type. The stage scripts call it (through the table of all kinds of entities) with the name that the object
 * gets, the type, where it stands, where it looks and its size; everything else comes from the options that the script sets afterwards.
 *
 * Any type that is not in the list is an enemy on the ground, EnemyEntity_default: there are many of those, and they differ only in their settings.
 * The objects are described in enemy_entity.h, their other functions are in ../create.cpp.
 *
 * matching device: compiled with -fforce-addr, for the order in which the texts are loaded.
 */
#include "game/enemies/puppet.h"
#include "game/enemies/enemy_entity.h"

extern "C" {
extern const char enemy_classTag[];     /* "Enemy": the class of all enemies */
extern s32 enemyCount;                  /* how many enemies below EnemyEntity there are */

/* Every enemy uses the tables of the settings and motions; with the last one they go. */
void enemyResources_use() throw();

void Octaword_fromText(simd::Octaword *out, const char *text) throw();
s32 strcmp(const char *, const char *);
void EnemyEntity_default_construct(Entity *self, const simd::Octaword &name, const char *type, simd::Vector position, simd::Vector direction,
                                   simd::Vector scale);
}

EnemyList *getEnemyList();

inline EnemyLink::EnemyLink() throw() : previous(0), next(0)
{
}

inline EnemyEntity::EnemyEntity(const char *className, s32 size, const simd::Octaword &name, s32 kind) throw()
    : Entity(className, size, name, kind), system(this)
{
    getEnemyList()->append(this);
    ++enemyCount;
}

inline EnemyEntity_test::EnemyEntity_test(const simd::Octaword &name, const simd::Vector &position, const simd::Vector &direction,
                                          const simd::Vector &scale) throw()
    : Entity(enemy_classTag, sizeof(EnemyEntity_test), name, ENTITY_ENEMY)
{
    fresh = true;
    show.initialize(this, position, direction, scale);
}

inline EnemyEntity_manager::EnemyEntity_manager(const simd::Octaword &name) throw()
    : Entity(enemy_classTag, sizeof(EnemyEntity_manager), name, ENTITY_ENEMY)
{
    fresh = true;
    manager.initialize(this);
}

inline EnemyEntity_zak_srb_nrm::EnemyEntity_zak_srb_nrm(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : Entity(enemy_classTag, sizeof(EnemyEntity_zak_srb_nrm), name, ENTITY_ENEMY)
{
    fresh = true;
    enemyResources_use();
    position = where;
    simd::Octaword unused;      /* matching device: only takes its place on the stack. */
    EnemyType type(typeName);
    machine.self.initialize(this, name, type, where, direction, scale);
    machine.process = &machine.self;
    /* matching device: the machine in s2. */
    register enemy::MonkeyRobotMachine *own asm("s2") = &machine;
    asm("" : "+r"(own));
    machine.process->start(own);
}

inline EnemyEntity_zak_ape_ufo::EnemyEntity_zak_ape_ufo(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : Entity(enemy_classTag, sizeof(EnemyEntity_zak_ape_ufo), name, ENTITY_ENEMY)
{
    fresh = true;
    enemyResources_use();
    position = where;
    simd::Octaword unused;      /* matching device: only takes its place on the stack. */
    EnemyType type(typeName);
    const simd::Octaword *own = &name, *kind = &type;
    asm("" : "+r"(own), "+r"(kind));    /* matching device: both names before the vectors. */
    machine.self.initialize(this, *own, *kind, where, direction, scale);
    machine.process = &machine.self;
    machine.process->start(&machine);
}

inline EnemyEntity_base::EnemyEntity_base(const simd::Octaword &name, const char *typeName, const simd::Vector &where, const simd::Vector &direction,
    const simd::Vector &scale) throw()
    : EnemyEntity(enemy_classTag, sizeof(EnemyEntity_base), name, ENTITY_ENEMY)
{
    fresh = true;
    enemyResources_use();
    simd::Octaword unused;      /* matching device: only takes its place on the stack. */
    simd::Octaword type;
    simd::Octaword *text = &type;
    asm("" : "+r"(text));       /* matching device: the address before the position is written. */
    position = where;
    Octaword_fromText(text, "zak_sky_nrm");
    const simd::Octaword *own = &name, *kind = &type;
    asm("" : "+r"(own), "+r"(kind));    /* matching device: both names before the vectors. */
    machine.self.initialize(this, *own, *kind, where, direction, scale);
    machine.process = &machine.self;
    machine.process->start(&machine);
}

extern "C" {

Entity *EnemyEntity_create(const simd::Octaword &name, const simd::Octaword &typeName, s32, simd::Vector position, simd::Vector direction,
                           simd::Vector scale)
{
    const char *type = (const char *)&typeName;
    if (!strcmp(type, "test"))
        return new EnemyEntity_test(name, position, direction, scale);
    if (!strcmp(type, "manager"))
        return new EnemyEntity_manager(name);
    if (!strcmp(type, "zak_gen_nrm"))
        return new EnemyEntity_zak_gen_nrm(name, type, position, direction, scale);
    if (!strcmp(type, "zak_gen_sky"))
        return new EnemyEntity_zak_gen_sky(name, type, position, direction, scale);
    if (!strcmp(type, "zak_zou_nrm") || !strcmp(type, "zak_zou_man"))
        return new EnemyEntity_zak_zou_nrm(name, type, position, direction, scale);
    if (!strcmp(type, "zak_pow_nrm"))
        return new EnemyEntity_zak_pow_nrm(name, type, position, direction, scale);
    if (!strcmp(type, "zak_shi_nrm"))
        return new EnemyEntity_zak_shi_nrm(name, type, position, direction, scale);
    if (!strcmp(type, "zak_btk_nrm") || !strcmp(type, "zak_btk_hlm") || !strcmp(type, "zak_btk_bak"))
        return new EnemyEntity_zak_btk_nrm(name, type, position, direction, scale);
    if (!strcmp(type, "zak_dro_yel") || !strcmp(type, "zak_dro_gre") || !strcmp(type, "zak_dro_red"))
        return new EnemyEntity_zak_dro_yel(name, type, position, direction, scale);
    if (!strcmp(type, "zak_kiz_cam") || !strcmp(type, "zak_kiz_lgt"))
        return new EnemyEntity_zak_kiz_cam(name, type, position, direction, scale);
    if (!strcmp(type, "zak_srb_nrm"))
        return new EnemyEntity_zak_srb_nrm(name, type, position, direction, scale);
    if (!strcmp(type, "zak_ape_ufo"))
        return new EnemyEntity_zak_ape_ufo(name, type, position, direction, scale);
    if (!strcmp(type, "base"))
        return new EnemyEntity_base(name, type, position, direction, scale);
    Entity *enemy = (Entity *)operator new(0xB10);
    EnemyEntity_default_construct(enemy, name, type, position, direction, scale);
    return enemy;
}

}
