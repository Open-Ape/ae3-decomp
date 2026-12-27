#include "common.h"
#include "m2c_macros.h"

M2C_UNK DebugMenu_close(s32);
s32 debugMenu_get();
extern s8 D_00647C90;
extern void **D_00647C94;

/* Closes the debug menu of the real-time demos and frees the list of launchers that it has shown. */
void strDemoMenu_close(void) {
    D_00647C90 = 0;
    if (D_00647C94 != NULL) {
        M2C_FIELD(*D_00647C94, void (**)(void **), 4)(D_00647C94);
        D_00647C94 = NULL;
    }
    DebugMenu_close(debugMenu_get());
}
