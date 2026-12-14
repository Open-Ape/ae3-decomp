#include "common.h"

typedef struct {
    f32 range;
    u8 rest[0x1C];
} Param;

void func_003AFC08(Param *);
void *func_003B7A00(void *, Param *);
s32 func_003B76D0(void *, void *);
void *func_003B7740(void *, f32);
void *func_00273BF8(void *, s32, s32, s32);
void func_003B7798(void *, void *);

void func_00273DB8(void *ctx, s32 a, s32 b, s32 c) {
    Param p;
    func_003AFC08(&p);
    p.range = 100000.0f;
    func_003B76D0(ctx, func_003B7A00(ctx, &p));
    func_003B7798(ctx, func_00273BF8(func_003B7740(ctx, 0.0f), a, b, c));
}
