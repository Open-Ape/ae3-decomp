#include "common.h"
#include "m2c_macros.h"
void _ZdaPv(void *);
void _ZdlPv(void *);
void func_0023BCE0(void *);
void func_0024602C(void *);
/* Empty element destructor. The caller still supplies the element address. */
void func_002535D0(void *);
void func_00256334(void *);
void func_002678CC(void *);
void func_00269734(void *);
void func_0026A778(void *);
void func_00285948(void *);

s32 func_00267E74(void *self) {
    void *resource1;
    void *resource2;
    void *resource3;
    void *resource4;
    void *resource5;
    void *resource6;
    void *array;
    void *base;
    void *element;

    array = M2C_FIELD(self, void **, 0x3C);
    if (array != NULL) {
        element = array + (M2C_FIELD(array, s32 *, -4) << 7);
        /* matching device: reload the array base once before entering the loop. */
        __asm__ volatile("" ::: "memory");
check_element:
        base = M2C_FIELD(self, void **, 0x3C);
        if (base != element) {
            element -= 0x80;
            func_002535D0(element);
            goto check_element;
        }
        _ZdaPv(base - 0x10);
    }
    resource1 = M2C_FIELD(self, void **, 0xFC);
    if (resource1 != 0) {
        func_0023BCE0(resource1);
        _ZdlPv(resource1);
    }
    resource2 = M2C_FIELD(self, void **, 0x100);
    if (resource2 != 0) {
        func_00285948(resource2);
        _ZdlPv(resource2);
    }
    resource3 = M2C_FIELD(self, void **, 0x108);
    if (resource3 != 0) {
        func_00256334(resource3);
        _ZdlPv(resource3);
    }
    resource4 = M2C_FIELD(self, void **, 0x104);
    if (resource4 != 0) {
        func_0024602C(resource4);
        _ZdlPv(resource4);
    }
    resource5 = M2C_FIELD(self, void **, 0x10C);
    if (resource5 != 0) {
        func_00269734(resource5);
        _ZdlPv(resource5);
    }
    resource6 = M2C_FIELD(self, void **, 0x110);
    if (resource6 != 0) {
        func_0026A778(resource6);
        _ZdlPv(resource6);
    }
    func_002678CC(self);
    return 1;
}
