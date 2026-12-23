/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void Entity_construct_base();
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void Timer_set(void *, f32);
void func_0037C9E4();
void func_0037CAA4();
void func_0037CC1C();
void func_0037CEF0();
void func_0037D1D8();
void func_0037D5C0();
void func_00383270();
void func_00384540();
extern M2C_UNK TrapSingleEntity_vtable;
extern M2C_UNK D_007194E8;
extern M2C_UNK D_007194F0;

void TrapSingleEntity_construct(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    s32 var_t6;

    *(Name *)sp = Octaword_fromText((const char *)&D_007194E8);
    Entity_construct_base(arg0, &D_007194F0, 0x8B0, sp, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &TrapSingleEntity_vtable;
    Timer_set(arg0 + 0x5C, 0.0f);
    M2C_FIELD(arg0, f32 *, 0x60) = 0.0f;
    func_0037C9E4(arg0 + 0x64, arg0);
    func_0037CAA4(arg0 + 0x68, arg0);
    func_0037CC1C(arg0 + 0x6C, arg0);
    func_0037CEF0(arg0 + 0x74, arg0);
    func_0037D1D8(arg0 + 0x7C, arg0);
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    var_t6 = 0x7F;
    do {
        var_t6 -= 1;
    } while (var_t6 != -1);
    func_0037D5C0(arg0 + 0x8A4);
    func_00384540();
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, u8 *, 0x8A0) = 0;
    func_00383270();
}
