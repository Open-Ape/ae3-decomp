#include "common.h"

void *func_0041B800(s32);                 /* extern */
void func_005CAF8C(void *, s32);                 /* extern */

void *func_00372988(s32 arg0) {
    void *p = func_0041B800(0x430);
    func_005CAF8C(p, arg0);
    return p;
}
