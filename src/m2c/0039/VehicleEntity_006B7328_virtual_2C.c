#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

static inline s128 setW(s128 v, f32 w)
{
    /* matching device: insert the scalar as the fourth lane. */
    s128 pair = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), v);
}

void *_Znwj(u32);
s32 func_003216BC(void);
void func_0039ADE4(void *, void *);
void func_0039C920(s32);
void func_0039CD40(void *, s32);
void func_0039F63C(void *);
void func_003A5FA0(void *);
void func_003A6A98(s32, s128);

void VehicleEntity_006B7328_virtual_2C(u8 *arg0)
{
    s32 i;
    void *object;

    arg0[0x8D4] = 1;
    s128 *src = (s128 *)func_003216BC();
    if (src) {
        s128 a = setW(src[3], 1.0f);
        s128 *dst = *(s128 **)(arg0 + 0x960);
        dst[3] = a;
        dst[4] = setW(src[4], 1.0f);
    }
    M2C_FIELD(arg0, s32 *, 0xA54) = 0x1E;
    func_003A5FA0(arg0);
    func_0039F63C(arg0);
    if (M2C_FIELD(arg0, void **, 0x998) == NULL) {
        object = _Znwj(0x50);
        func_0039ADE4(object, arg0);
        M2C_FIELD(arg0, void **, 0x998) = object;
    }
    if (M2C_FIELD(arg0, u8 *, 0x338) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x998), f32 *, 0x44) = 1e7f;
    }
    func_0039CD40(arg0, 2);
    func_0039C920((s32)arg0);
    func_003A6A98((s32)arg0, M2C_FIELD(arg0, s128 *, 0x9B0));
    for (i = 0; i < 7; ++i) {
        u8 *entry = arg0 + i * 0x70;
        /* matching device: reserve t5 while forming the entry address, then reuse it for the loop test. */
        asm("" : : "r"(entry) : "t5");
        if (M2C_FIELD(entry, s32 *, 0xAC8) != 1)
            M2C_FIELD(entry, s32 *, 0xAC8) = 2;
    }
}
