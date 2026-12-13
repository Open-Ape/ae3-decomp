#include "common.h"

typedef struct {
    void *table;
    int id;
    u128 v;
    f32 x;
} Message;
extern u8 D_006B38B8[];
extern void *D_00697238;
void func_005AFFB4(void *, Message *, int);

void func_00347580(int id, u128 v, f32 x, u8 flag)
{
    Message m;
    m.table = D_006B38B8;
    m.id = id;
    m.v = v;
    m.x = x;
    func_005AFFB4(D_00697238, &m, flag);
}
