#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***MemoryManager_allocate(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK);
s32 *malloc_alloc_oom_malloc();
M2C_UNK (***DirLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK (***PointLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK (***HemiSphLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK (***AmbientVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK (***SpotLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
void vector_copyPointers_ZonePoint();
M2C_UNK (***LightRegionVector_copyRange(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***DirLightVector_copyRange(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK);
M2C_UNK (***PointLightVector_copyRange(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK);
M2C_UNK (***AmbientVector_copyRange(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK);
M2C_UNK (***HemiSphLightVector_copyRange(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***SpotLightVector_copyRange(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***Scene_Light_assign(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK);
M2C_UNK (***Scene_SpotLight_assign(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK);
extern M2C_UNK (*Scene_Ambient_vtable)(M2C_UNK **);
extern M2C_UNK (*Scene_DirLight_vtable)(M2C_UNK **);
extern M2C_UNK (*Scene_Light_vtable)(M2C_UNK **);
extern M2C_UNK (*Scene_PointLight_vtable)(M2C_UNK **);
extern M2C_UNK (*Scene_SpotLight_vtable)(M2C_UNK **);
extern M2C_UNK (*Scene_HemiSphLight_vtable)(M2C_UNK **);

s32 *malloc();
s32 *malloc_alloc_oom_malloc();
void vector_copyPointers_ZonePoint();

static inline s32 *alloc_00101584(s32 n) {
    s32 *p = malloc(n);
    if (p == NULL) p = malloc_alloc_oom_malloc(n);
    return p;
}

/* Gets new memory for a list of points and copies the old points into it. */
s32 vector_allocateAndCopy_ZonePoint(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *p;

    if (arg1 != 0) {
        p = alloc_00101584(arg1 * 16);
    } else {
        p = 0;
    }
    vector_copyPointers_ZonePoint(arg2, arg3, p, 0);
    return (s32) p;
}
