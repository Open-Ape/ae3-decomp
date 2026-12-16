#include "common.h"
#include "m2c_macros.h"

void func_00255718();
void func_0026CCF0(f32);
_Bool func_00288498();
void *func_002C5D4C();
void * func_002D2B88();
void * func_002D3CCC();
void func_0036EDFC();
extern struct { u8 pad[0x28]; s32 count; } D_00693A28;
extern M2C_UNK D_006F9510;
extern M2C_UNK D_006F9520;

void func_00543FA8(void *arg0) {
    s32 temp_t7;
    void *temp_v0;

    func_0036EDFC(&D_006F9510);
    func_00255718(&D_006F9520);
    func_00288498(0x21, 8, 0x40);
    func_00288498(0x1B, 0x10, 0x30);
    temp_v0 = func_002C5D4C();
    M2C_FIELD(arg0, void **, 8) = temp_v0;
    M2C_FIELD(arg0, void **, 0xC) = func_002D3CCC(temp_v0, 1);
    M2C_FIELD(arg0, void **, 0x10) = func_002D2B88(M2C_FIELD(arg0, void **, 8), 2);
    func_0026CCF0(0.0f);
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    temp_t7 = D_00693A28.count + 1;
    D_00693A28.count = temp_t7;
    if (temp_t7 >= 0x64) {
        D_00693A28.count = 0x63;
    }
}
