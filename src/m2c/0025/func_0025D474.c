#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036D5A8();                   /* extern */
M2C_UNK func_0036D7FC();                   /* extern */
M2C_UNK func_0036D8C8();           /* extern */
M2C_UNK func_0050DC70();                      /* extern */
M2C_UNK func_0050DCA0();                      /* extern */
extern M2C_UNK D_0072D458;

void func_0025D474(void) {
    u8 sp[0x10];
    func_0050DC70(sp);
    func_0036D8C8(&D_0072D458, sp);
    func_0050DCA0(sp);
    func_0036D7FC(&D_0072D458);
    func_0036D5A8(&D_0072D458);
}
