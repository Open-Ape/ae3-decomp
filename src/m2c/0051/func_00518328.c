#include "common.h"

u8 func_0037132C();

void func_00518328(void **arg0) {
    func_0037132C(arg0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
