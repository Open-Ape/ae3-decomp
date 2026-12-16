#include "common.h"
#include "m2c_macros.h"

void * _Znwj(u32);
void func_0015A708();
void func_001656F4();
void func_00168360();
void ** func_001683DC();
s32 func_00236928();
void func_00255718();
void * func_002559A0();
void func_0026706C();
void ** func_00267608();
void func_0026F0A0();
void func_00271360();
void *** func_00281870();
struct Obj *func_002818B8();
void func_00284118();
void func_00286EA4();
void func_00290630();
void func_0036EDFC();
void func_004DEAF8();
extern struct { s32 field0, mode; f32 value; } D_00649910;
typedef struct { s128 a, b; } Name;
extern const Name D_006E0430;
extern M2C_UNK D_006E0450;
extern M2C_UNK D_006E0460;

void func_004DE7D0(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK **temp_v0;
    void *temp_s0;

    temp_s0 = arg0 + 8;
    func_0036EDFC(&D_006E0450);
    func_00271360();
    if (func_00236928() == 0) {
        D_00649910.value = 100.0f;
        D_00649910.mode = 3;
    }
    func_00255718(&D_006E0460);
    func_00290630(0);
    *(Name *)sp = D_006E0430;
    func_002818B8(func_00281870(), sp);
    func_0026706C(func_002559A0());
    func_00286EA4(0);
    func_0015A708(temp_s0, arg0 + 0xC);
    func_0015A708(temp_s0, func_00267608());
    func_0015A708(temp_s0, arg0 + 0x10);
    func_0015A708(temp_s0, func_001683DC());
    func_0015A708(temp_s0, arg0 + 0x14);
    func_00168360();
    func_001656F4(0);
    func_00284118(0x80);
    func_0026F0A0();
    temp_v0 = _Znwj(0x850);
    func_004DEAF8(temp_v0);
    M2C_FIELD(arg0, M2C_UNK ***, 0x1C) = temp_v0;
}
