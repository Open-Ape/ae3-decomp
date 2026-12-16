#include "common.h"
#include "m2c_macros.h"

/* matching device: -fno-optimize-sibling-calls retains the deleting destructor epilogue. */
struct T;
extern "C" {
void func_0020B784(void *, void *) throw();
int func_003216BC(void) throw();
T *func_00580204(T *, T *, T *, s32) throw();
void func_00580280(s32, s32, s32) throw();
extern s32 D_00697060[];
extern M2C_UNK D_006A2E98;
}

struct C_006B1A90 {
    virtual void key();
    virtual ~C_006B1A90() throw();
    u8 rest[0x6C];
};

C_006B1A90::~C_006B1A90() throw()
{
    M2C_UNK **arg0 = (M2C_UNK **)this;
    M2C_UNK **var_s3;
    s32 *var_s1;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s2;

    var_s3 = arg0;
    if (func_003216BC() != 0) {
        func_0020B784((void *)func_003216BC(), (u8 *)var_s3 + 0x58);
    }
    var_s1 = D_00697060;
    var_s2 = var_s1[0];
    var_s0 = var_s1[1];
    temp_v0 = (s32)func_00580204((T *)var_s0, (T *)var_s0, (T *)var_s2, 0);
    var_s0 -= var_s2;
    var_s0 = var_s0 >> 8;
    func_00580280(temp_v0, var_s1[1], 0);
    var_s0 <<= 8;
    *var_s3 = &D_006A2E98;
    var_s1[1] = (s32) (var_s1[1] - var_s0);
}
