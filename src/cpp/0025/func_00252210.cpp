#include "common.h"

extern "C" void func_0024EA54(void *, const char *, void *, int, int, int, int);

extern "C" int func_00252210(u8 *self, const char *name, void *pool, int size, int stride, int count)
{
    for (int i = 0; i < 4; ++i) {
        void **slot = (void **)(4u * i + (u32)(self + 0xC));
        if (!slot[12]) {
            void *p = ::operator new(0x3C);
            func_0024EA54(p, name, pool, size, stride, count, 0);
            slot[12] = p;
            return i;
        }
    }
    return -1;
}
