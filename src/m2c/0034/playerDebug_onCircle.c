#include "common.h"

typedef struct { s32 field0, mode; } Menu;
extern s32 D_006496FC;
extern u8 playerDebugShown[9];
extern Menu *playerDebug;
void *debugMenu_get(void);
s32 DebugMenu_getSelected();
void playerDebug_openShapeMenu();

void playerDebug_onCircle(void)
{
    if (D_006496FC & 0x200) {
        s32 result;
        Menu *menu;
        result = DebugMenu_getSelected(debugMenu_get());
        menu = playerDebug;
        if (menu->mode == 0) {
            if (!result)
                playerDebug_openShapeMenu(menu);
        } else if (menu->mode == 1 && !result) {
            s32 i;
            u8 value = !playerDebugShown[0];
            for (i = 0; i < 9; i++)
                playerDebugShown[i] = value;
        }
    }
}
