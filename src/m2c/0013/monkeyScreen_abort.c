#include "common.h"
#include "m2c_macros.h"

void cinemaMenu_open();
M2C_UNK castKeeper_beforeRemoveActor();
M2C_UNK CinemaState_construct();
M2C_UNK CinemaState_setNext(void ***, void (*)());
M2C_UNK CinemaMenu_refreshActors();
M2C_UNK spriteLayers_delete();
M2C_UNK WindowManager_construct();
M2C_UNK WindowManager_close();
void ***operator_new();
extern M2C_UNK (**D_0062E984)();
extern void ***D_006A5A98;
extern void ****D_006A5AA4;
extern void ***windowManager;
extern s32 D_006A5BA0;
extern s32 D_007308AC;

/* Leaves the monkey screen at once after a forced fade-out and releases the actors; probably a leftover, since nothing
 * sets the flag that leads here. */
void monkeyScreen_abort(void) {
    void ***temp_v0;
    void ***temp_v0_2;

    if (D_007308AC != -1) {
        if (windowManager == NULL) {
            temp_v0 = operator_new(0x1000);
            WindowManager_construct(temp_v0);
            windowManager = temp_v0;
        }
        WindowManager_close(windowManager, D_007308AC);
        D_007308AC = -1;
    }
    castKeeper_beforeRemoveActor(D_006A5AA4, 0);
    castKeeper_beforeRemoveActor(D_006A5AA4, 1);
    castKeeper_beforeRemoveActor(D_006A5AA4, 2);
    castKeeper_beforeRemoveActor(D_006A5AA4, 3);
    castKeeper_removeActor(D_006A5AA4, 0);
    castKeeper_removeActor(D_006A5AA4, 1);
    castKeeper_removeActor(D_006A5AA4, 2);
    castKeeper_removeActor(D_006A5AA4, 3);
    CinemaMenu_refreshActors(D_006A5BA0);
    spriteLayers_delete(0x10);
    if (D_006A5A98 == NULL) {
        temp_v0_2 = operator_new(0x14);
        CinemaState_construct(temp_v0_2);
        D_006A5A98 = temp_v0_2;
    }
    CinemaState_setNext(D_006A5A98, cinemaMenu_open);
}
