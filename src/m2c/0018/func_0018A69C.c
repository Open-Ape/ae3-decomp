#include "common.h"

typedef struct { void *table; s128 key; int result; } Query;
extern void *D_00649D60;
extern u8 D_006AAA28[], D_006AAA58[];
void func_0027242C(void *, Query *);
void func_004C28E8(char *);

int func_0018A69C(const s128 *key)
{
    Query q;
    q.table = D_006AAA28;
    q.key = *key;
    q.result = 0;
    func_0027242C(D_00649D60, &q);
    int result = q.result;
    q.table = D_006AAA58;
    func_004C28E8((char *)&q);
    return result;
}
