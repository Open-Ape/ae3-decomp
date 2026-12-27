#include "common.h"
#include "m2c_macros.h"
#include "game/entity/BulletEntity_Cannon.h"

void Entity_kill();
void LineHit_construct();
void playSoundIfNamed();
void luaParam_getNameOrGivenName();
void luaParam_setNamespace();
void BulletEntity_Cannon_hitPlayer();
void BulletEntity_Cannon_explode();
typedef struct { s128 lo, hi; } Name;
extern const Name D_00716970;
extern M2C_UNK D_00716990;
extern M2C_UNK D_00716998;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }

/* Tests whether the ball flies into ground or wall in the next step; then it hits the player nearby, explodes with a
 * sound and goes away. */
void BulletEntity_Cannon_checkImpact(BulletEntity_Cannon *self) {
    u8 sp[0x70] __attribute__((aligned(16)));
    s128 temp_vf1;

    if (self->moved != 0) {
        temp_vf1 = self->transform.position;
        LineHit_construct(sp, EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(EE_vadd_xyzw(temp_vf1, (s128) self->movement)), 0, 0, 0);
        if (M2C_FIELD(sp, u8 *, 0x2C) != 0) {
            BulletEntity_Cannon_hitPlayer(self);
            BulletEntity_Cannon_explode(self);
            Entity_kill(self);
            luaParam_setNamespace(&D_00716990);
            *(Name *)(sp + 0x50) = D_00716970;
            luaParam_getNameOrGivenName((sp + 0x30), &D_00716998, (sp + 0x50));
            playSoundIfNamed((sp + 0x30));
        }
    }
}
