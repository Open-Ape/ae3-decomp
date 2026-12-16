/* matching device: disable sibling calls to keep the matrix initialization before the epilogue. */
#include "common.h"

extern "C" {
extern u8 D_006AB688[];
void func_00441F40(void *matrix);
}

struct B_00199170 {
    void *vtbl;
    u8 pad04[4];
    s32 field08;
    u8 pad0C[0x14];
    s128 matrix[4];
    B_00199170();
};

B_00199170::B_00199170()
{
    field08 = 0;
    vtbl = D_006AB688;
    func_00441F40(matrix);
}
