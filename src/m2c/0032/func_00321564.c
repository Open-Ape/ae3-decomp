#include "common.h"
#include "m2c_macros.h"

s32 (***func_0020B754(s64))(M2C_UNK);               /* extern */
//             /* extern */
//                     /* extern */
//                  /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* static */
extern M2C_UNK D_006B1A40;

s32 func_003216BC();
void func_0020B784();
void func_0041A3B0();
static inline __attribute__((always_inline)) void destroy(void **arg0, int release) {
    *arg0 = &D_006B1A40;
    if (func_003216BC() != 0) {
        func_0020B784(func_003216BC(), arg0);
    }
    if (release)
        func_0041A3B0(arg0);
}

void func_003214CC(void **arg0) {
    destroy(arg0, 0);
}

void func_00321518(void **arg0) {
    destroy(arg0, 0);
}

void func_00321564(void **arg0) {
    destroy(arg0, 1);
}
