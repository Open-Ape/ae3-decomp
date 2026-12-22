#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E2740(s32 *);                       /* extern */
s32 func_0036EDAC(M2C_UNK, M2C_UNK *, M2C_UNK *);   /* extern */
extern M2C_UNK D_006DB718;
extern M2C_UNK D_006DB738;

/* An entry of the text list is larger in the Japanese version. */
#ifdef VERSION_SCPS_15096
#define ENTRY_SIZE 0x40
#else
#define ENTRY_SIZE 0x34
#endif

void func_001E26D4(s32 *arg0) {
    *arg0 = func_0036EDAC(1000 * ENTRY_SIZE, &D_006DB738, &D_006DB718);
    func_001E2740(arg0);
}
