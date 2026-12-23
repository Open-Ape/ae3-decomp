#include "common.h"

void func_005090EC(void *);

void func_00509894(void *arg0) {
    func_005090EC(arg0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
