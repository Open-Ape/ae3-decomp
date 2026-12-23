#include "common.h"

void func_00179BA4(void *, int, int, int, u128 *);

void EnemyEntity_default_doOnTouch(u8 *p, int a, int b, int c, u128 v)
{
    func_00179BA4(p + 208, a, b, c, &v);
}
