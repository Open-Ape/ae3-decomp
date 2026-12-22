#include "common.h"

typedef struct { u8 pad[0x40]; s32 idx; s32 arr[8]; } B2E0S;
void func_0025B2E0(B2E0S *arg0) {
    if (--arg0->arr[arg0->idx] < 0) {
        arg0->arr[arg0->idx] = 7;
    }
}
