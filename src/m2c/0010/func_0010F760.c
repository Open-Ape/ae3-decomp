#include "common.h"
typedef struct { s32 value; u8 padding[12]; } Row;
s32 func_0010F760(u8 *self) {
    return (*(Row **)(self + 0x1D4))[*(s32 *)(self + 0x1DC)].value;
}
