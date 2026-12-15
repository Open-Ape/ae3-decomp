#include "common.h"

typedef struct Obj_func_00285CF4 Obj_func_00285CF4;
typedef struct {
    void (*fn[8])(Obj_func_00285CF4 *, s32);
} VT_func_00285CF4;
struct Obj_func_00285CF4 {
    VT_func_00285CF4 *vt;
};

void func_00285CF4(Obj_func_00285CF4 ****obj, s32 i, s32 arg)
{
    Obj_func_00285CF4 **arr = **obj;
    Obj_func_00285CF4 *o;
    arr += i;
    o = *arr;
    o->vt->fn[0x10 / 4](o, arg);
}
