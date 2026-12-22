#include "common.h"
#include "m2c_macros.h"

void func_0041A3B0(void *);                  /* extern */
extern void *D_006A2E98[];
extern void *D_006A8A68[];

void func_005E44D0(void *arg0) {
    M2C_FIELD(arg0, void **, 0xA0) = D_006A8A68;
    M2C_FIELD(arg0, void **, 0) = D_006A2E98;
    func_0041A3B0(arg0);
}
