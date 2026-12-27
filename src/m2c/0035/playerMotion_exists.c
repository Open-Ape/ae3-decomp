#include "common.h"

extern char D_007131B0[];
extern s32 player_getCharacter(void);
extern s32 player_getCostume(void);
extern void playerFile_make(char *, const char *, s32, s32, s32);
extern s32 *getMotionTable(void);
extern s32 MotionTable_find(s32 *, s32);

s32 playerMotion_exists(s32 id)
{
    char text[32];
    s32 a = player_getCharacter();
    s32 b = player_getCostume();
    playerFile_make(text, D_007131B0, a, b, id);
    return MotionTable_find(getMotionTable(), (s32)text) >= 0;
}
