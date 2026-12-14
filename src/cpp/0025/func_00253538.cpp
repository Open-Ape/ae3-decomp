#include "common.h"
extern "C" void func_00406248(void *);
extern "C" void func_00253538(u8 *p) {
    *(int *)(p + 0x30) = 0;
    *(float *)(p + 0x34) = 10000.0f;
    *(bool *)p = true;
    func_00406248(p + 0x40);
    *(int *)(p + 4) = 0;
}
