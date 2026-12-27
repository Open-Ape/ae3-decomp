#include "common.h"
#include "m2c_macros.h"

M2C_UNK PackDirectory_construct(void *, void *);
void stageFiles_endPreload(void);
void MemoryCard_construct(void *);
M2C_UNK screenFade_fromBlack(f32);
void mgsSaveScreen_resetBorder(s32, s32);
void *_Znwj(M2C_UNK);
M2C_UNK MemoryCard_forgetCard(M2C_UNK *);
M2C_UNK mgsSaveScreen_loadCardLayouts(void *);
extern void *D_00693CCC;
extern M2C_UNK D_006FCD28;
extern s8 D_0072C798;
extern M2C_UNK D_00771530;

/* Opens the save screen: loads its pictures, clears the list of files and has the memory card looked at anew. */
void mgsSaveScreen_open(void) {
    s32 *var_a0;
    s32 var_t7;
    void *temp_s1;
    void *temp_v0;

    temp_s1 = D_00693CCC;
    M2C_FIELD(temp_s1, s32 *, 0x55C) = 0;
    M2C_FIELD(temp_s1, s16 *, 0x564) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x56C) = 0;
    mgsSaveScreen_resetBorder(M2C_FIELD(temp_s1, s32 *, 0x548), (s32) (temp_s1 + 0x20));
    screenFade_fromBlack(0.3f);
    stageFiles_endPreload();
    if (M2C_FIELD(temp_s1, void **, 0x540) == NULL) {
        temp_v0 = _Znwj(0x40);
        PackDirectory_construct(temp_v0, &D_006FCD28);
        M2C_FIELD(temp_s1, void **, 0x540) = temp_v0;
    }
    mgsSaveScreen_loadCardLayouts(temp_s1);
    var_a0 = temp_s1 + 0x580;
    var_t7 = 4;
    do {
        *var_a0 = 0;
        var_t7 -= 1;
        var_a0 += 4;
    } while (var_t7 >= 0);
    if (D_0072C798 == 0) {
        MemoryCard_construct(&D_00771530);
        D_0072C798 = 1;
    }
    MemoryCard_forgetCard(&D_00771530);
}
