#include "common.h"



void func_003AE7E0(void *arg0, s64 arg1) {
    *(s64 *)((u8 *)arg0 + 0x18) = (*(s64 *)((u8 *)arg0 + 0x18) & ~(4095LL << 32)) | (arg1 << 32);
}
