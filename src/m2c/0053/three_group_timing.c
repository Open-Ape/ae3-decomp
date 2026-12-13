#include "common.h"
#include "m2c_macros.h"

void func_0038D2DC(void *, s32);
void func_0038DA5C(void *, s32);
void *_Znwj(M2C_UNK);
M2C_UNK func_0038D610(void *, M2C_UNK);
s32 func_0038FCC4(void *, M2C_UNK *, M2C_UNK *, M2C_UNK *);
extern void *D_006A3320;
extern M2C_UNK D_006F3938;
extern M2C_UNK D_006F3940;
extern M2C_UNK D_006F3D58;

extern const float D_006F3D64[];
void func_005383EC(void **groups) {
    s32 remaining;
    void **slot;
    void *group;

    slot = groups;
    remaining = 2;
    do {
        group = _Znwj(0x1C);
        *slot = group;
        M2C_FIELD(group, s32 *, 0) = 0;
        M2C_FIELD(group, s32 *, 8) = 0;
        M2C_FIELD(group, s32 *, 4) = 0;
        M2C_FIELD(group, s32 *, 0xC) = 0;
        M2C_FIELD(group, s32 *, 0x10) = 0;
        M2C_FIELD(group, s32 *, 0x14) = 0;
        if (D_006A3320 == NULL) {
            D_006A3320 = _Znwj(1);
        }
        remaining -= 1;
        func_0038D2DC(group, func_0038FCC4(D_006A3320, &D_006F3D58, &D_006F3938, &D_006F3940));
        func_0038D610(group, 6);
        func_0038DA5C(*slot, 0xC);
        slot++;
    } while (remaining >= 0);
    /* The first group supplies the end time for this three-group sequence. */
    float end = *(float *)(*(char **)*groups + 8);
    M2C_FIELD(groups, s32 *, 0x1C) = 0;
    M2C_FIELD(groups, s32 *, 0x10) = 0;
    M2C_FIELD(groups, s8 *, 0x18) = 0;
    __asm__ volatile("" ::: "memory");
    const float *offset = D_006F3D64;
    __asm__("" : "+r"(offset) : "f"(end));
    M2C_FIELD(groups, float *, 0xC) = end - *offset;
}
