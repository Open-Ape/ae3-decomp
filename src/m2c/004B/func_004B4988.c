#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();                            /* extern */
void func_0041A3B0(void *);                  /* extern */
void func_004A91BC(void *);                  /* extern */
void func_004A91C4(void *, void *);  /* static */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A7BA8;
extern M2C_UNK D_006A7C58;

void *func_004A7418(void);
extern M2C_UNK D_006A7C58;

void func_004B4988(void *a0) {
    *(void **)a0 = &D_006A7C58;
    func_0018A634();
    func_00190B8C((u8 *)a0 + 0xa0);
    *(void **)a0 = &D_006A7BA8;
    func_004A91C4(func_004A7418(), a0);
    func_004A91BC((u8 *)a0 + 0x58);
    *(void **)a0 = &D_006A2E98;
    func_0041A3B0(a0);
}
