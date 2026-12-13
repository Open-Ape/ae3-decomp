#include "m2c_ee_packed.h"

extern char D_00693A28[];
extern void func_002C3C68(void *);

void func_002C3F34(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00693A28[0] = 0;
        func_002C3C68(D_00693A28);
        __asm__ volatile ("" ::: "memory");
    }
}

extern s128 func_0035A17C(void *);
extern char D_006DB528[];
extern char D_006DB538[];
extern char D_006DB548[];
extern char D_006DB558[];
extern char D_006DB560[];
extern char D_006DB570[];
extern char D_006DB580[];
extern s128 D_00739FD0;
extern s128 D_00739FE0;
extern s128 D_00739FF0;
extern s128 D_0073A000;
extern s128 D_0073A010;
extern s128 D_0073A020;
extern s128 D_0073A030;

void func_001DFD3C(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00739FD0 = func_0035A17C(D_006DB528);
        D_00739FE0 = func_0035A17C(D_006DB538);
        D_00739FF0 = func_0035A17C(D_006DB548);
        D_0073A000 = func_0035A17C(D_006DB558);
        D_0073A010 = func_0035A17C(D_006DB560);
        D_0073A020 = func_0035A17C(D_006DB570);
        D_0073A030 = func_0035A17C(D_006DB580);
    }
}

extern s128 D_00745140;
extern s128 D_00745240;

void func_003779B0(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00745140 = m2c_ee_vec4_bits(0.0f, -15.0f, 0.0f, 1.0f);
    }
}

void func_0038286C(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00745240 = m2c_ee_vec4_bits(0.0f, 5.0f, 0.0f, 1.0f);
    }
}
