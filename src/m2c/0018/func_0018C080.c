#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Info;

s32 func_001651E4(void *);
Info *func_0016533C(void *);
void func_0016525C(void *, s32);

s32 func_0018C080(void *self) {
    s32 ret;
    if (func_001651E4(self) == 0) {
        ret = 0;
    } else {
        func_0016525C(self, func_0016533C(self)->b);
        ret = 1;
    }
    return ret;
}
