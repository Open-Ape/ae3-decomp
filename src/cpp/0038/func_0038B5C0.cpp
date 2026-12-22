#include "m2c_ee_packed.h"
#include "quadword_pair.h"

/* Inferred from the 32-byte stride and the positioning calls. */
struct DisplayRow {
    s32 type, unk4, handle;
    f32 x, y;
    u8 pad[12];
};
struct DisplayPanel {
    s32 unk0;
    DisplayRow rows[];
};

extern "C" {
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
void func_001E744C(void *, s32);
void func_001E7708(void *, m2c_ee_v4si);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, m2c_ee_v4si);
#else
void func_001E7614(void *, m2c_ee_v4si, u8);
#endif
void func_001E7510(void *, m2c_ee_v4si);
void func_001E3F64(void *, s32);
}

extern "C" void func_0038B5C0(DisplayPanel *panel, u32 index, const char *name, const char *key,
                              QuadwordPair desc)
{
    /* matching device: shift by the 32-byte stride to keep the panel base first
       for the handle and X. The type and Y use the row array base. */
#define ROW (((DisplayPanel *)((u8 *)panel + (index << 5)))->rows[0])
    if ((u8)func_0037052C(ROW.handle))
        func_001F0268((void *)func_003704E8(ROW.handle));

    DisplayRow *rows = panel->rows;
    switch (rows[index].type) {
    case 0:
        ROW.handle = func_001E8BE8(name, key, desc);
        func_001E744C((void *)func_003704E8(ROW.handle), 1);
        func_001E7708((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(0.6f, 0.6f, 1, 1));
#ifdef VERSION_SCPS_15096
        func_001E7614((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(42, 290, 1, 1));
#else
        func_001E7614((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(42, 290, 1, 1), 0);
#endif
        break;
    case 1:
        ROW.handle = func_001E8BE8(name, key, desc);
        func_001E744C((void *)func_003704E8(ROW.handle), 1);
        func_001E7708((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(0.73f, 0.82f, 1, 1));
#ifdef VERSION_SCPS_15096
        func_001E7614((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(38, 320, 1, 1));
#else
        func_001E7614((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(38, 320, 1, 1), 0);
#endif
        break;
    case 3:
        ROW.handle = func_001E8BE8(name, key, desc);
        func_001E744C((void *)func_003704E8(ROW.handle), 1);
        func_001E7510((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(ROW.x + 0.026f, rows[index].y + 0.035f, 1, 1));
        break;
    case 4:
        ROW.handle = func_001E8BE8(name, key, desc);
        func_001E7510((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(ROW.x - 0.04f, rows[index].y, 1, 1));
        break;
    case 5:
        ROW.handle = func_001E8BE8(name, key, desc);
        func_001E744C((void *)func_003704E8(ROW.handle), 1);
        func_001E7510((void *)func_003704E8(ROW.handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(ROW.x + 0.026f, rows[index].y + 0.035f, 1, 1));
        func_001E3F64((void *)func_003704E8(ROW.handle), 30);
        break;
    }
#undef ROW
}
