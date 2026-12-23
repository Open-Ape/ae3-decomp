#include "common.h"
#include "m2c_macros.h"

void * _Znwj(u32);
void func_0015A708();
void func_001656F4();
void func_00168360();
void ** func_001683DC();
void func_00254094(s32, f32);
void func_00255718();
void func_00255B34();
void ** func_00267608();
void func_0026F0A0();
void *** func_00281870();
void *func_002818B8();
void func_00286EA4();
void func_00290630();
void Octaword_fromText();
void func_003648AC();
void func_0036EDFC();
void func_00554290();
extern s32 D_0064943C;
typedef struct { s128 a, b; } Name;
extern const Name D_00701430;
extern M2C_UNK D_00701450;
extern M2C_UNK D_00701458;
extern M2C_UNK D_00701460;

void func_00553F68(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK **temp_v0;
    void *temp_s0;

    s32 handle = D_0064943C;
    temp_s0 = arg0 + 8;
    func_00254094(handle, 60.0f);
    Octaword_fromText(sp, &D_00701450);
    func_003648AC(sp);
    func_0036EDFC(&D_00701458);
    func_00255B34();
    func_00255718(&D_00701460);
    func_00290630(0);
    *(Name *)sp = D_00701430;
    func_002818B8(func_00281870(), sp);
    func_00286EA4(0);
    func_0015A708(temp_s0, arg0 + 0xC);
    func_0015A708(temp_s0, func_00267608());
    func_0015A708(temp_s0, arg0 + 0x10);
    func_0015A708(temp_s0, func_001683DC());
    func_0015A708(temp_s0, arg0 + 0x14);
    func_00168360();
    func_001656F4(0);
    func_0026F0A0();
    temp_v0 = _Znwj(0x2C0);
    func_00554290(temp_v0);
    M2C_FIELD(arg0, M2C_UNK ***, 0x18) = temp_v0;
}
