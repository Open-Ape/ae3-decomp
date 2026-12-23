#include "common.h"

extern char D_006BA3A8[];
extern char D_006BA3C0[];
s32 EntityHandle_isValid(void *);
int sprintf(char *, const char *, ...);

typedef struct {
    u8 pad0[0x8];
    u8 f8[0x8];
    s32 *value;
} Param;

char *func_00451F80(Param *p, char *buf)
{
    char *r;
    int ok = EntityHandle_isValid(p->f8) != 0;

    r = D_006BA3A8;
    if (ok) {
        sprintf(buf, D_006BA3C0, *p->value);
        r = buf;
    }
    return r;
}
