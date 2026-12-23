#include "common.h"
#include "m2c_macros.h"

void func_001EA018();
void func_00255718();
void func_0026CCF0(f32);
void func_0027CE10();
void *** func_00281870();
void *func_002818B8();
s32 func_00281994();
_Bool func_00288498();
void *func_002C5D4C();
u8 *func_002CF078();
void Octaword_fromText();
void func_0036EDFC();
typedef struct { s128 a, b; } Name;
extern const Name D_006F92D0;
extern const Name D_006F92F0;
extern M2C_UNK D_006F9310;
extern M2C_UNK D_006F9320;
extern M2C_UNK D_006F9338;

void func_0054374C(void *arg0) {
    Name name;
    void *temp_v0;

    func_0036EDFC(&D_006F9310);
    func_00255718(&D_006F9320);
    Octaword_fromText(&name, &D_006F9338);
    s128 second = name.b;
    s128 first = name.a;
    M2C_FIELD(arg0, s128 *, 0x20) = first;
    /* matching device: load the pair into separate registers. */
    __asm__("" : "+r"(first), "+r"(second));
    M2C_FIELD(arg0, s128 *, 0x30) = second;
    func_001EA018(&name, 0, 0);
    name = D_006F92D0;
    func_002818B8(func_00281870(), &name);
    func_0027CE10(func_00281994(func_00281870()));
    func_0026CCF0(0.0f);
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    func_00288498(0x21, 8, 0x40);
    func_00288498(0x1B, 0x10, 0x30);
    temp_v0 = func_002C5D4C();
    M2C_FIELD(arg0, void **, 8) = temp_v0;
    name = D_006F92F0;
    M2C_FIELD(arg0, void **, 0xC) = func_002CF078(temp_v0, &name, 1);
}
