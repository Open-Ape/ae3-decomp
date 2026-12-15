#include "common.h"

typedef struct {
    u128 r[4];
} Mat_002564FC;

typedef struct {
    u8 pad[0x50];
    Mat_002564FC m;
} Obj_002564FC;

typedef struct {
    s32 unk0;
    Obj_002564FC **arr;
} Tbl_002564FC;

s32 func_002564FC(Tbl_002564FC **p, s32 i, Mat_002564FC *m)
{
    Obj_002564FC **arr = (*p)->arr;
    arr += i;
    (*arr)->m = *m;
    return 1;
}
