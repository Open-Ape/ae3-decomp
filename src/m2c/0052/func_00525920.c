#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCES_53642
#define OBJECT_SIZE 0x34
#else
#define OBJECT_SIZE 0x30
#endif

void *_Znwj(u32);
s32 func_00236674();
void func_0024B820();
void func_0024B828();
/* This caller also passes 0.0f in $f12. */
void func_002A9FDC(s32, f32);
void func_002AB7B4();
void func_002AC3B0();
void func_002AC5E0();
void func_002AD2E0();
void func_002ADBE0();
f32 func_002AE990(s32 *);
void func_002AEC88();
void func_002AEE28();
void func_002AF478();
void func_002AF860();
void func_002AFF08();
void func_002AFF64();
void func_002B0840();
void func_002B0914();
void func_002B1258();
void func_002B14AC();
void func_002B19D4();
void func_002B1AB0();
void func_002B20C0();
void func_002B2348();
void func_002B2B30();
void func_002B2C18();
void func_002B2FE8();
void func_002B301C();
void func_002B3354();
void func_002B33AC();
void func_002B3630();
void func_002B3924();
void func_002B392C();
void func_002B3F04();
void func_002B3F0C();
void func_002B6D68();
void func_002B707C();
void func_0038C638();
void func_0038C6B4();
void func_0038CFD0();
void func_0038CFD8();
M2C_UNK **func_00498A38(s32);
M2C_UNK **func_004F05E8(s32);
M2C_UNK **func_005254DC(s32);
M2C_UNK **func_0052555C(s32);
M2C_UNK **func_005255DC(s32);
M2C_UNK **func_0052565C(s32);
M2C_UNK **func_005256DC(s32);
M2C_UNK **func_0052575C(s32);
M2C_UNK **func_005257DC(s32);
M2C_UNK **func_0052585C(s32);
extern f32 D_00635488;
extern u8 D_006354F6;
extern u8 D_00635548;
extern f32 D_00691FEC;
extern void *D_00691FF0;
extern s32 D_00691FF4;
extern void *D_00691FF8;
extern void *D_00691FFC;
extern void *D_00692000;
extern s32 *D_00692004;
extern void *D_00692008;
extern void *D_0069266C;
extern M2C_UNK D_006EF958;

void func_00525920(void) {
    void *temp_s0;
    void *temp_s0_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    func_0024B820(&D_006EF958, 0x80000080);
    if (D_00635548 != 0) {
        if (D_006354F6 == 0) {
            func_002B707C(D_00691FF0);
            func_002AC5E0(D_00691FF8);
            func_002AF860(D_00691FFC);
            func_002AEE28(D_00692000);
            if (func_00236674() == 0) {
                func_002ADBE0(D_00692004);
            }
            func_002AB7B4(D_00691FF4);
            func_0038C6B4(D_00692008);
            func_002B14AC(func_0052565C(0));
            temp_s0 = func_0052565C(0);
            M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (func_002AE990(D_00692004) - M2C_FIELD(D_00692004, f32 *, 0x18));
            func_002B1AB0(func_005256DC(0));
            func_002B2348(func_005255DC(0));
            func_002B2C18(func_0052575C(0));
            func_002B301C(func_005257DC(0));
            func_002B33AC(func_0052585C(0));
            if (D_0069266C == NULL) {
                temp_v0 = _Znwj(OBJECT_SIZE);
                func_002B3630(temp_v0);
                D_0069266C = temp_v0;
            }
            func_002B392C(D_0069266C);
            func_002B3F0C(func_004F05E8(0));
            func_002B0914(func_0052555C(0));
            func_002AFF64(func_005254DC(0));
        }
    } else {
        func_002B6D68(D_00691FF0);
        func_002AC3B0(D_00691FF8);
        func_002AF478(D_00691FFC);
        func_002AEC88(D_00692000);
        func_002A9FDC(D_00691FF4, 0.0f);
        func_002B1258(func_0052565C(0));
        func_002B19D4(func_005256DC(0));
        func_002B20C0(func_005255DC(0));
        if (func_00236674() == 0) {
            func_002AD2E0(D_00692004);
        }
        func_0038C638(D_00692008);
        func_0038CFD0(func_00498A38(0));
        func_0038CFD8(func_00498A38(0));
        func_002B2B30(func_0052575C(0));
        func_002B2FE8(func_005257DC(0));
        func_002B3354(func_0052585C(0));
        if (D_0069266C == NULL) {
            temp_v0_2 = _Znwj(OBJECT_SIZE);
            func_002B3630(temp_v0_2);
            D_0069266C = temp_v0_2;
        }
        func_002B3924(D_0069266C);
        func_002B3F04(func_004F05E8(0));
        func_002B0840(func_0052555C(0));
        func_002AFF08(func_005254DC(0));
        if (D_006354F6 == 0) {
            func_002B707C(D_00691FF0);
            func_002AC5E0(D_00691FF8);
            func_002AF860(D_00691FFC);
            func_002AEE28(D_00692000);
            func_002AB7B4(D_00691FF4);
            if (func_00236674() == 0) {
                func_002ADBE0(D_00692004);
            }
            func_0038C6B4(D_00692008);
            func_002B14AC(func_0052565C(0));
            temp_s0_2 = func_0052565C(0);
            M2C_FIELD(temp_s0_2, f32 *, 0x10) = (f32) (func_002AE990(D_00692004) - M2C_FIELD(D_00692004, f32 *, 0x18));
            func_002B1AB0(func_005256DC(0));
            func_002B2348(func_005255DC(0));
            func_002B2C18(func_0052575C(0));
            func_002B301C(func_005257DC(0));
            func_002B33AC(func_0052585C(0));
            if (D_0069266C == NULL) {
                temp_v0_3 = _Znwj(OBJECT_SIZE);
                func_002B3630(temp_v0_3);
                D_0069266C = temp_v0_3;
            }
            func_002B392C(D_0069266C);
            func_002B3F0C(func_004F05E8(0));
            func_002B0914(func_0052555C(0));
            func_002AFF64(func_005254DC(0));
        }
        D_00691FEC += D_00635488;
    }
    func_0024B828(&D_006EF958);
}
