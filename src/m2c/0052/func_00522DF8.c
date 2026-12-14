#include "common.h"

typedef struct { const char *entries[7]; } Table;
extern Table D_006EF530;
char *strcpy(char *, const char *);

void func_00522DF8(s32 *arg0, char *dest)
{
    Table table = D_006EF530;
    strcpy(dest, table.entries[arg0[2]]);
}
