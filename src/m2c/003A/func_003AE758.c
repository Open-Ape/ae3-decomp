#include "common.h"



void func_003AE758(void *arg0, s64 arg1) {
    *(s64 *)((u8 *)arg0 + 0x10) = (*(s64 *)((u8 *)arg0 + 0x10) & ~(3LL << 35)) | (arg1 << 35);
}
