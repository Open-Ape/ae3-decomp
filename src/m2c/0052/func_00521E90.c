#include "common.h"
extern u8 D_00650C60[], D_00650C40[], D_00650C80[];
void *func_00521E90(void ***p, int i)
{
    if (i < 2048) {
        void **q = *p;
        q += i * 4;
        return *q;
    }
    if (i == 2049)
        return D_00650C60;
    if (i == 2048)
        return D_00650C40;
    if (i == 2050)
        return D_00650C80;
    return 0;
}
