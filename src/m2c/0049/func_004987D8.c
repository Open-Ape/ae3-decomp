#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_00114FDC();
void func_00115054();
void func_001161E8();
void func_00116250();
void func_00116664();
void func_00116760();
void func_00118C04();
void func_00126678();
void func_00126734();
void func_0012FA60();
void func_00130CE0();
void func_001316FC();
void func_0013179C();
void func_001326B0();
void func_00132734();
/* Name is passed indirectly by the EE C++ ABI. */
void func_001E9F78(const void *);
void func_00255838();
void ***func_00281870(void);
void func_002819B0();
void func_00287460();
void func_00288530();
void func_00290680();
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void func_0036EE10();
void func_0036EE38();
M2C_UNK **func_00497C90();
M2C_UNK **func_00498A38();
M2C_UNK **func_00498AB8();
extern void *D_006318B4;
extern void *D_006318B8;
extern void *D_006318BC;
extern void *D_006318C0;
extern void *D_006318C4;
extern void *D_006318C8;
extern void *D_006318CC;
extern void *D_006318D0;
extern const Name D_006C5180;
extern s8 D_006C51A0;

s32 func_004987D8(void) {
    Name key;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;

    func_00498A38(1);
    func_00497C90(1);
    func_00498AB8(1);
    func_00115054(D_006318B4);
    temp_s0 = D_006318B4;
    if (temp_s0 != 0) {
        func_00114FDC(temp_s0);
        _ZdlPv(temp_s0);
    }
    func_00116760(D_006318B8);
    temp_s0_2 = D_006318B8;
    if (temp_s0_2 != 0) {
        func_00116664(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    func_0013179C(D_006318BC);
    temp_s0_3 = D_006318BC;
    if (temp_s0_3 != 0) {
        func_001316FC(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    func_00132734(D_006318C0);
    temp_s0_4 = D_006318C0;
    if (temp_s0_4 != 0) {
        func_001326B0(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    func_00130CE0(D_006318C4);
    temp_s0_5 = D_006318C4;
    if (temp_s0_5 != 0) {
        func_0012FA60(temp_s0_5);
        _ZdlPv(temp_s0_5);
    }
    func_00116250(D_006318C8);
    temp_s0_6 = D_006318C8;
    if (temp_s0_6 != 0) {
        func_001161E8(temp_s0_6);
        _ZdlPv(temp_s0_6);
    }
    func_00126734(D_006318D0);
    temp_s0_7 = D_006318D0;
    if (temp_s0_7 != 0) {
        func_00126678(temp_s0_7);
        _ZdlPv(temp_s0_7);
    }
    key = Octaword_fromText((const char *)&D_006C51A0);
    func_001E9F78(&key);
    func_00288530(8);
    func_00288530(0x1A);
    func_00287460();
    func_00290680();
    key = D_006C5180;
    func_002819B0(func_00281870(), &key);
    temp_s0_8 = D_006318CC;
    if (temp_s0_8 != 0) {
        func_00118C04(temp_s0_8);
        _ZdlPv(temp_s0_8);
    }
    func_00255838();
    func_0036EE10();
    func_0036EE38();
    return 2;
}
