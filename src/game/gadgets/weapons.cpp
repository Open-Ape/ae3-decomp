/*
 * The weapons: shots, bombs, traps and shock waves that enemies, bosses, things of the stage and some of the player's costumes
 * use. This file has the functions that make them, and what they share. include/game/gadgets/weapons/shots.h has Bullet, Missile,
 * Grenade and ThrownStone, traps.h has ShockWave, BananaTrap, Paralyzer, ReturnBullet and Exploade; what these classes do is in
 * the functions there, which the original had inside the classes. docs/game/gadgets/weapons.md tells the whole story.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/weapons/shots.h"
#include "game/gadgets/weapons/traps.h"

extern "C" {
/* The nearest of the points target0 to target5 of an object. It stops at the first one that does not exist. */
Vector entity_getNearestTargetPoint(Entity *target, Vector from);
s32 sound_playAt(const simd::Octaword *sound, u128 position, s32, s32, u8, s32 range, u8, f32 pitch);
}

typedef short ShortWords __attribute__((vector_size(16)));

/* matching device: tests the lower 64 bits for ones. */
static inline s32 allEqual(ShortWords packed)
{
    s128 mask = (s128)packed;
    u64 different = ~(u64)mask;
    s32 equal;
    asm("sltiu %0,%1,1" : "=r"(equal) : "r"(different));
    return equal;
}

/* Plays a sound at a place. Returns its number for sound_stop, or 0 for an empty name.
 * matching device: the test for an empty name is written in packed instructions with fixed registers. */
s32 weapon_playSound(Vector position, const simd::Octaword &sound)
{
    struct Name { s128 low, high; } name, empty;
    s128 zero = 0;
    asm("" : "+r"(zero));
    s128 low = ((const Name *)&sound)->low;
    register s128 high asm("t5");
    asm("sq %2,%0\n\tlq %1,%3" : "=m"(empty.low), "=r"(high) : "r"(zero), "m"(((const Name *)&sound)->high), "r"(low));
    empty.high = zero;
    name.low = low;

    VectorWords lower = __builtin_mips5900_pceqw((VectorWords)low, (VectorWords)(s128)0);
    asm("" : "+r"(high) : "r"(lower));
    register VectorWords upper asm("t6");
    asm("pceqw %0,%1,$0" : "=r"(upper) : "r"(high));
    name.high = high;

    ShortWords packed;
    asm("ppach %0,$0,%1" : "=r"(packed) : "r"(lower));
    s32 isEmpty = 0;
    if (allEqual(packed))
        isEmpty = allEqual(__builtin_mips5900_ppach((ShortWords)(s128)0, (ShortWords)upper)) != 0;
    asm("" : "+r"(isEmpty));
    if ((u8)isEmpty)
        return 0;
    return sound_playAt((const simd::Octaword *)&name, (u128)position, 0x40, 0x40, 0, 0, 0, 1.0f);
}

/* Where to aim at to hit an object from a place: the nearest of its points target0 to target5, or 10 units above its position if
 * it has none. */
Vector weapon_getAimPoint(Entity *target, Vector from)
{
    return asVector(bits(entity_getNearestTargetPoint(target, from)));
}

/* What is at right angles to two directions, with a length of 1. */
static inline Vector normalOf(Vector a, Vector b)
{
    Vector v = cross(a, b);
    return normalize((Vector)withW(v, 0.0f));
}

/* A matrix whose z axis looks into a direction and whose x axis is level. */
Matrix matrix_facing(Vector direction)
{
    Vector up = (Vector)withY(0, 1.0f);
    u128 x = bits(normalOf(up, direction));
    u128 y = bits(normalOf(direction, (Vector)x));
    Vector z = normalOf((Vector)x, (Vector)y);
    return Matrix(x, y, (u128)z, vectorOf(0.0f, 0.0f, 0.0f, 1.0f));
}

/* Called when a stage begins and when it ends. There is nothing to do. */
void weapons_beginStage() {}
void weapons_endStage() {}

/* Each of these makes a weapon, which then lives in the world by itself. name: of the object; kind: the name of the row in the
 * table of its class (w_bullet.exdb, ...); source: who uses it. The weapon does not hit him, except that a Grenade does not know
 * him and hits him as well, and a Paralyzer keeps him but does not look at him. */
Bullet *Bullet_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source)
{
    return new Bullet(name, kind, position, direction, source);
}

Missile *Missile_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *target,
                        Entity *source)
{
    return new Missile(name, kind, position, direction, target, source);
}

Grenade *Grenade_create(const simd::Octaword &name, const char *kind, u128 position, u128 target)
{
    return new Grenade(name, kind, position, target);
}

ThrownStone *ThrownStone_create(const simd::Octaword &name, const char *kind, u128 position, u128 target, Entity *source)
{
    return new ThrownStone(name, kind, position, target, source);
}

ShockWave *ShockWave_create(const simd::Octaword &name, const char *kind, u128 position, Entity *source)
{
    return new ShockWave(name, kind, position, source);
}

BananaTrap *BananaTrap_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source)
{
    return new BananaTrap(name, kind, position, direction, source);
}

Paralyzer *Paralyzer_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source)
{
    return new Paralyzer(name, kind, position, direction, source);
}

ReturnBullet *ReturnBullet_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source,
                                  Entity *target)
{
    return new ReturnBullet(name, kind, position, direction, source, target);
}

Exploade *Exploade_create(const simd::Octaword &name, const char *kind, u128 position, u128 direction, Entity *source)
{
    return new Exploade(name, kind, position, direction, source);
}

/* The row of the table with the settings of a weapon, or 0 if it is of another kind. */
BulletParams *weapon_getBulletParams(const WeaponLink *link)
{
    return link->kind == WEAPON_BULLET ? (BulletParams *)link->params : 0;
}

StoneParams *weapon_getStoneParams(const WeaponLink *link)
{
    return link->kind == WEAPON_STONE ? (StoneParams *)link->params : 0;
}

MissileParams *weapon_getMissileParams(const WeaponLink *link)
{
    return link->kind == WEAPON_MISSILE ? (MissileParams *)link->params : 0;
}

GrenadeParams *weapon_getGrenadeParams(const WeaponLink *link)
{
    return link->kind == WEAPON_GRENADE ? (GrenadeParams *)link->params : 0;
}

BananaTrapParams *weapon_getBananaTrapParams(const WeaponLink *link)
{
    return link->kind == WEAPON_BANANA_TRAP ? (BananaTrapParams *)link->params : 0;
}

ParalyzerParams *weapon_getParalyzerParams(const WeaponLink *link)
{
    return link->kind == WEAPON_PARALYZER ? (ParalyzerParams *)link->params : 0;
}

/* From here on the listener gets the events of the weapon. False if the object is no weapon. */
bool weapon_setListener(Entity *weapon, WeaponListener *listener)
{
    WeaponLink *link = (WeaponLink *)weapon->query(WEAPON_PART.name);
    bool isWeapon = false;
    if (link) {
        link->listener = listener;
        isWeapon = true;
    }
    return isWeapon;
}

/* Notes what happened to a weapon and tells its listener. */
void weapon_report(WeaponLink *link, u32 event, WeaponReport report)
{
    link->event = event;
    WeaponListener *listener = link->listener;
    if (listener) {
        switch (event) {
        case WEAPON_FLIES:
            break;
        case WEAPON_EXPIRED:
            {
                WeaponReport copy = report;
                listener->onExpired(copy);
            }
            break;
        case WEAPON_HIT_OBJECT:
            {
                WeaponReport copy = report;
                listener->onHitObject(copy);
            }
            break;
        case WEAPON_HIT_WALL:
            {
                WeaponReport copy = report;
                listener->onHitWall(copy);
            }
            break;
        case WEAPON_WAS_HIT:
            {
                WeaponReport copy = report;
                listener->onWasHit(copy);
            }
            break;
        }
    }
}
