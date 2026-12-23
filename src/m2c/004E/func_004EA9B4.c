#include "common.h"
#include "m2c_macros.h"

void func_001F0268();
s32 func_0025B1E0();
void func_0025B208();
void func_0025B284();
void func_0025B2AC();
void func_0025B2E0();
void func_0025B844();
s32 func_0026CC60();
void func_0026CCF0(f32);
void func_0026CD6C(f32);
void func_0026CE64(f32);
_Bool func_00288498(s32, s32, s32);
void func_00288530();
s32 func_002885D8();
void *func_002886C0();
void func_00288AB0();
void func_00288BD4();
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
s32 func_0035E404();
s32 func_0035E4AC();
s32 func_0035E4E4();
s32 func_0035E5FC();
s32 func_00362178(const Name *);
s32 func_003704E8();
s32 func_0037052C();
void *func_0038AA78();
extern M2C_UNK D_00699D38;
extern M2C_UNK D_006E4D50;
extern M2C_UNK D_006E4DB0;
extern M2C_UNK D_006E4DC0;

#ifdef VERSION_SCPS_15096
typedef int v4si __attribute__((vector_size(16)));
extern M2C_UNK D_006E4D40;
void func_001E744C(s32, s32);
void func_001E7464(s32, s32);
void func_001E7484(s32, s32);
void func_001E7490(s32, s32);
void func_001E74CC(s32, s32);
void func_001E7510(s32, v4si);
void func_001E7708(s32, v4si);
s32 func_001E8BE8(const char *, const char *, const Name *);

/* matching device: pack the low words of two floats with an asm ppacw. */
static inline v4si Pair(f32 lo, f32 hi)
{
    v4si r;
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}
#endif

void func_004EA9B4(void *arg0, s32 arg1) {
#ifdef VERSION_SCPS_15096
    Name sound;
#endif
    Name key;
    M2C_UNK var_a1;
    s32 temp_s1;
    s32 temp_v0_3;
    u32 temp_v0;
    void *temp_v0_2;

    void *pad = &D_00699D38;
    temp_v0 = func_0025B1E0(arg1);
    switch (temp_v0) {
    case 0:
        func_00288498(3, 0x10, 0x20);
        temp_s1 = func_002885D8(3, &D_006E4DB0);
        temp_v0_2 = func_002886C0(3);
        M2C_FIELD(temp_v0_2, f32 *, 0x30) = 0.5f;
        M2C_FIELD(temp_v0_2, f32 *, 0x34) = 0.5f;
        M2C_FIELD(temp_v0_2, f32 *, 0x10) = 0.5f;
        M2C_FIELD(temp_v0_2, f32 *, 0x14) = 0.5f;
        func_00288AB0(temp_v0_2, temp_s1, -1, -1);
        M2C_FIELD(temp_v0_2, s32 *, 0x74) = 0x80808080;
        M2C_FIELD(temp_v0_2, s32 *, 0x78) = 0x80808080;
        M2C_FIELD(temp_v0_2, s32 *, 0x7C) = 0x80808080;
        M2C_FIELD(temp_v0_2, s32 *, 0x80) = 0x80808080;
        M2C_FIELD(temp_v0_2, s32 *, 4) = (s32) (M2C_FIELD(temp_v0_2, s32 *, 4) & ~2);
        func_00288BD4(temp_v0_2, 1, 1);
        M2C_FIELD(arg0, void **, 0x23C) = temp_v0_2;
        temp_v0_3 = func_0035E404(&D_006E4DC0);
        M2C_FIELD(arg0, s32 *, 0x250) = temp_v0_3;
        func_0035E4AC(temp_v0_3);
        func_0035E5FC(M2C_FIELD(arg0, s32 *, 0x250), 0);
        func_0025B2AC(arg1);
        func_0026CE64(2.0f);
        var_a1 = 5;
        func_0025B208(arg1, var_a1, 0);
        /* fallthrough */
    default:
        break;
    case 1:
#ifdef VERSION_SCPS_15096
        if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x254)) & 0xFF) {
            func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)));
        }
        sound = Octaword_fromText("COM3_Sword_Swing_Down1");
        func_00362178(&sound);
        key = Octaword_fromText("tri_ending");
        M2C_FIELD(arg0, s32 *, 0x254) = func_001E8BE8((const char *)&D_006E4D40, "passwd_ape6", &key);
        func_001E744C(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)), 1);
        func_001E7484(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)), 1);
        func_001E7490(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)), 0);
        func_001E7464(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)), 1);
        {
            /* matching device: both vectors share the upper half. */
            v4si zw = Pair(0.0f, 1.0f);
            func_001E7708(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)), __builtin_mips5900_ppacw(zw, Pair(1.25f, 1.25f)));
            func_001E7510(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)), __builtin_mips5900_ppacw(zw, Pair(0.53f, 0.742f)));
        }
        func_001E74CC(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)), 0x68);
#endif
        func_0025B2AC(arg1);
        break;
    case 2:
        if (func_0035E4E4(M2C_FIELD(arg0, s32 *, 0x250), 0) != 0) {
            if (((s32)func_0038AA78(pad, 0) != 5) && ((s32)func_0038AA78(pad, 0) != 6)) {
                if ((s32)func_0038AA78(pad, 0) == 9) {
                    goto block_12;
                }
            } else {
block_12:
                key = Octaword_fromText((const char *)&D_006E4D50);
                func_00362178(&key);
                goto block_13;
            }
        } else {
block_13:
            func_0025B284(arg1, 6);
            func_0025B208(arg1, 4, 0);
        }
        break;
    case 3:
        func_0026CD6C(0.25f);
block_15:
        func_0025B284(arg1, 5);
        break;
    case 4:
        func_0026CCF0(0.25f);
        goto block_15;
    case 5:
        if (func_0026CC60() == 0) {
            func_0025B2E0(arg1);
        }
        break;
    case 6:
        if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x254)) & 0xFF) {
            func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x254)));
        }
        func_00288530(3);
        func_0025B844(arg0);
        break;
    }
}
