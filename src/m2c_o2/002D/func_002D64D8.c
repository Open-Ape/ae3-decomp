#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
M2C_UNK func_00275C90(void *);
void func_00283D30(s32, s32, s32, s32);
void func_00288530(s32);
void func_0038D4FC(void *);

void func_002D64D8(void *arg0) {
    /* matching device: pin var_s3 to its original register. */
    register s32 var_s3 asm("s3");
    void **var_s1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;

    temp_a0 = M2C_FIELD(arg0, void **, 0x10C);
    if (temp_a0 != NULL) {
        func_0038D4FC(temp_a0);
        temp_s0 = M2C_FIELD(arg0, void **, 0x10C);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            _ZdlPv(temp_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, void **, 0x110);
    if (temp_a0_2 != NULL) {
        func_0038D4FC(temp_a0_2);
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x110);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            _ZdlPv(temp_s0_2);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, void **, 0x114);
    if (temp_a0_3 != NULL) {
        func_0038D4FC(temp_a0_3);
        temp_s0_3 = M2C_FIELD(arg0, void **, 0x114);
        if (temp_s0_3 != NULL) {
            func_0038D4FC(temp_s0_3);
            _ZdlPv(temp_s0_3);
        }
    }
    temp_s0_4 = M2C_FIELD(arg0, void **, 0xF0);
    if (temp_s0_4 != NULL) {
        func_00275C90(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    temp_s0_5 = M2C_FIELD(arg0, void **, 0xF4);
    var_s1 = arg0 + 0xF8;
    if (temp_s0_5 != NULL) {
        func_00275C90(temp_s0_5);
        _ZdlPv(temp_s0_5);
        /* matching device: constrain the lifetime of arg0. */
        __asm__("" : "+r"(arg0) :  : "memory");
        var_s1 = arg0 + 0xF8;
        /* matching device: constrain the lifetime of var_s1. */
        __asm__("" : "+r"(var_s1));
    }
    var_s3 = 4;
    /* matching device: constrain the lifetime of var_s3. */
    __asm__("" : "+r"(var_s3));
    do {
        temp_s0_6 = *var_s1;
        var_s1 += 1;
        if (temp_s0_6 != NULL) {
            func_00275C90(temp_s0_6);
            _ZdlPv(temp_s0_6);
        }
        var_s3 -= 1;
    } while (var_s3 >= 0);
    func_00288530(0x1A);
    func_00283D30(0, 0, 0, 0x80);
    _ZdlPv(arg0);
}
