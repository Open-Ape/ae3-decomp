#include "common.h"
#include "m2c_macros.h"

void func_0020B76C(void *, void *);                 /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_003216BC();                      /* extern */
extern M2C_UNK D_006B1A40;
extern M2C_UNK D_00709580;

void func_0032143C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 4) = &D_00709580;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1A40;
    func_0020B76C(func_003216BC(), arg0);
}
