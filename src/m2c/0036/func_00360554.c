#include "common.h"
#include "m2c_macros.h"
void func_00626C68();
void func_00626C70();
void func_00626FB0();
void func_00627128();
void * func_001EF4CC();
void func_001EF664();
void func_001EF708();
s32 func_001EF82C();
typedef struct { s32 begin, end, limit; } Vec;
Vec func_001F28C4(void *, u8);
s32 *func_00360204();
s32 func_0036BBE0();
M2C_UNK func_0036BE30();
s32 func_003704E8();
s32 func_003705AC();
void func_004C59CC();
void func_004C5AFC();
void func_005B6888();
void func_00626D48();
void * func_00627248();
void * func_00627718();
M2C_UNK sprintf();
u32 strlen(const char *);
extern void *D_00697F10;
extern M2C_UNK D_007140E0;
extern M2C_UNK D_00714130;
extern u8 D_0072BFB4;
void *_Znwj(u32);

s32 func_00360554(s32 arg0, const char *arg1, const char *arg2, s32 arg3) {
    u8 sp[0xC0];
    /* matching device: share the allocator address across temporary strings. */
    register void *alloc asm("s3") = sp + 0x10;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *var_s1;

    func_00627128(sp, arg1, alloc);
    /* matching device: retain the alloc value at the string operation. */
    __asm__("" : "+r"(alloc));
    func_00626FB0(&M2C_FIELD(sp, s32 *, 0x30), sp);
    M2C_FIELD(sp, Vec *, 0x20) = func_001F28C4(&M2C_FIELD(sp, s32 *, 0x30), 0x2F);
    func_00627718(sp, M2C_FIELD(sp, s32 *, 0x24) - 4);
    func_004C59CC(M2C_FIELD(sp, s32 *, 0x20), M2C_FIELD(sp, s32 *, 0x24), 0);
    func_004C5AFC(M2C_FIELD(sp, s32 *, 0x20), (s32) (M2C_FIELD(sp, s32 *, 0x28) - M2C_FIELD(sp, s32 *, 0x20)) >> 2);
    func_00626D48(M2C_FIELD(sp, s32 *, 0x30) - 0xC, alloc);
    func_00626C70(alloc);
    func_00626C68(&M2C_FIELD(sp, s32 *, 0x30));
    var_s1 = func_00360204(arg0, sp);
    if (var_s1 == (void *)func_003705AC()) {
        temp_s1 = func_003704E8(func_001EF82C(func_003704E8(M2C_FIELD(D_00697F10, s32 *, 0xC)), &D_007140E0));
        temp_v0 = _Znwj(0x30);
        func_005B6888(temp_v0);
        temp_v0_2 = func_001EF4CC(temp_s1, temp_v0);
        var_s1 = temp_v0_2;
        func_0036BE30(func_003704E8(temp_v0_2), arg1, arg2, arg3);
        temp_s0 = func_003704E8(var_s1) + 0x1C;
        func_00627248(temp_s0, arg1, strlen(arg1));
        temp_s0_2 = func_003704E8(var_s1) + 0x20;
        func_00627248(temp_s0_2, arg2, strlen(arg2));
        func_00627128(&M2C_FIELD(sp, s32 *, 0x30), arg1, alloc);
        temp_a0 = func_003704E8(var_s1);
        *(u8 *)(M2C_FIELD(sp, void **, 0x0) + M2C_FIELD(M2C_FIELD(sp, void **, 0x0), s32 *, -0xC)) = D_0072BFB4;
        func_001EF664(temp_a0, M2C_FIELD(sp, void **, 0x0));
        sprintf(&M2C_FIELD(sp, M2C_UNK *, 0x40), &D_00714130, func_0036BBE0(func_003704E8(var_s1)));
        func_001EF708(func_003704E8(var_s1), &M2C_FIELD(sp, M2C_UNK *, 0x40));
        func_00626D48(M2C_FIELD(sp, s32 *, 0x30) - 0xC, alloc);
        func_00626C70(alloc);
        func_00626C68(&M2C_FIELD(sp, s32 *, 0x30));
    }
    func_00626D48(M2C_FIELD(sp, void **, 0x0) - 0xC, alloc);
    func_00626C70(alloc);
    func_00626C68(sp);
    return (s32)var_s1;
}
