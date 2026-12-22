#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_006A5B78;

typedef struct { void *vt; s32 x; } S68;
S68 *func_00498B68(S68 *arg0) { S68 *p = (S68 *)func_0041B800(8); p->x = arg0->x; p->vt = &D_006A5B78; return p; }
