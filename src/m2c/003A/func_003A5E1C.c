#include "common.h"

extern int D_0064991C;
f32 *func_003A5EA8(void *);

f32 func_003A5E1C(void *self)
{
    f32 *p = func_003A5EA8(self);
    if (p) {
        switch (D_0064991C) {
        case 1: return p[24];
        case 2: return p[22];
        case 3: return p[28];
        case 4: return p[26];
        case 5: return p[25];
        case 6: return p[23];
        }
    }
    return 1.0f;
}
