#include "common.h"

typedef struct { s128 q[2]; } M2CBlk2;
extern M2CBlk2 D_006E9760;

s32 func_002376B0(void);
s32 func_002707C8(void);
s32 func_002378BC(M2CBlk2);

void func_00237ABC(void)
{
    func_002707C8();
    func_002376B0();
    M2CBlk2 copy = D_006E9760;
    func_002378BC(copy);
}
