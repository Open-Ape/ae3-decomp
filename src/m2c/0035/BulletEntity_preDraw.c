#include "common.h"
#include "m2c_macros.h"

void **EntityHandle_get();
s32 EntityHandle_isValid();

/* Before drawing, copies the bullet position and calls the drawing hook only when the bullet handle is valid. */
void BulletEntity_preDraw(void *arg0) {
    void *temp_s0;

    temp_s0 = arg0 + 0x58;
    if (EntityHandle_isValid(temp_s0) != 0) {
        M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(EntityHandle_get(temp_s0), s128 *, 0x30);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x38)(arg0);
    }
}
