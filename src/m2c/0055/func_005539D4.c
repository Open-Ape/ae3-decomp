#include "common.h"
#include "m2c_macros.h"
void func_0026F17C();                            /* extern */
void ***func_00281870(void);                      /* extern */
void func_002819B0();                 /* extern */
void func_00288530();                     /* extern */
void func_002C5E18();                         /* extern */
typedef struct { s128 a, b; } Name;
extern Name D_00701310;

s32 func_005539D4(void *arg0) {
    Name tmp;
    func_002C5E18(M2C_FIELD(arg0, s32 *, 0xC));
    func_00288530(0x21);
    func_00288530(0x1B);
    func_00288530(0x17);
    tmp = D_00701310;
    func_002819B0(func_00281870(), &tmp);
    func_0026F17C();
    return 2;
}
