#include "common.h"

typedef struct { s128 lo, hi; } Name;
extern u8 D_006B0348[];
void func_0020B498(void *, const Name *);

void func_0053ED20(void **self, const Name *src)
{
    Name copy = *src;
    func_0020B498(self, &copy);
    *self = D_006B0348;
}
