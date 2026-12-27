#include "common.h"
#include "m2c_macros.h"
void mgsCamera_startView();
void MGSMetalBody_placeCamera();
void MGSMetalBody_cameraBehindPlayer();
extern void *D_00693B1C;
typedef struct { s128 a, b; } KeyCopy;
extern const KeyCopy D_006FB340;
extern const KeyCopy D_006FB360;

/* Wakes the big robot when the level script orders it: it can be hit from now on, starts its engine, and the special
 * camera of this fight takes over. */
void MGSMetalEntity_beginFight(void) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 temp_t7;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = D_00693B1C;
    if (temp_s0 != NULL) {
        temp_s1 = temp_s0 + 0x60;
        temp_t7 = M2C_FIELD(temp_s0, s32 *, 0x2E0);
        if (!(temp_t7 & 0x20000000)) {
            M2C_FIELD(temp_s0, s32 *, 0x2E0) = (s32) (temp_t7 | 0x20000000);
            M2C_FIELD(temp_s0, s32 *, 0x2E8) = 2;
            M2C_FIELD(temp_s0, s32 *, 0x29C) = 0;
            MGSMetalBody_cameraBehindPlayer(temp_s1);
            *(KeyCopy *)sp = D_006FB340;
            MGSMetalBody_placeCamera(temp_s1, sp);
            *(KeyCopy *)sp = D_006FB360;
            mgsCamera_startView(sp, 2);
            M2C_FIELD(temp_s0, s32 *, 0x2F4) = 0;
        }
    }
}
