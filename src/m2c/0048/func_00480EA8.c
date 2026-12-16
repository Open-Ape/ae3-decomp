#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_0010CD14(void **);
void func_0020AF68(void *);
struct Entry *func_0020B130(const void *);
void *func_00239324(s32, s32, s128, s128, s32);
void func_0028552C(void *, s128, void *, u8, f32);
typedef struct { s128 a, b; } Name;
Name func_0035AB88(const char *);
void func_0044BE94(void *);
extern M2C_UNK D_006C0100;
extern M2C_UNK D_006C1048;
extern M2C_UNK D_006C1058;

/* matching device: pack the offset lanes with m2c_ee_vec4_bits. */
void func_00480EA8(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));

    *(Name *)(sp) = func_0035AB88((const char *)&D_006C0100);
    func_0028552C((sp + 0x20), M2C_FIELD(arg0, s128 *, 0xF0), func_0020B130(sp), 4, 3.0f);
    if (M2C_FIELD(sp, u8 *, 0x28) != 0) {
        func_0010CD14(arg0 + 0x440);
        *(Name *)(sp) = func_0035AB88((const char *)&D_006C1048);
        func_00239324((s32)sp, (s32)&D_006C1058, M2C_FIELD(arg0, s128 *, 0xF0), m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f), M2C_FIELD(arg0, s32 *, 0x240));
        func_0020AF68(arg0);
    }
    func_0044BE94((sp + 0x20));
}
