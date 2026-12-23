#include "common.h"
#include "m2c_macros.h"

f32 func_001044B8(void *, s32);
void Entity_kill(void *);

void boss_Fart_doUpdate(void *arg0) {
    if (func_001044B8(arg0, 0) >= 10.0f) {
        Entity_kill(arg0);
    }
    if (func_001044B8(arg0, 0) >= 1.1f) {
        M2C_FIELD(arg0, s8 *, 0x129) = 0;
    }
}
