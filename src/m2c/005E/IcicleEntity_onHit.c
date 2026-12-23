#include "common.h"
#include "m2c_macros.h"
void Octaword_fromText();
f32 Timer_get();
void MessagePipe_send();
extern M2C_UNK D_00718F70;

_Bool IcicleEntity_onHit(void *arg0) {
    s128 name[2];
    if (Timer_get(arg0 + 0x1B0) > 0.5f) {
        M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
        M2C_FIELD(arg0, s8 *, 0x1B4) = 1;
        Octaword_fromText(name, &D_00718F70);
        MessagePipe_send(arg0 + 0x1A8, name);
        return 1;
    }
    return 0;
}
