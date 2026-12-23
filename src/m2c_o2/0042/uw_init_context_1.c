#include "common.h"

typedef struct {
    u8 regs[0xB18];
    s64 cfa_offset;
    u64 cfa_reg;
    void *cfa_exp;
    s32 cfa_how;
    u8 pad[0xB50 - 0xB30];
} _Unwind_FrameState;

typedef struct {
    u8 reg[0x2C4];
    void *cfa;
    void *ra;
    u8 rest[0x2E8 - 0x2CC];
} _Unwind_Context;

void *memset(void *, int, unsigned int);
int uw_frame_state_for(_Unwind_Context *context, _Unwind_FrameState *fs);
void func_00428B28(void) __attribute__((noreturn));
void uw_update_context_1(_Unwind_Context *context, _Unwind_FrameState *fs);

void uw_init_context_1(_Unwind_Context *context, void *outer_cfa, void *outer_ra)
{
    void *ra = __builtin_extract_return_addr(__builtin_return_address(0));
    _Unwind_FrameState fs;

    memset(context, 0, sizeof(_Unwind_Context));
    context->ra = ra;

    if (uw_frame_state_for(context, &fs) != 0) {
        func_00428B28();
    }

    context->cfa = outer_cfa;
    fs.cfa_how = 1;
    fs.cfa_reg = 0;
    fs.cfa_offset = 0;

    uw_update_context_1(context, &fs);

    context->ra = __builtin_extract_return_addr(outer_ra);
}
