#include "common.h"

extern int D_0064991C;
f32 *func_003A5EA8(void *);

f32 func_003A5D04(void *self)
{
    f32 *p = func_003A5EA8(self);
    if (p) {
        switch (D_0064991C) {
        case 1: return p[17];
        case 2: return p[15];
        case 3: return p[21];
        case 4: return p[19];
        case 5: return p[18];
        case 6: return p[16];
        }
    }
    return 1.0f;
}
