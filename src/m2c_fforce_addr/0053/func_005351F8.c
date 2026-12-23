/* matching device: -fforce-addr for the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_001E825C();
void func_0024DA28();
void func_0024DAC0();
s32 func_0024DC84();
s32 func_0024DC9C(s32 *, const char *);
int func_00252B3C();
s32 func_00252B8C();
s32 func_00252BC4();
int func_00252C18();
s32 func_00252C70();
s32 func_00252CF0();
void * func_00252D10();
void func_00252D28();
void **func_00252E1C(void);
M2C_UNK MonkeyDB_construct();
void func_0026CD6C(f32);
void func_0026DD4C();
void func_0026DDC8();
void func_0026DF50();
M2C_UNK func_0027CE10();
void ***func_00281870(void);
s32 func_002818B8();
s32 func_00281994();
_Bool func_00288498(s32, s32, s32);
void func_00535624();
M2C_UNK func_00535724();
M2C_UNK func_00535940();
M2C_UNK func_00535C10();
void func_00535E1C();
extern M2C_UNK D_006F2770;
extern M2C_UNK D_006F27B8;
extern M2C_UNK D_006F2C30;
extern M2C_UNK D_006F2C40;
extern M2C_UNK D_006F2C50;
extern M2C_UNK D_006F2C70;
extern M2C_UNK D_006F2C78;
extern M2C_UNK D_006F2C88;
extern M2C_UNK D_006F2CA8;
extern M2C_UNK D_006F2CD0;
extern M2C_UNK D_006F2CD8;
extern M2C_UNK D_006F2CF0;
extern M2C_UNK D_0073FE20;

void func_005351F8(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    M2C_UNK sp10;
    void **temp_s1;
    s32 temp_s2;
    s32 temp_s2_2;
    void *temp_s4;
    void *temp_s6;
    void *temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xC) == 0) {
        M2C_FIELD(arg0, s32 *, 8) = 0;
        temp_s6 = arg0 + 0x2E0;
        M2C_FIELD(arg0, s32 *, 0x18) = 0;
        func_0027CE10(func_002818B8(func_00281870(), &D_0073FE20));
        func_0027CE10(func_00281994(func_00281870()));
        temp_s1 = func_00252E1C();
        func_0024DA28(&sp10);
        func_00252B3C(temp_s1, &D_006F2C50, func_00252C18(temp_s1), 0);
        func_00252BC4(temp_s1, &sp10, &D_006F2C30, &D_006F2C70);
        temp_s4 = _Znwj(8);
        temp_s2 = func_0024DC84(&sp10, &D_006F2C40);
        MonkeyDB_construct(temp_s4, temp_s2, func_0024DC9C(&sp10, (const char *)&D_006F2C40), 1);
        M2C_FIELD(arg0, void **, 0x1C) = temp_s4;
        func_00252B8C(temp_s1, &D_006F2C88);
        func_00252B3C(temp_s1, &D_006F2CA8, func_00252C18(temp_s1), 0);
        func_00252BC4(temp_s1, &sp10, &D_006F2C30, &D_006F2CD0);
        temp_s2_2 = func_0024DC84(&sp10, &D_006F2C78);
        func_001E825C(temp_s2_2, func_0024DC9C(&sp10, (const char *)&D_006F2C78), &D_006F27B8, 2);
        func_0026DD4C(sp, func_00252B3C(temp_s1, &D_006F2770, func_00252C18(temp_s1), 0));
        func_0026DF50(sp);
        func_0026DDC8(sp);
        M2C_FIELD(arg0, s32 *, 0x10) = func_00252C70(temp_s1, &D_006F2CF0, func_00252C18(func_00252E1C()), 0x40, -1, -1);
        func_00252CF0(temp_s1, 1);
        temp_v0 = func_00252D10(temp_s1, M2C_FIELD(arg0, s32 *, 0x10));
        func_00252D28(temp_s1, M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(temp_v0, s32 *, 0x14), 2, M2C_FIELD(temp_v0, s32 *, 0x18));
        func_00288498(0x1D, 0x40, 0x40);
        func_00288498(0x1E, 0x40, 0x40);
        func_00535C10(temp_s6, M2C_FIELD(arg0, s32 *, 0x10), &D_006F2CD8, 0x1D);
        func_00535940(arg0 + 0x140, &D_006F2CD8, 0x1E);
        func_00535724(arg0 + 0x70, &D_006F2CD8, 0x1E, M2C_FIELD(arg0, void **, 0x1C));
        func_00535624(arg0 + 0x20, 0x200, 0x1C0);
        func_00535E1C(temp_s6, 0);
        M2C_FIELD(arg0, _Bool *, 0xC) = 1U;
        M2C_FIELD(arg0, f32 *, 0x14) = 1.0f;
        func_0026CD6C(0.5f);
        func_0024DAC0(&sp10);
    }
}
