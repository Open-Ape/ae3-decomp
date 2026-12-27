#include "common.h"

typedef struct { void *vt; s32 value; } State;
extern State D_00742010;
extern s8 D_00742008;
extern char PlayerCameraTarget_vtable[];
void PlayerCameraTarget_destroyStatic(void);
int atexit(void (*)(void));

State *PlayerCameraTarget_get(s32 *input)
{
    /* matching device: retain the unused 16 bytes of the stack frame. */
    u8 localArea[16];
    if (D_00742008 == 0) {
        D_00742010.vt = PlayerCameraTarget_vtable;
        D_00742008 = 1;
        atexit(PlayerCameraTarget_destroyStatic);
    }
    D_00742010.value = *input;
    return &D_00742010;
}
