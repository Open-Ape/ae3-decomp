#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **AimTarget_getEntity(void *);
void Matrix_construct();
extern s128 D_007128C0; /* "monkey" */
extern s128 D_007129F0;

/* Refreshes the monkey's hold matrix and copies its position into the target while the monkey still exists. */
void CatchTarget_Monkey_onRefresh(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x40] __attribute__((aligned(16)));
    Entity *entity;
    MonkeyPart *monkey;
    void *var_s1;

    var_s1 = arg0;
    entity = AimTarget_getEntity(arg0);
    if (entity != NULL) {
        monkey = entity->vtable->query(entity, D_007128C0);
        Matrix_construct(sp);
        M2C_FIELD(M2C_FIELD(var_s1, void **, 0), void (**)(void *, void *), 0x10)(var_s1, sp);
        monkey->vtable->setCaught(monkey, D_007129F0, sp);
        M2C_FIELD(var_s1, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x30);
    }
}
