#include "common.h"

typedef struct {
    u128 a, b;
} Name;
void func_00366A5C(Name *);

int func_005D18D0(u8 *p)
{
    Name tmp = *(Name *)(p + 80);
    func_00366A5C(&tmp);
    return 1;
}
