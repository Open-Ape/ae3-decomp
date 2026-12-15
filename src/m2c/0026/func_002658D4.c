#include "common.h"

typedef struct {
    u8 data[0x30];
} Elem_002658D4;

typedef struct {
    u8 pad[0x5C];
    Elem_002658D4 *begin;
    Elem_002658D4 *end;
} Obj_002658D4;

typedef struct {
    u8 pad[0x20];
    Obj_002658D4 **arr;
} Mgr_002658D4;

extern Mgr_002658D4 *D_006496D8;

s32 func_002658D4(s32 i)
{
    if (D_006496D8 != 0) {
        Obj_002658D4 **arr = D_006496D8->arr;
        arr += i;
        return (*arr)->end - (*arr)->begin;
    }
    return 0;
}
