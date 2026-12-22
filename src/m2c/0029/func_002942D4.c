#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_00252C88(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00252CBC(M2C_UNK *, s32, s32);         /* extern */
void *func_00252CD8(M2C_UNK *, s32, s32);             /* extern */
M2C_UNK *func_00252E1C();                           /* extern */
M2C_UNK func_0026E704(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0026E7D8(M2C_UNK *);                   /* extern */
s32 func_0026E8D4(M2C_UNK *, M2C_UNK);              /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK *func_0028A31C();                           /* extern */
M2C_UNK func_0028A820(M2C_UNK *, M2C_UNK *, s32);   /* extern */
M2C_UNK func_002A81D4(s32, M2C_UNK);                /* extern */
M2C_UNK func_002A8930(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK *func_002A8F60(M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK *func_002A8FFC(M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
f32 func_0041A3B0(M2C_UNK *);                       /* extern */
extern M2C_UNK D_006AFF98;
extern M2C_UNK D_006AFFC8;
extern M2C_UNK *D_006F0A88;
extern M2C_UNK *D_006F0AD0;
extern M2C_UNK *D_006F0B08;
extern M2C_UNK *D_006F0B18;
extern M2C_UNK *D_006F0B30;
extern M2C_UNK *D_006F0B48;
extern M2C_UNK D_006F0B98;

void func_002942D4(void *arg0) {
    u8 sp[0x20];
    u8 sp20[0x10];
    M2C_UNK *temp_v0;
    M2C_UNK *obj;
    M2C_UNK *mgr;
    M2C_UNK *var_s3;
    f32 var_f20;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFF98;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x140)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x140)));
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x144)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x144)));
    }
    obj = M2C_FIELD(M2C_FIELD(arg0, void **, 8), M2C_UNK **, 0x114);
    if (obj != NULL) {
        var_f20 = 0.0f;
        temp_v0 = func_002A8FFC(obj, &D_006F0B08);
        M2C_FIELD(temp_v0, u8 *, 0x25) = 0;
        M2C_FIELD(temp_v0, f32 *, 0x30) = var_f20;
        M2C_FIELD(func_002A8FFC(obj, &D_006F0B18), f32 *, 0x30) = var_f20;
        M2C_FIELD(func_002A8FFC(obj, &D_006F0B30), f32 *, 0x30) = var_f20;
        M2C_FIELD(func_002A8FFC(obj, &D_006F0AD0), f32 *, 0x30) = var_f20;
        M2C_FIELD(func_002A8FFC(obj, &D_006F0B48), f32 *, 0x30) = var_f20;
        func_0035AB88(sp, &D_006F0A88);
        func_002A8930(func_002A8F60(obj, sp), 0);
        func_002A81D4(M2C_FIELD(obj, s32 *, 4), 1);
    }
    var_s3 = func_00252E1C();
    if (M2C_FIELD(arg0, s32 *, 0x14C) >= 0) {
        func_00252CBC(var_s3, M2C_FIELD(arg0, s32 *, 0x148), M2C_FIELD(arg0, s32 *, 0x154) + M2C_FIELD(arg0, s32 *, 0x14C));
    }
    if ((M2C_FIELD(arg0, s32 *, 0x150) >= 0) && (func_00252CD8(var_s3, M2C_FIELD(arg0, s32 *, 0x148), M2C_FIELD(arg0, s32 *, 0x154) + M2C_FIELD(arg0, s32 *, 0x150)) != 0)) {
        func_0026E704((M2C_UNK *)sp20, func_00252CD8(var_s3, M2C_FIELD(arg0, s32 *, 0x148), M2C_FIELD(arg0, s32 *, 0x154) + M2C_FIELD(arg0, s32 *, 0x150)));
        mgr = func_0028A31C();
        func_0028A820(mgr, &D_006F0B98, func_0026E8D4((M2C_UNK *)sp20, 0));
        func_00252CBC(var_s3, M2C_FIELD(arg0, s32 *, 0x148), M2C_FIELD(arg0, s32 *, 0x154) + M2C_FIELD(arg0, s32 *, 0x150));
        func_0026E7D8((M2C_UNK *)sp20);
    }
    func_00252C88(var_s3, M2C_FIELD(arg0, s32 *, 0x148));
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFFC8;
    func_0041A3B0(arg0);
}
