#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

/* Field roles are inferred from the resource names, packed transforms and virtual calls. */
typedef struct { s128 first, second; } Name;
typedef struct { s128 value; } Effect;

Effect *effects_playAt(Effect *, Name *, s128);
void **EnemyEntity_create(Name *, u8 *, void *, s128, u128, s128);
s128 ThrownEnemy_getPosition(s32);
u128 ThrownEnemy_getDirection(u8 *);
s32 SkyGenerator_removeThrownEnemy(void *, s32);

extern Name D_006D22C0;
extern s128 D_006D22E0; /* "enemy" */
extern s128 D_006D22F0; /* "generator" */
extern Name D_006D2300;
extern M2C_UNK D_006D2320;

/* Replaces the landed projectile with an entity, linking it to the generator, playing smoke and starting it if the
 * enemy interface is present. */
void SkyGeneratorLandingListener_onLanded(void *self, void **item)
{
    Name label;
    u8 *member = (u8 *)item + 0x1E0;
    /* matching device: keep the result immediately before the argument copy. */
    struct { Effect effect; Name other; } pair;
    s128 ones;
    s128 scale;
    s128 position;
    Entity *owner;
    Entity *object;
    EnemyPart *child;

    SkyGenerator_removeThrownEnemy(M2C_FIELD(self, void **, 4) + 0x10, (s32)item);
    label = D_006D22C0;
    f32 one = 1.0f;
    ones = m2c_ee_ppacw_bits(one, one);
    scale = m2c_ee_ppacw(ones, ones);
    /* matching device: keep the scalar live until all four lanes are packed. */
    asm("" : "+r"(scale) : "r"(one));
    position = ThrownEnemy_getPosition((s32)item);
    object = EnemyEntity_create(&label, member, &D_006D2320, position, ThrownEnemy_getDirection((u8 *)item), scale);
    child = object->vtable->query(object, D_006D22E0);
    if (child != NULL) {
        owner = M2C_FIELD(M2C_FIELD(self, void **, 4), Entity **, 0x14);
        child->vtable->setGenerator(
            child, owner->vtable->query(owner, D_006D22F0));
        label = D_006D2300;
        pair.other = D_006D2300;
        effects_playAt(&pair.effect, &pair.other, ThrownEnemy_getPosition((s32)item));
        child->vtable->start(child);
    }
    if (item != NULL) {
        M2C_FIELD(*item, void (**)(void **), 4)(item);
    }
}
