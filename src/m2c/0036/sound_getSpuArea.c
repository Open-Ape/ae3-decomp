#include "common.h"

extern s32 D_006981D0;
extern s32 D_006981C8;
extern s32 D_00697F3C;
extern s32 D_00697F40;
extern s32 D_00697F44;
extern s32 D_00697F48;
extern char D_007140C0[];
s32 SpuCache_getAddress(s32);
s32 SpuLocalMemory_allocate(s32, s32, char *);

/* Gives the start of the fixed area in sound memory for a kind of instrument set; reserves the area first if that has
 * not happened. */
s32 sound_getSpuArea(s32 kind)
{
    switch (kind) {
    case 1:
    case 2:
        SpuCache_getAddress(D_006981D0);
        return SpuCache_getAddress(D_006981D0);
    case 3:
        if (D_00697F3C == 0) {
            D_00697F3C = SpuLocalMemory_allocate(D_006981C8, D_00697F40, D_007140C0);
        }
        return D_00697F3C;
    case 4:
    case 5:
        if (D_00697F44 == 0) {
            D_00697F44 = SpuLocalMemory_allocate(D_006981C8, D_00697F48, D_007140C0);
        }
        return D_00697F44;
    }
    return 0;
}
