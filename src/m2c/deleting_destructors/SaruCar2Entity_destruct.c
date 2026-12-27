/* matching device: -fno-optimize-sibling-calls; always_inline, register pin s0 */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
M2C_UNK std_destroyPointers_Vector();
M2C_UNK std_deallocate_Vector();
M2C_UNK EntityModels_deleteAll();
M2C_UNK vector_free_EntityModel();
extern s32 D_006999C4;
extern void *Entity_vtable;
extern M2C_UNK boss_ColorFlashBase_vtable;
extern void *SaruCar2Entity_vtable;
extern void _ZdlPv(void *);

static __inline__ __attribute__((always_inline)) void destroy(void *arg0) {
    s32 temp_t7_2;
    s32 temp_t7_3;
    register void ***temp_s0 asm("s0");
    void ***temp_t6;
    void **temp_t7;

    M2C_FIELD(arg0, void ***, 0) = &SaruCar2Entity_vtable;
    temp_t6 = M2C_FIELD(arg0, void ****, 0x2E0);
    if (temp_t6 != NULL) {
        operator_delete(temp_t6);
    }
    EntityModels_deleteAll(M2C_FIELD(arg0, s32 *, 0x1A0), M2C_FIELD(arg0, s32 *, 0x1A4), 0);
    temp_s0 = M2C_FIELD(arg0, void ****, 0x1B4);
    if (temp_s0 != NULL) {
        temp_t7 = *temp_s0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        operator_delete(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0xBB0) = &boss_ColorFlashBase_vtable;
    D_006999C4 -= 1;
    std_destroyPointers_Vector(M2C_FIELD(arg0, void **, 0x2C4), M2C_FIELD(arg0, void **, 0x2C8), 0);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x2C4);
    std_deallocate_Vector(temp_t7_2, (s32) (M2C_FIELD(arg0, s32 *, 0x2CC) - temp_t7_2) >> 4);
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x1A0);
    vector_free_EntityModel(temp_t7_3, (s32) (M2C_FIELD(arg0, s32 *, 0x1A8) - temp_t7_3) >> 2);
    M2C_FIELD(arg0, void ***, 0) = &Entity_vtable;
}

void SaruCar2Entity_destruct(void *arg0) {
    destroy(arg0);
}

void SaruCar2Entity_delete(void *arg0) {
    destroy(arg0);
    _ZdlPv(arg0);
}
