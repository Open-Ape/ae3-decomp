#include "common.h"
extern "C" {
int func_00221C50(), func_002217E4(), func_00221A40(), func_002219F0();
void func_0025D074(void *);
int func_0025D3CC(void *, int);
}
struct B_00221B40 {
    int total, value;
    B_00221B40();
};

B_00221B40::B_00221B40()
{
    int a = func_00221C50() / 10;
    int b = func_002217E4();
    b += func_00221A40();
    a += func_002219F0();
    total = b + a;
    u128 temp[2];
    func_0025D074(temp);
    value = func_0025D3CC(temp, 3);
    if (total == 0) total = 1;
}
