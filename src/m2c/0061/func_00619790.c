#include "common.h"

void func_00441F40(s128 *);
void func_003A02D8(void *, s128 *);

s128 func_00619790(void **self) {
    s128 m[4];
    func_00441F40(m);
    func_003A02D8(self[1] + 0x7C0, m);
    return m[2];
}
