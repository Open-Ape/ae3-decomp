#include "common.h"

void func_0051D088();

void func_0051D0B8(void *arg0) {
    func_0051D088(arg0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
