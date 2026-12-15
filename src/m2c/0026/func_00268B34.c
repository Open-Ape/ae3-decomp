#include "common.h"

typedef struct {
    u8 pad0[0x10C];
    void *m10C;
} Obj_00268B34;

extern void *_Znwj(u32);
extern s32 func_00253074(void);
extern s32 func_00253260(s32, s32);
extern void func_00269640(void *, s32, Obj_00268B34 *);
extern void *func_002697C8(void *, void *);

s32 func_00268B34(Obj_00268B34 *o, s32 id)
{
    void *p;
    if (func_00253260(func_00253074(), id) < 0) {
        return 0;
    }
    p = _Znwj(4);
    func_00269640(p, id, o);
    o->m10C = func_002697C8(p, o->m10C);
    return 1;
}
