#include "common.h"
#include "m2c_macros.h"

void snapPlayer_hold(s32);
void *_Znwj(u32);

/* Copy of the constructor for derived classes, which nothing was found to call. */
void SnapPlayer_construct_base(void *arg0, void *arg1, s32 arg2) {
    void *temp_v0;

    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(arg1, s32 *, 4);
    snapPlayer_hold(arg2);
    temp_v0 = _Znwj(8);
    M2C_FIELD(temp_v0, s32 *, 0) = 0x3E7;
    M2C_FIELD(arg0, void **, 0) = temp_v0;
    M2C_FIELD(temp_v0, f32 *, 4) = 999.0f;
}

/* Takes hold of the player when he touches a platform or range switch that is set to snapplayer, so that he is carried
 * by it. */
void SnapPlayer_construct(void *arg0, void *arg1, s32 arg2) {
    void *temp_v0;

    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(arg1, s32 *, 4);
    snapPlayer_hold(arg2);
    temp_v0 = _Znwj(8);
    M2C_FIELD(temp_v0, s32 *, 0) = 0x3E7;
    M2C_FIELD(arg0, void **, 0) = temp_v0;
    M2C_FIELD(temp_v0, f32 *, 4) = 999.0f;
}
