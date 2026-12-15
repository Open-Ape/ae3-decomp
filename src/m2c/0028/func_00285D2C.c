#include "common.h"

typedef struct Obj_func_00285D2C Obj_func_00285D2C;
typedef struct {
    void (*fn[8])(Obj_func_00285D2C *, s32);
} VT_func_00285D2C;
struct Obj_func_00285D2C {
    VT_func_00285D2C *vt;
};

void func_00285D2C(Obj_func_00285D2C ****obj, s32 i, s32 arg)
{
    Obj_func_00285D2C **arr = **obj;
    Obj_func_00285D2C *o;
    arr += i;
    o = *arr;
    o->vt->fn[0x14 / 4](o, arg);
}
