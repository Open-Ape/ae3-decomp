#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Camera.h"
typedef struct { s128 a, b; } Key;
s32 effects_playAt(void *, const Key *, s128);
M2C_UNK dropItems();
s32 getAreaValues(void);
void Puppet_show(void *, s32);
s32 Puppet_getMarkMatrixByName(void *, const void *, s128 *);
s32 sound_playAt(const Key *, s128, s32, s32, u8, s32, u8, f32);
void Variables_setNumber(s32 *, s32, s32);
void Matrix_construct(void *);
M2C_UNK *enemy_getCenterMarkName(void);
extern const Key D_006D2760, D_00733390;

/* Plays an explosion at the center mark, hides the puppet, drops items, records the defeat and marks the camera for
 * removal. */
s32 enemy_Camera_enterDestruction(enemy_Camera *self) {
    s128 sp[4];
    /* matching device: align the temporary with the two key copies. */
    u8 instance[16] __attribute__((aligned(16)));
    Key key;
    Key sound;
    void *child;

    Matrix_construct(sp);
    Puppet_getMarkMatrixByName(self->body, enemy_getCenterMarkName(), sp);
    key = D_00733390;
    effects_playAt(instance, &key, sp[3]);
    sound = D_006D2760;
    sound_playAt(&sound, sp[3], 0x40, 0x40, 0, 0, 0, 1.0f);
    Puppet_show(self->body, 0);
    child = self->body;
    M2C_FIELD(child, s32 *, 0xA4) = 0;
    M2C_FIELD(child, _Bool *, 0xA2) = 0;
    dropItems(&sp[3], 0, M2C_FIELD(self->param, s32 *, 0x254), 0);

    Variables_setNumber((s32 *)getAreaValues(), self->unknown_4 + 0x10, 1);
    self->unknown_7EC = 0;
    return 0;
}
