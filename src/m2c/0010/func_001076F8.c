#include "common.h"

typedef struct { u128 a, b, c; } T;
void func_00107948(void *, s32, T *);

u128 func_001076F8(void *a, s32 index) {
    T t;
    /* matching device: keep the returned vector copy on the stack. */
    volatile u128 result;
    func_00107948(a, index, &t);
    u128 value = t.c;
    result = value;
    return value;
}
