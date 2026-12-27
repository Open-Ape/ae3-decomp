#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
void _ZSt20__throw_out_of_rangePKc(const char *);
M2C_UNK IfcReviveEx_setSpawnPoint();
extern s128 D_00718280; /* "IfcReviveEx" */
extern const char D_00718290[];

/* Notes that the player has touched the next box of a point; after its last box the player returns at this point from
 * then on. */
void IfcReviveEx_reachBox(void **arg0, s32 arg1) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x40] __attribute__((aligned(16)));
    RevivePart *part;
    s32 var_s1;
    s32 var_s2;
    u32 temp_t5;
    u32 temp_t7;
    Entity *entity;
    void *var_s0;

    var_s1 = arg1 >> 8;
    var_s0 = *arg0;
    var_s2 = arg1 & 0xFF;
    if ((u32) var_s1 >= (u32) ((s32) (M2C_FIELD(var_s0, s32 *, 4) - M2C_FIELD(var_s0, s32 *, 0)) >> 2)) {
        _ZSt20__throw_out_of_rangePKc(D_00718290);
    }
    var_s0 = *(void **)(M2C_FIELD(var_s0, u8 **, 0) + (var_s1 << 2));
    temp_t7 = M2C_FIELD(var_s0, u32 *, 0x2C);
    temp_t5 = temp_t7 + 1;
    if (temp_t7 == var_s2) {
        M2C_FIELD(var_s0, u32 *, 0x2C) = temp_t5;
        if (temp_t5 >= (u32) ((s32) (M2C_FIELD(var_s0, s32 *, 0x24) - M2C_FIELD(var_s0, s32 *, 0x20)) >> 5)) {
            entity = M2C_FIELD(var_s0, Entity **, 0x34);
            part = entity->vtable->query(entity, D_00718280);
            M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(var_s0, s128 *, 0);
            M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(var_s0, s128 *, 0x10);
            IfcReviveEx_setSpawnPoint(part, (sp + 0x20));
        }
    }
}
