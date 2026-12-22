#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);
void *func_0028A31C(void);
void func_0028ACAC(void *);
void func_002ABCA0(void *, f32, f32);
M2C_UNK func_002B0108(void *, f32, f32);
void func_002B18D8(void *, f32, f32, f32);
void func_002B19B8(void *, f32);
void func_002B20AC(void *);
void func_002B8354(void *, f32, f32);
void func_0038C16C(void *);
void *func_00498A38(s32);
void *func_004F05E8(s32);
void *func_005254DC(s32);
void *func_0052555C(s32);
void *func_005255DC(s32);
void *func_0052565C(s32);
void *func_005256DC(s32);
void *func_0052575C(s32);
void *func_005257DC(s32);
void *func_0052585C(s32);
void *_Znwj(M2C_UNK);                               /* extern */
M2C_UNK func_002A982C(void *);                      /* extern */
M2C_UNK func_002A9F04(void *);                      /* extern */
M2C_UNK func_002AC168(void *);                      /* extern */
M2C_UNK func_002ACF88(void *);                      /* extern */
M2C_UNK func_002AEAD4(void *);                      /* extern */
M2C_UNK func_002AF228(void *);                      /* extern */
M2C_UNK func_002B0810(void *, s32, f32, f32); /* extern */
M2C_UNK func_002B1238(void *, f32);             /* extern */
M2C_UNK func_002B3630(void *);                      /* extern */
M2C_UNK func_002B6294(void *);                      /* extern */
M2C_UNK func_002B6974(void *);                      /* extern */
#ifdef VERSION_SCPS_15096
M2C_UNK func_0038C1A0(void *, M2C_UNK); /* extern */
#else
M2C_UNK func_0038C1A0(void *, M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
#endif
extern void *D_00691FF0;
extern void *D_00691FF4;
extern void *D_00691FF8;
extern void *D_00691FFC;
extern void *D_00692000;
extern void *D_00692004;
extern void *D_00692008;
extern void *D_0069266C;
extern void *D_006A3318;
extern void *D_006A331C;
extern void *D_006AE478;
extern void *D_006AE47C;
extern void *D_006AFAD0;
extern void *D_006AFAD4;
extern M2C_UNK D_006EF938;
extern M2C_UNK D_006EF940;

void func_00291918(void) {
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;

    func_00288498(1, 0x20, 0);
    func_00288498(3, 0x40, 0);
    func_00288498(4, 0x40, 0);
    func_00288498(5, 0x40, 0);
    func_00288498(6, 0x20, 0);
    func_00288498(7, 0x20, 0);
    func_0028ACAC(func_0028A31C());
    temp_v0 = _Znwj(0x294);
    func_002A982C(temp_v0);
    D_00691FF4 = temp_v0;
    if (temp_v0 != NULL) {
        D_006A3318 = temp_v0;
    }
    func_002ABCA0(D_00691FF4, 1.0f, 0.08f);
    temp_v0_2 = _Znwj(0x200);
    func_002B6294(temp_v0_2);
    D_00691FF0 = temp_v0_2;
    if (temp_v0_2 != NULL) {
        D_006A331C = temp_v0_2;
    }
    func_002B8354(D_00691FF0, 1.0f, 0.08f);
    temp_v0_3 = _Znwj(0x50);
    func_002AC168(temp_v0_3);
    D_00691FF8 = temp_v0_3;
    if (temp_v0_3 != NULL) {
        D_006AE478 = temp_v0_3;
    }
    temp_v0_4 = _Znwj(0x34);
    func_002AF228(temp_v0_4);
    D_00691FFC = temp_v0_4;
    if (temp_v0_4 != NULL) {
        D_006AE47C = temp_v0_4;
    }
#ifdef VERSION_SCPS_15096
    /* matching device: leave s2 free for the later singleton lookup. */
    register s32 scratch __asm__("s2");
    __asm__ volatile ("" : "=r"(scratch));
#endif
    temp_v0_5 = _Znwj(0x28);
    func_002AEAD4(temp_v0_5);
    D_00692000 = temp_v0_5;
    if (temp_v0_5 != NULL) {
        D_006AFAD0 = temp_v0_5;
    }
    temp_v0_6 = _Znwj(0x70);
    func_002ACF88(temp_v0_6);
    D_00692004 = temp_v0_6;
    if (temp_v0_6 != NULL) {
        D_006AFAD4 = temp_v0_6;
    }
    temp_v0_7 = _Znwj(0x60);
    func_0038C16C(temp_v0_7);
    D_00692008 = temp_v0_7;
#ifdef VERSION_SCPS_15096
    func_0038C1A0(temp_v0_7, 1);
#else
    func_0038C1A0(temp_v0_7, 1, &D_006EF938, &D_006EF940);
#endif
    temp_v0_8 = func_004F05E8(0);
    M2C_FIELD(temp_v0_8, s8 *, 0xC) = 0;
    M2C_FIELD(temp_v0_8, s32 *, 8) = 0;
    M2C_FIELD(temp_v0_8, s8 *, 0x1C) = 0;
    func_002B0108(func_005254DC(0), 0.0f, 0.0f);
    func_002B0810(func_0052555C(0), 0, 0.0f, 0.0f);
    func_002B1238(func_0052565C(0), 0.0f);
    temp_v0_9 = func_005256DC(0);
    func_002B18D8(temp_v0_9, 0.0f, 0.0f, 0.0f);
    func_002B19B8(temp_v0_9, 0.0f);
    func_002B20AC(func_005255DC(0));
    func_0052575C(0);
    func_005257DC(0);
    func_0052585C(0);
    if (D_0069266C == NULL) {
#ifdef VERSION_SCES_53642
        temp_v0_10 = _Znwj(0x34);
#else
        temp_v0_10 = _Znwj(0x30);
#endif
        func_002B3630(temp_v0_10);
        D_0069266C = temp_v0_10;
    }
    func_00498A38(0);
    func_002A9F04(D_00691FF4);
    func_002B6974(D_00691FF0);
}
