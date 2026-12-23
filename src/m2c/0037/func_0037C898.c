#include "common.h"

void func_0037D6B8();

void func_0037C898(void *arg0) {
    func_0037D6B8(arg0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
