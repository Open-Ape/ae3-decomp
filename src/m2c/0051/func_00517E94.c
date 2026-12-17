#include "common.h"
#include "m2c_macros.h"

u8 *_Znaj(s32);
float func_0026FA78(void *, f32);
float func_0026FAA0(void *, f32);
void func_0026FAE8();
void func_0026FB24(void *, int);
void func_00518008(void *, void *);
void func_00518848();

void func_00517E94(void *dst, s32 arg1, void *src, s32 arg3) {
    /* matching device: keep copy in t3 across its uses. */
    register u8 *copy asm("t3");
    s32 temp_t7;
    s32 field;
    s32 srcIndex;
    s32 clearIndex;
    u8 *out;
    u8 byte;
    void *temp_t6;

    M2C_FIELD(dst, u8 **, 0x1C) = NULL;
    field = 0;
    M2C_FIELD(dst, s32 *, 0) = arg1;
    M2C_FIELD(dst, f32 *, 4) = (f32)M2C_FIELD(src, f32 *, 8);
    M2C_FIELD(dst, f32 *, 8) = (f32)M2C_FIELD(src, f32 *, 0x14);
    do {
        temp_t7 = field * 4;
        temp_t6 = src + temp_t7;
        field += 1;
        M2C_FIELD((dst + temp_t7), s32 *, 0xC) = (s32)M2C_FIELD(temp_t6, s32 *, 0x84);
    } while (field < 3);
    s32 valid = (u32)(M2C_FIELD(dst, s32 *, 0) - 1) < 2;

    /* matching device: narrow the comparison result before taking the branch. */
    __asm__("" : "+r"(valid));

    if ((u8)valid) {

        func_00518008(dst, src);
        func_00518848(src, arg3);
        return;
    }
    copy = _Znaj(0x23A);

    M2C_FIELD(dst, u8 **, 0x1C) = copy;
    srcIndex = 0;
    M2C_FIELD(dst, s32 *, 0x18) = (s32)M2C_FIELD(src, s32 *, 0xC4);
    do {
        out = copy + srcIndex;
        byte = M2C_FIELD((void *)(srcIndex + (u32)src), u8 *, 0xCC);
        srcIndex += 1;
        *out = byte;
    } while (srcIndex < 0x23A);
    for (clearIndex = 0; clearIndex < 0x23A; clearIndex++)
        M2C_FIELD((void *)(clearIndex + (u32)src), u8 *, 0xCC) = 0;
    func_0026FB24(src, 0);
    func_0026FA78(src, 100.0f);
    if (arg1 == 3) {
        func_0026FAE8(src, 1, 9);
        func_0026FAE8(src, 2, 9);
    }
    func_0026FAA0(src, M2C_FIELD(src, f32 *, 0x18));
}
