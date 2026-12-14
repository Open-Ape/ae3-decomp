#include "common.h"

typedef struct {
    u128 q;
} Key;

s32 func_003C4230(Key *, void *, void *);

s32 func_002789CC(u8 *self, Key key) {
    return func_003C4230(&key, self + 0x60, self + 0x20) != 0;
}
