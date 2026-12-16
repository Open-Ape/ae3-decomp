#include "quadword_pair.h"

s32 func_00271710(void);
s32 func_003713F8(s32, const QuadwordPair *);
extern QuadwordPair D_006E8C30;
extern QuadwordPair D_006E8C70;
extern QuadwordPair D_006E8C90;
extern QuadwordPair D_006E8CF0;
extern QuadwordPair D_006E8D10;

s32 func_00236634(void)
{
    s32 context = func_00271710();
    QuadwordPair key = D_006E8C30;
    return func_003713F8(context, &key);
}

s32 func_002366F0(void)
{
    s32 context = func_00271710();
    QuadwordPair key = D_006E8C70;
    return ((u32)func_003713F8(context, &key) - 1U) < 2U;
}

s32 func_00236738(void)
{
    s32 context = func_00271710();
    QuadwordPair key = D_006E8C90;
    return func_003713F8(context, &key) == 1;
}

s32 func_00236878(void)
{
    s32 context = func_00271710();
    QuadwordPair key = D_006E8CF0;
    return func_003713F8(context, &key) == 3;
}

s32 func_002368C0(void)
{
    s32 context = func_00271710();
    QuadwordPair key = D_006E8D10;
    return func_003713F8(context, &key) == 4;
}
