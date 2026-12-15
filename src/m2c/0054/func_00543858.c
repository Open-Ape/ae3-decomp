#include "common.h"
#include "m2c_macros.h"
void func_001E9F78();          /* extern */
void ***func_00281870(void);                      /* extern */
void func_002819B0();                 /* extern */
void func_00288530();                     /* extern */
void func_002C5E18();                         /* extern */
typedef struct { s128 a, b; } Name;
extern Name D_006F9350;

s32 func_00543858(void *arg0) {
    Name tmp;
    tmp = M2C_FIELD(arg0, Name *, 0x20);
    func_001E9F78(tmp);
    func_002C5E18(M2C_FIELD(arg0, s32 *, 8));
    func_00288530(0x21);
    func_00288530(0x1B);
    tmp = D_006F9350;
    func_002819B0(func_00281870(), &tmp);
    return 2;
}
