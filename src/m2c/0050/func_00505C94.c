#include "common.h"

void func_0036D5A8();

void func_00505C94(s32 *arg0) {
    func_0036D5A8(arg0);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
