#include "common.h"

extern int D_0064991C;
f32 *func_003A5EA8(void *);

f32 func_003A5D90(void *self)
{
    f32 *p = func_003A5EA8(self);
    if (p) {
        switch (D_0064991C) {
        case 1: return p[10];
        case 2: return p[8];
        case 3: return p[14];
        case 4: return p[12];
        case 5: return p[11];
        case 6: return p[9];
        }
    }
    return 1.0f;
}
