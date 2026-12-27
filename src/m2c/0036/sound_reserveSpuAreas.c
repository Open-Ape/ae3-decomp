#include "common.h"
#include "m2c_macros.h"

s32 SpuLocalMemory_allocateInPart();
s32 SpuLocalMemory_allocate();
extern s32 D_00697F3C;
extern s32 D_00697F40;
extern s32 D_00697F44;
extern s32 D_00697F48;
extern s32 D_00697F4C;
extern s32 D_00697F50;
extern s32 D_00697F54;
extern s32 D_00697F58;
extern s32 D_00697F5C;
extern s32 D_00697F60;
extern s32 D_00697F64;
extern s32 D_00697F68;
extern s32 D_00697F6C;
extern s32 D_00697F70;
extern s32 D_00697F7C;
extern s32 D_00697F80;
extern s32 D_00697F84;
extern s32 D_00697F88;
extern s32 *D_006981C8;
extern M2C_UNK D_00714268;
extern M2C_UNK D_00714278;
extern M2C_UNK D_00714288;
extern M2C_UNK D_007144B0;
extern M2C_UNK D_007144C0;
extern M2C_UNK D_007144C8;
extern M2C_UNK D_007144D8;
extern M2C_UNK D_007144E0;
extern M2C_UNK D_007144F0;

/* Divides the memory of the sound chip once at the start: one fixed area each for cache, resident effects, voices,
 * stage, costume music and streams. */
void sound_reserveSpuAreas(void) {
    D_00697F84 = SpuLocalMemory_allocate(D_006981C8, D_00697F88, &D_007144B0);
    D_00697F5C = SpuLocalMemory_allocate(D_006981C8, D_00697F60, &D_00714268);
    D_00697F64 = SpuLocalMemory_allocate(D_006981C8, D_00697F68, &D_00714278);
    D_00697F44 = SpuLocalMemory_allocate(D_006981C8, D_00697F48, &D_007144C0);
    D_00697F7C = SpuLocalMemory_allocate(D_006981C8, D_00697F80, &D_007144C8);
    D_00697F4C = SpuLocalMemory_allocate(D_006981C8, D_00697F50, &D_007144D8);
    D_00697F3C = SpuLocalMemory_allocate(D_006981C8, D_00697F40, &D_007144E0);
    D_00697F54 = SpuLocalMemory_allocate(D_006981C8, D_00697F58, &D_007144F0);
    D_00697F6C = SpuLocalMemory_allocateInPart(D_006981C8, D_00697F70, &D_00714288, 0);
}
