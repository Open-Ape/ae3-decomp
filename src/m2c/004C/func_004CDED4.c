#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
extern M2C_UNK D_006AD648;
extern M2C_UNK D_006DC138;
extern M2C_UNK D_006DC168;

#ifdef VERSION_SCPS_15096
/* The size is fixed here; later versions take it as an argument. */
void func_004CDED4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD648;
    M2C_FIELD(arg0, s32 *, 8) = 0x4B000;
    M2C_FIELD(arg0, s32 *, 0xC) = func_0036EDAC(0x4B000, &D_006DC168, &D_006DC138);
}
#else
void func_004CDED4(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD648;
    M2C_FIELD(arg0, s32 *, 0xC) = func_0036EDAC(arg1, &D_006DC168, &D_006DC138);
}
#endif
