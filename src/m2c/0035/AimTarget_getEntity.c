#include "common.h"
#include "m2c_macros.h"

void *EntityHandle_get();
s32 EntityHandle_isValid();

static inline u8 AimTarget_getEntity_ok(void *p) {
    return M2C_FIELD(p, u32 *, 0x4C) < 2U;
}

/* Returns the entity that is aimed at, or 0 if it is gone or being removed. */
void **AimTarget_getEntity(void *arg0) {
    void *p = (u8 *)arg0 + 0x60;

    if (EntityHandle_isValid(p) != 0) {
        if (AimTarget_getEntity_ok(EntityHandle_get(p))) {
            return M2C_FIELD(arg0, void ***, 0x60);
        }
        return NULL;
    }
    return NULL;
}
