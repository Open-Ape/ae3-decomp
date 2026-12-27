/* matching device: -fno-strict-aliasing keeps both key copies in one stack slot. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

typedef struct { s128 lo, hi; } Name;
extern const Name D_006FD880;
extern const Name D_006FD8A0;
extern const char D_006FD8C0[], D_006FD8C8[], D_006FD8D0[], D_006FD8D8[];
extern const char D_006FD8E0[], D_006FD8E8[], D_006FD8F0[];
s32 *getGameValues(void);
_Bool spriteLayers_create(s32, s32, s32);
u8 *mgsHintScreen_create(s32, s32, s32);
void *mgsTasks_create(void);
u8 *mgsPauseMenu_create(s32);
u8 *mgsPauseBackground_create(s32);
u8 *mgsCodecScreen_create(s32, const s128 *, s32);
u8 *mgsSaveScreen_create(s32, s32);
Name *Variables_getText(Name *, s32 *, void *);
int strcmp(const char *, const char *);

/* Builds the pause with its background, menu, hint list, radio screen and save screen; the progress of the story
 * decides how many hints are listed. */
void MGSPause_construct(void *p)
{
    Name value;
    Name key;
    s32 id = 7;
    s32 *owner;
    int empty;

    M2C_FIELD(p, s32 *, 0) = 0;
    spriteLayers_create(0x21, 8, 0x40);
    spriteLayers_create(0x1B, 0x20, 0x40);
    M2C_FIELD(p, void **, 8) = mgsTasks_create();
    owner = getGameValues();
    key = D_006FD880;
    Variables_getText(&value, owner, &key);
    empty = 0;
    if (emptyName(value.lo))
        empty = emptyName(value.hi) != 0;
    if (!(empty & 0xFF) && strcmp((char *)&value, D_006FD8C0)) {
        if (!strcmp((char *)&value, D_006FD8C8) || !strcmp((char *)&value, D_006FD8D0))
            id = 11;
        else if (!strcmp((char *)&value, D_006FD8D8) || !strcmp((char *)&value, D_006FD8E0))
            id = 14;
        else if (!strcmp((char *)&value, D_006FD8E8) || (id = 18, !strcmp((char *)&value, D_006FD8F0)))
            id = 17;
    }
    M2C_FIELD(p, u8 **, 0xC) = mgsPauseBackground_create(M2C_FIELD(p, s32 *, 8));
    M2C_FIELD(p, u8 **, 0x10) = mgsPauseMenu_create(M2C_FIELD(p, s32 *, 8));
    M2C_FIELD(p, u8 **, 0x18) = mgsHintScreen_create(M2C_FIELD(p, s32 *, 8), 2, id);
    key = D_006FD8A0;
    M2C_FIELD(p, u8 **, 0x14) = mgsCodecScreen_create(M2C_FIELD(p, s32 *, 8), &key.lo, 2);
    M2C_FIELD(p, u8 **, 0x1C) = mgsSaveScreen_create(M2C_FIELD(p, s32 *, 8), 1);
}
