#include "common.h"

/* matching device: keep the final call and epilogue with -fno-optimize-sibling-calls. */
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
/* matching device: disable schedule-insns and cse-follow-jumps to preserve the branch and argument moves. */
typedef float Vec __attribute__((vector_size(16)));

typedef struct { s32 id; f32 height; } Record;
typedef struct { u8 pad; void *pool; } Context;
f32 func_0044C3A8(Vec);
s32 func_0036F1EC(void *);
s32 func_00244224(Context *, s32, s128, s32, s128, Record *, s32);

static inline f32 scalar(s128 v)
{
    f32 f;
    /* matching device: extract the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

void func_002387EC(Context **self, s128 position, s32 type, s128 size, s32 id)
{
    Context *ctx = *self;
    f32 height = scalar(m2c_ee_prot3w(position)) + func_0044C3A8((Vec)size) * 0.5f;
    Record *record = (Record *)func_0036F1EC(ctx->pool);
    /* matching device: keep the sixth argument in t1 on both paths. */
    register Record *out asm("t1") = record;
    if (record) {
        record->id = id;
        record->height = height;
    } else {
        out = NULL;
    }
    func_00244224(ctx, 0xFF, position, type, size, out, 0);
}
