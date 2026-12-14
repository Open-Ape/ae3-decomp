#include "common.h"

typedef struct {
    u8 pad[40];
    int flag;
    u8 gap[16];
    char *(*entries)[32];
} Obj;
int func_003A7590(char *);
int func_0026B888(Obj *p, int i)
{
    if (p->flag)
        return 0;
    char *(*q)[32] = p->entries;
    q += i;
    return func_003A7590((*q)[1]);
}
