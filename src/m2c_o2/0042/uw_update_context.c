/* libgcc unwind-dw2.c (GCC 3.2): uw_update_context. Compute the return address of the frame from the register
   that holds it (fs->retaddr_column), clearing bit 0 (MASK_RETURN_ADDR on MIPS). */
#include "common.h"

typedef struct UnwindContext {
    /* 0x000 */ void *reg[0xB2];
    /* 0x2C8 */ void *ra;
} UnwindContext;

typedef struct UnwindFrameState {
    /* 0x000 */ u8 pad[0xB48];
    /* 0xB48 */ u8 retaddr_column;
} UnwindFrameState;

void uw_update_context_1(UnwindContext *context, UnwindFrameState *fs);

static inline u64 _Unwind_GetGR(UnwindContext *context, s32 index) {
    return *(u64 *)context->reg[index];
}

static inline void *_Unwind_GetPtr(UnwindContext *context, s32 index) {
    return (void *)(u32)_Unwind_GetGR(context, index);
}

void uw_update_context(UnwindContext *context, UnwindFrameState *fs) {
    uw_update_context_1(context, fs);
    context->ra = (void *)((s32)_Unwind_GetPtr(context, fs->retaddr_column) & -2);
}
