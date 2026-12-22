#include "common.h"
#include "m2c_macros.h"

void func_00332428();
void func_00345520(void *, f32);
f32 func_0036F548(M2C_UNK *, f32, f32);
extern const f32 D_00635484;
extern M2C_UNK D_00698E48;

#ifdef VERSION_SCPS_15096
typedef float Vec4 __attribute__((vector_size(16)));

/* A random number between two limits, drawn from the VU0 generator. */
static inline f32 random_between(f32 low, f32 high)
{
    /* matching device: the constant and the drawn number have fixed VU registers. */
    register Vec4 one asm("vf0");
    register Vec4 drawn asm("vf1");
    f32 unit;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. */
    __asm__ volatile("vrnext.x %0,R" : "=j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    /* matching device: read the low vector word as a float. */
    __asm__("sll %0,%1,0" : "=r"(unit) : "r"(drawn));
    return low + (high - low) * unit;
}
#endif

void func_0059E768(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if ((u32) (M2C_FIELD(M2C_FIELD(temp_s0, void **, 0x40C), s32 *, 0x18) - 0x10) < 2U) {
        M2C_FIELD(temp_s0, s32 *, 0x244) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x240) = 0;
        M2C_FIELD(temp_s0, f32 *, 0x24C) = -40.0f;
        M2C_FIELD(arg0, s32 *, 0x1D4) = 0x270F;
        M2C_FIELD(temp_s0, f32 *, 0x254) = -40.0f;
        M2C_FIELD(temp_s0, f32 *, 0x250) = -40.0f;
        M2C_FIELD(arg0, f32 *, 0x1F8) = 10.0f;
    } else {
        func_00345520(temp_s0, 0.4f);
        if (M2C_FIELD(arg0, s8 *, 0x1D0) != 0) {
            M2C_FIELD(temp_s0, f32 *, 0x24C) = 78.0f;
            M2C_FIELD(temp_s0, s32 *, 0x84C) = 2;
            M2C_FIELD(temp_s0, f32 *, 0x254) = 78.0f;
            M2C_FIELD(temp_s0, f32 *, 0x250) = 78.0f;
            M2C_FIELD(temp_s0, s32 *, 0x244) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x240) = 0;
        } else {
            func_00345520(temp_s0, -156.0f);
        }
        M2C_FIELD(arg0, f32 *, 0x1F8) = 99999.0f;
        M2C_FIELD(arg0, s32 *, 0x1D4) = (s32) (D_00635484 * 0.9f);
    }
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 0;
    func_00332428(temp_s0 + 0x2E8, 0xA);
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, f32 *, 0x1FC) = (f32) (s32) (random_between(0.15f, 0.4f) * D_00635484);
#else
    M2C_FIELD(arg0, f32 *, 0x1FC) = (f32) (s32) (func_0036F548(&D_00698E48, 0.15f, 0.4f) * D_00635484);
#endif
}
