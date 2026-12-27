#include "common.h"
#include "m2c_macros.h"
#include "game/entity/IcicleEntity.h"
void Octaword_fromText();
f32 Timer_get();
void MessagePipe_send();
extern M2C_UNK D_00718F70;

_Bool IcicleEntity_onHit(IcicleEntity *self) {
    s128 name[2];
    if (Timer_get(&self->hitTime) > 0.5f) {
        *(s32 *)&self->hitTime = 0;
        self->hit = 1;
        Octaword_fromText(name, &D_00718F70);
        MessagePipe_send(&self->messages[0], name);
        return 1;
    }
    return 0;
}
