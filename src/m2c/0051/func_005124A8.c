#include "common.h"

void func_0051247C();

void func_005124A8(s32 *arg0) {
    func_0051247C(arg0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
