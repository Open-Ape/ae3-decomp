#include "common.h"

void func_00351358(void *);

extern u8 D_006B2158[];
extern u8 D_006B1BC0[];
extern u8 *D_00697154;

/* destructor body: own vtable, clear the global's busy flag, base vtable, base destructor */
void func_0058B16C(void **self)
{
    *self = D_006B2158;
    if (D_00697154 != 0) {
        D_00697154[0x80] = 0;
    }
    *self = D_006B1BC0;
    func_00351358(self);
}
