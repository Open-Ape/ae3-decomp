#include "m2c_ee_packed.h"

extern s128 D_00739FF0;
extern s128 D_00739FD0;
extern s128 D_00739FE0;
extern s128 D_0073A000;
extern s128 D_0073A010;
extern s128 D_0073A020;
extern s128 D_0073A030;

s32 func_001DFA98(s128 key) {
    if (m2c_ee_eq128(key, D_00739FD0)) return 1;
    if (m2c_ee_eq128(key, D_00739FE0)) return 2;
    if (m2c_ee_eq128(key, D_0073A000)) return 5;
    if (m2c_ee_eq128(key, D_00739FF0)) return 3;
    if (m2c_ee_eq128(key, D_0073A010)) return 4;
    if (m2c_ee_eq128(key, D_0073A020)) return 6;
    s128 candidate = D_0073A030;
    int last = 7;
    int result = 0;
    s64 different = m2c_ee_ne128(key, candidate);
    __asm__("movz %0, %1, %2" : "+r"(result) : "r"(last), "r"(different));
    return result;
}
