#include "common.h"

typedef struct {
    void *table;
} Message;
extern u8 D_006B32E0[];
void func_005A3CCC(void *, Message *);

void func_0033AC40(void *p)
{
    Message m;
    m.table = D_006B32E0;
    func_005A3CCC(p, &m);
}
