#include "common.h"

typedef struct {
    u8 pad0[0x2C8];
    s32 unk2C8;
    s32 unk2CC;
    u8 unk2D0[8];
    s32 unk2D8;
    s32 pad2DC;
    s64 unk2E0;
} Ctx;

typedef struct {
    u8 pad0[0xB30];
    s32 unkB30;
    u8 padB34[0x15];
    u8 unkB49;
    u8 unkB4A;
    u8 unkB4B;
} Out;

void *memset(void *, s32, u32);
u8 *_Unwind_Find_FDE(s32, void *);
u8 *extract_cie_info(u8 *, Ctx *, Out *);
s32 execute_cfa_program(void *, u8 *, Ctx *, Out *);
s32 size_of_encoded_value_unwind(u8);
u8 *read_uleb128_unwind(u8 *, u64 *);
s32 base_of_encoded_value_unwind(u8, Ctx *);
u8 *read_encoded_value_with_base_unwind(u8, s32, u8 *, s32 *);

s32 uw_frame_state_for(Ctx *ctx, Out *out)
{
    u8 *blk;
    u8 *base;
    u8 *data;
    u8 *p;
    u8 *q;
    u8 idx;
    u64 len; /* _Unwind_Word */
    u8 *e;

    memset(out, 0, 0xB50);
    ctx->unk2E0 = 0;
    ctx->unk2CC = 0;
    blk = _Unwind_Find_FDE(ctx->unk2C8 - 1, ctx->unk2D0);
    if (blk == NULL) {
        return 5;
    }
    base = blk - *(s32 *)(blk + 4);
    data = base + 4;
    out->unkB30 = ctx->unk2D8;
    q = extract_cie_info(data, ctx, out);
    if (q == NULL) {
        return 3;
    }
    e = data + *(s32 *)(base + 4) + 4;
    execute_cfa_program(q, e, ctx, out);
    p = blk + 8;
    q = NULL;
    p += size_of_encoded_value_unwind(out->unkB49) * 2;
    if (out->unkB4B != 0) {
        p = read_uleb128_unwind(p, &len);
        q = p + len;
    }
    idx = out->unkB4A;
    if (idx != 0xFF) {
        s32 *cnt = &ctx->unk2CC;
        p = read_encoded_value_with_base_unwind(idx, base_of_encoded_value_unwind(idx, ctx), p, cnt);
    }
    if (q == NULL) {
        q = p;
    }
    e = blk + *(s32 *)blk + 4;
    execute_cfa_program(q, e, ctx, out);
    return 0;
}
