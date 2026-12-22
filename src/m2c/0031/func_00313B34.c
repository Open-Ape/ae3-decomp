#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */

typedef struct {
    s32 unk0;
    f32 unk4[8];
    f32 unk24;
} Unk313B34;

f32 func_00313B34(Unk313B34 *arg0, s32 arg1) {
    return *(f32 *)((u8 *)arg0 + (arg1 << 2) + 4) * arg0->unk24;
}
