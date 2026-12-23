#include "common.h"

typedef struct {
    void *table;
    int value;
} Message;
extern u8 D_006B7368[];
void entities_forEach_0020B170(Message *);

void func_0039C920(int x)
{
    Message m;
    m.table = D_006B7368;
    m.value = x;
    entities_forEach_0020B170(&m);
}
