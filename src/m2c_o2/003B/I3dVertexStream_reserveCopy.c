#include "common.h"
#include "m2c_macros.h"

M2C_UNK (*CreateSema(void *, M2C_UNK *, M2C_UNK *, M2C_UNK *))(M2C_UNK *);
M2C_UNK (**DIntr())(M2C_UNK *);
extern M2C_UNK (*D_0069A518)(M2C_UNK);
extern M2C_UNK (*D_0069A51C)(M2C_UNK);
extern M2C_UNK (*D_0069A520)(M2C_UNK *);
extern M2C_UNK (*D_0069A528)(M2C_UNK *);
extern M2C_UNK (*D_0069A52C)(M2C_UNK *);
extern M2C_UNK (*D_0069A530)(M2C_UNK *);
extern M2C_UNK (*D_0069A560)(M2C_UNK);
extern M2C_UNK (*D_0069A564)(M2C_UNK);
extern s32 (*D_0069C0B8)(s32, s32);
extern M2C_UNK (*D_00745F80)(M2C_UNK);
extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

typedef struct { s32 x[4]; } Q16;
typedef struct { Q16 *buf; s32 n; s32 cap; s32 pos; s32 active; } St;
/* Gives a stream its own memory for changed vertex values unless it has some already; returns the free memory behind it. */
Q16 *I3dVertexStream_reserveCopy(St *arg0, Q16 *arg1) {
    if (arg0->active == 0) {
        arg0->buf = arg1;
        arg0->n = arg0->cap;
        arg0->pos = 0;
        arg0->active = 1;
        arg1 += arg0->cap;
    }
    return arg1;
}
