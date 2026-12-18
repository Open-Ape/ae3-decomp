#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 a, b; } Name;
void *func_0015BA58();
void *func_0015BDE0();
void func_0015BF7C();
M2C_UNK func_001F2138();
M2C_UNK func_00202F20();
M2C_UNK func_00203460();
void func_00204154();
M2C_UNK func_00207D6C();
u8 func_00207F84();
void func_002088E8();
void func_0020A3D4();
void func_0020A3E4();
M2C_UNK func_0022D7B4();
void func_0022DD70();
void func_0022E200();
M2C_UNK func_00246AD4();
s32 func_00255284();
void func_00255784();
void func_0025588C();
M2C_UNK func_00270B24();
void func_002715B0();
s32 func_00271764();
Name *func_0034A7FC(void);
M2C_UNK *func_0034A890(void);
M2C_UNK func_003648AC();
void func_0036EDFC();
void func_003714F4();
extern u8 D_00647930;
extern s32 D_00649670;
extern s32 D_00649678;
extern Name D_006E0380;
extern Name D_006E03A0;
extern M2C_UNK D_006E03C0;

void func_004DDFA4(void *self)
{
    Name name;
    s32 firstID;
    s32 secondID;
    void *second;
    void *key;
    void *first;

    func_0015BF7C(func_0015BA58(func_0015BDE0(), 1));
    if (M2C_FIELD(self, u8 *, 0x50) != 0) {
        func_00203460(self + 0x10, M2C_FIELD(self, s32 *, 0x54) != 1);
    } else {
        func_00202F20(self + 0x10);
    }
    key = self + 0x10;
    name = *(Name *)(self + 0x10);
    func_003648AC(&name);
    func_0036EDFC(&D_006E03C0);
    if (M2C_FIELD(self, u8 *, 0x50) != 0) {
        func_00270B24(key, M2C_FIELD(self, s32 *, 0x58));
        func_0022E200();
        if (D_00647930 != 0) {
            func_002088E8();
        }
    } else {
        func_002715B0(key);
    }
    if (M2C_FIELD(self, s32 *, 0x54) != 2) {
        s32 handle = func_00271764();
        name = D_006E0380;
        func_003714F4(handle, &name, self + 0x30);
    }
    first = self + 0x60;
    func_00207D6C(first, key, M2C_FIELD(self, s32 *, 0x54));
    if (func_00207F84() != 0) {
        /* matching device: hold the first name half in t5. */
        register s128 a asm("t5") = D_006E03A0.a;
        /* matching device: hold the second name half in t6. */
        register s128 b asm("t6") = D_006E03A0.b;
        /* matching device: load the id directly into a0. */
        register s32 id asm("a0") = D_00649670;
        /* matching device: finish loading the id before the two stores. */
        __asm__("" : "+r"(a), "+r"(b) : "r"(id));
        name.a = a;
        name.b = b;
        s32 mode = 0;
        func_00255284(id, &name, mode);
    } else {
        firstID = D_00649670;
        func_00255284(firstID, func_0034A7FC(), 0);
        secondID = D_00649678;
        func_00255284(secondID, func_0034A890(), 0);
    }
    second = self + 0x64;
    func_00255784(key);
    func_0020A3D4(first);
    func_0020A3E4(second);
    func_00246AD4(key);
    func_0022D7B4();
    func_0022DD70(second);
    func_00204154();
    func_0025588C();
    func_001F2138(key);
}
