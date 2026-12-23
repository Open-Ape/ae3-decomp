#include "common.h"
#include "m2c_macros.h"

void func_00203660();
void *func_00207F78(void);
void *func_0020C2F4(const void *, s32);
s32 func_00236634(void);
s32 func_00236878();
s32 func_00236928();
void func_0026FB24();
void func_00270DA8();
void func_00271360();
s32 func_00290FF0();
typedef struct { s128 a, b; } Name;
extern const Name D_006DF0F0;
extern M2C_UNK D_00649910;

void *func_004D66E0(void) {
    Name name;
    void *item;

    if (func_00236878() != 0) {
        func_0026FB24(&D_00649910, 0);
    }
    func_00270DA8();
    func_00203660();
    if (func_00236928() != 0) {
        func_00271360();
    }
    if ((func_00236878() != 0) || (func_00236928() != 0)) {
        item = (void *)func_00290FF0(func_00207F78());
        return func_0020C2F4(item, func_00236634());
    } else {
        name = D_006DF0F0;
        return func_0020C2F4(&name, 0);
    }
}
