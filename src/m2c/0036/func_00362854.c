#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(M2C_UNK, M2C_UNK *, M2C_UNK *);   /* extern */
extern s32 D_00697F14;
extern s32 D_00697F18;
extern M2C_UNK D_00714388;
extern M2C_UNK D_007143B8;
extern M2C_UNK D_007143E0;

/* Size of the second buffer. */
#ifdef VERSION_SCPS_15096
#define COSTUME_SIZE 0x10000
#else
#define COSTUME_SIZE 0x299B
#endif

void func_00362854(void) {
    if (D_00697F14 == 0) {
        D_00697F14 = func_0036EDAC(0x1000, &D_007143B8, &D_00714388);
    }
    if (D_00697F18 == 0) {
        D_00697F18 = func_0036EDAC(COSTUME_SIZE, &D_007143E0, &D_00714388);
    }
}
