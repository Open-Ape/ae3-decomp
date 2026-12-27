#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
typedef int v4si __attribute__((vector_size(16)));
/* matching device: accept scalar low lanes without widening to TI. */
#define EE_ppacw(x, y) __extension__ ({ s128 _out; __asm__("ppacw %0,%1,%2" : "=r"(_out) : "r"(x), "r"(y)); _out; })

typedef struct { s128 first, second; } Name;
void **EnemyEntity_create();
s128 ThrownEnemy_getPosition();
u128 ThrownEnemy_getDirection();
s32 GroundGenerator_removeThrownEnemy(void *, s32);
extern M2C_UNK D_0063F320;
extern Name D_006D1DB0;
extern s128 D_006D1DD0; /* "enemy" */
extern s128 D_006D1DE0; /* "generator" */
extern M2C_UNK D_006D1E08;

/* Replaces the landed projectile with an entity, linking it to the generator, applying options and starting it if the
 * enemy interface is present. */
void GroundGeneratorLandingListener_onLanded(void *arg0, void **arg1) {
    Name label;
    u8 *member = (u8 *)arg1 + 0x1E0;
    s128 temp_s0;
    s128 temp_s0_2;
    s128 temp_s1;
    Entity *entity2;
    Entity *entity;
    EnemyPart *enemy;

    GroundGenerator_removeThrownEnemy(M2C_FIELD(arg0, void **, 4) + 0x10, (s32)arg1);
    s128 a = D_006D1DB0.first, b = D_006D1DB0.second;
    f32 one = 1.0f;
    temp_s0 = EE_ppacw(one, one);
    /* matching device: interleave the label stores with the two vector packs. */
    asm("" : "+r"(temp_s0));
    asm("sq %1,%0" : "=m"(label.first) : "r"(a), "r"(temp_s0));
    temp_s0_2 = (s128)__builtin_mips5900_ppacw((v4si)temp_s0, (v4si)temp_s0);
    asm("sq %1,%0" : "=m"(label.second) : "r"(b), "r"(temp_s0_2));
    temp_s1 = ThrownEnemy_getPosition(arg1);
    entity = EnemyEntity_create(&label, member, &D_006D1E08, temp_s1, ThrownEnemy_getDirection(arg1), temp_s0_2);
    enemy = entity->vtable->query(entity, D_006D1DD0);
    if (enemy != NULL) {
        entity2 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), Entity **, 0x14);
        enemy->vtable->setGenerator(enemy, entity2->vtable->query(entity2, D_006D1DE0));
        enemy->vtable->setOptions(enemy, 2, &D_0063F320);
        enemy->vtable->start(enemy);
    }
    if (arg1 != NULL) {
        M2C_FIELD(*arg1, void (**)(void **), 4)(arg1);
    }
}
