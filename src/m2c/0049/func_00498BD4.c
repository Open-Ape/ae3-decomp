#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_006A5B48;

typedef struct { void *vt; s32 x; s32 y; } SD4;
SD4 *func_00498BD4(SD4 *arg0) { SD4 *p = (SD4 *)func_0041B800(0xC); p->vt = &D_006A5B48; p->x = arg0->x; p->y = arg0->y; return p; }
