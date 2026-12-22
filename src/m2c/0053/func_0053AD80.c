#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0053AE38();                      /* extern */
void func_0053AC18();                     /* static */
void func_0053ADE8();                     /* static */
extern M2C_UNK D_006AE568;
extern M2C_UNK D_006B0300;

void func_0053AD80(void *arg0) {
    *(void **)arg0 = &D_006B0300;
    if (*((u8 *)arg0 + 0xB8) != 0) {
        func_0053AC18(arg0);
    }
    func_0053ADE8((u8 *)arg0 + 0xAC);
    func_0053AE38((u8 *)arg0 + 0xAC);
    *(void **)arg0 = &D_006AE568;
    func_0041A3B0(arg0);
}
