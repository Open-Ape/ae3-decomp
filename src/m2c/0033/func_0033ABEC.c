#include "common.h"

typedef struct {
    void *table;
    int value;
} Message;
extern u8 D_006B3300[];
void func_005A3CCC(void *, Message *);

void func_0033ABEC(void *p, int x)
{
    Message m;
    m.table = D_006B3300;
    m.value = x;
    func_005A3CCC(p, &m);
}
