#include "common.h"

s32 func_003509A0(void *);
void func_00339514(void *, s32);

void func_00339578(void *p) {
    func_00339514(p, (func_003509A0(p) + 1) % 3);
}
