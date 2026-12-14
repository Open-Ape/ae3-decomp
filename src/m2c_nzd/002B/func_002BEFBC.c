#include "common.h"

typedef struct MTState MTState;
extern MTState D_00698E48;
extern char D_006931D8[];
extern const char *D_006931F8[];
u32 func_0036F444(MTState *);
char *strcpy(char *, const char *);

char *func_002BEFBC(void)
{
    u32 index = (func_0036F444(&D_00698E48) >> 8) % 9;
    return strcpy(D_006931D8, D_006931F8[index]);
}
