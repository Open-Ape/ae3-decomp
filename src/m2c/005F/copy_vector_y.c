#include "m2c_ee_packed.h"

void func_005FE930(char *obj) {
    s128 v = *(s128 *)(*(char **)(obj + 0x14) + 0x660);
    v = m2c_ee_prot3w(v);
    int y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(v));
    *(int *)(obj + 0x40) = y;
}

void func_005FE9A8(char *obj) {
    s128 v = *(s128 *)(*(char **)(obj + 0x14) + 0x660);
    v = m2c_ee_prot3w(v);
    int y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(v));
    *(int *)(obj + 0x40) = y;
}
