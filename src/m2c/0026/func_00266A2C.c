#include "common.h"

typedef struct Obj_00266A2C Obj_00266A2C;
typedef struct {
    void (*fn[8])(Obj_00266A2C *, const void *);
} VT_00266A2C;
struct Obj_00266A2C {
    VT_00266A2C *vt;
};

typedef struct {
    u8 pad[0x8C];
    Obj_00266A2C **begin;
    Obj_00266A2C **end;
} Mgr_00266A2C;

extern Mgr_00266A2C *D_006496D8;

void func_00266A2C(s32 i, const void *key)
{
    if (i < D_006496D8->end - D_006496D8->begin) {
        u8 *e = (u8 *)D_006496D8->begin + i * 4;
        Obj_00266A2C *o = *(Obj_00266A2C **)e;
        o->vt->fn[3](o, key);
    }
}
