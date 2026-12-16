#include "common.h"
#include "m2c_macros.h"
void func_0054221C(void *, void *);
void func_00542294(void *);
void func_005422B4(void *, void *);
void func_0054232C(void *);
void func_00626C70(void *);
typedef struct { s32 len, cap, refs; u8 text[1]; } EmptyRep;
extern EmptyRep D_00772900;

void func_002BAE14(void *arg0) {
    u8 storage[80] __attribute__((aligned(16)));
    void *temp_s1;
    /* matching device: pin temp_s2 to its original register. */
    register void *temp_s2 asm("s2");

    M2C_FIELD(arg0, void **, 0xC) = 0;
    /* matching device: keep the string representation address available for the reference count. */
    register EmptyRep *rep asm("t5") = &D_00772900;
    M2C_FIELD(arg0, void **, 0x18) = rep->text;
    rep->refs++;
    temp_s1 = arg0 + 0x34;
    temp_s2 = arg0 + 0x40;

    M2C_FIELD(arg0, void **, 0x10) = 0;
    M2C_FIELD(arg0, f32 *, 0x14) = 0;
    func_00626C70(storage + 16);
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    func_0054221C(temp_s1, storage + 48);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    func_00542294(temp_s1);
    func_005422B4(temp_s2, storage + 64);
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    func_0054232C(temp_s2);
    M2C_FIELD(arg0, s32 *, 0) = 0;
}
