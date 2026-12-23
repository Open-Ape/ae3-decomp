#include "game/entity/AreaCameraEntity.h"

/* matching device: -fno-optimize-sibling-calls retains the deleting destructor epilogue. */
struct T;
extern "C" {
void func_0020B784(void *, void *) throw();
int func_003216BC(void) throw();
T *func_00580204(T *, T *, T *, s32) throw();
void func_00580280(s32, s32, s32) throw();
extern s32 D_00697060[];
}

AreaCameraEntity::~AreaCameraEntity() throw()
{
    s32 *var_s1;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s2;

    if (func_003216BC() != 0) {
        func_0020B784((void *)func_003216BC(), &link);
    }
    var_s1 = D_00697060;
    var_s2 = var_s1[0];
    var_s0 = var_s1[1];
    temp_v0 = (s32)func_00580204((T *)var_s0, (T *)var_s0, (T *)var_s2, 0);
    var_s0 -= var_s2;
    var_s0 = var_s0 >> 8;
    func_00580280(temp_v0, var_s1[1], 0);
    var_s0 <<= 8;
    var_s1[1] = (s32) (var_s1[1] - var_s0);
}
