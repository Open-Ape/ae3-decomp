/* matching device: disable the first scheduling pass for the field copies. */
#include "common.h"
#include "m2c_macros.h"
s32 func_0010B1AC(void);
s32 func_001C07A8(void **, s32);
int func_001C0810(void);
s32 func_00246F88(void *, s32);
extern M2C_UNK D_006B8B80;

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define AT(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define AT(offset) (offset)
#endif

void func_00444004(void *arg0) {
    s32 temp_s1;
    void *temp_v0;

    temp_s1 = func_00246F88(&D_006B8B80, func_001C0810());
    temp_v0 = (void *)func_001C07A8((void **)temp_s1, func_0010B1AC());
    M2C_FIELD(arg0, f32 *, AT(0x1D50)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x28);
    M2C_FIELD(arg0, s32 *, AT(0x1D6C)) = (s32) M2C_FIELD(temp_v0, s32 *, 0xBC);
    M2C_FIELD(arg0, f32 *, AT(0x1D5C)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x78);
    f32 one = 1.0f;
    f32 scale = 0.3f;
    M2C_FIELD(arg0, f32 *, AT(0x1D60)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x7C);
    M2C_FIELD(arg0, f32 *, AT(0x1D64)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x74);
    M2C_FIELD(arg0, f32 *, AT(0x1D68)) = (f32) M2C_FIELD(temp_v0, f32 *, 0xA8);
    M2C_FIELD(arg0, f32 *, AT(0x1D54)) = (f32) M2C_FIELD(temp_v0, f32 *, 0xA0);
    M2C_FIELD(arg0, f32 *, AT(0x1D58)) = (f32) M2C_FIELD(temp_v0, f32 *, 0xA4);
    M2C_FIELD(arg0, f32 *, AT(0x1D70)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x98);
    M2C_FIELD(arg0, f32 *, AT(0x1DB4)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, AT(0x1DBC)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x3C);
    M2C_FIELD(arg0, f32 *, AT(0x1DC0)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x40);
    M2C_FIELD(arg0, f32 *, AT(0x1DC4)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x44);
    M2C_FIELD(arg0, f32 *, AT(0x1DD8)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x9C);
    M2C_FIELD(arg0, f32 *, AT(0x1D88)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x90);
    M2C_FIELD(arg0, f32 *, AT(0x1D8C)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x8C);
    M2C_FIELD(arg0, f32 *, AT(0x1D7C)) = (f32) M2C_FIELD(temp_v0, f32 *, 0xB0);
    /* matching device: keep the source pointer live across the flag store. */
    __asm__("" : "+r"(temp_v0));
    M2C_FIELD(arg0, u8 *, AT(0x102A)) = 1;
    M2C_FIELD(arg0, f32 *, AT(0x1D80)) = (f32) M2C_FIELD(temp_v0, f32 *, 0xAC);
    M2C_FIELD(arg0, f32 *, AT(0x1D84)) = (f32) M2C_FIELD(temp_v0, f32 *, 0xB4);
    M2C_FIELD(arg0, f32 *, AT(0x1D74)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, AT(0x1D78)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, AT(0x1D90)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x6C);
    M2C_FIELD(arg0, f32 *, AT(0x1D94)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x68);
    M2C_FIELD(arg0, f32 *, AT(0x1D98)) = (f32) M2C_FIELD(temp_v0, f32 *, 0x64);
    M2C_FIELD(arg0, f32 *, AT(0x1DB0)) = one;
    M2C_FIELD(arg0, f32 *, AT(0x1030)) = scale;
    M2C_FIELD(arg0, f32 *, AT(0x1034)) = 0.2f;
    M2C_FIELD(arg0, f32 *, AT(0x1D9C)) = one;
    M2C_FIELD(arg0, f32 *, AT(0x1DA0)) = one;
    M2C_FIELD(arg0, f32 *, AT(0x1DA4)) = one;
    M2C_FIELD(arg0, f32 *, AT(0x1DA8)) = one;
    M2C_FIELD(arg0, f32 *, AT(0x1DAC)) = one;
    M2C_FIELD(arg0, f32 *, AT(0x102C)) = scale;
    /* matching device: constrain the lifetime of arg0. */
    __asm__("" : "+r"(arg0));
    M2C_FIELD(arg0, s32 *, AT(0x1038)) = 0;
}
