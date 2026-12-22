#include "common.h"
#include "m2c_macros.h"

void func_00325320(void *);
void *func_0033F144(void *);
void func_003438A4(void *, s32, void *);

void func_0033F7FC(void *self, _Bool enabled, void *arg2)
{
    void *obj = M2C_FIELD(M2C_FIELD(self, void **, 4), void **, 0x40);
    if ((M2C_FIELD(obj, u8 *, 0x47D) != 0) != enabled) {
        if (enabled) {
            void *node;
            func_003438A4(obj, 1, arg2);
            node = func_0033F144(M2C_FIELD(self, void **, 4));
            if (node)
                func_00325320(node);
        } else {
            func_003438A4(obj, 0, arg2);
        }
    }
}
