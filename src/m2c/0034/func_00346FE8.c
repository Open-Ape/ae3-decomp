#include "common.h"

typedef struct { s32 field0, mode; } Menu;
extern s32 D_006496FC;
extern u8 D_00697228[9];
extern Menu *D_00697238;
void *func_0015C1E8(void);
s32 func_0015C180();
void func_00347084();

void func_00346FE8(void)
{
    if (D_006496FC & 0x200) {
        s32 result;
        Menu *menu;
        result = func_0015C180(func_0015C1E8());
        menu = D_00697238;
        if (menu->mode == 0) {
            if (!result)
                func_00347084(menu);
        } else if (menu->mode == 1 && !result) {
            s32 i;
            u8 value = !D_00697228[0];
            for (i = 0; i < 9; i++)
                D_00697228[i] = value;
        }
    }
}
