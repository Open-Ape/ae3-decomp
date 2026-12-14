#include "common.h"

typedef struct { u128 a, b; } Name;
extern Name D_006F9AA0;
void func_002EA63C(s32);
void func_002BD438(s32);
void func_002BD3D8(s32, s32);

void func_002C0748(void)
{
    func_002EA63C(0);
    func_002BD438(0);
    Name name = D_006F9AA0;
    func_002BD3D8((s32)&name, 2);
}
