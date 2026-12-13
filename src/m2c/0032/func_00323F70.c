#include "quadword_pair.h"

s32 func_00236780(void);
s32 func_002716BC(void);
s32 func_003713F8(s32, const QuadwordPair *);
extern QuadwordPair D_00709AF0;

s32 func_00323F70(void)
{
    s32 context = func_002716BC();
    QuadwordPair key = D_00709AF0;
    s32 result;

    result = 0;
    if (func_003713F8(context, &key) & 0xFF) {
        result = func_00236780() == 0;
    }
    return result;
}
