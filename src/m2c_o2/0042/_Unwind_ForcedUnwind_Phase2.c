#include "common.h"

typedef struct UnwExc UnwExc;
typedef struct UnwCtx {
    u8 pad0[0x2C8];
    void *ra;
    u8 pad2CC[0x2E8 - 0x2CC];
} UnwCtx;

typedef s32 (*UnwPersonality)(s32, s32, u64, UnwExc *, UnwCtx *);

typedef struct UnwFs {
    u8 pad0[0xB34];
    UnwPersonality personality;
    u8 padB38[0xB50 - 0xB38];
} UnwFs;

typedef s32 (*UnwStop)(s32, s32, u64, UnwExc *, UnwCtx *, void *);

struct UnwExc {
    u64 exception_class;
    void *cleanup;
    u32 pad;
    u64 private_1;
    u64 private_2;
};

s32 uw_frame_state_for(UnwCtx *, UnwFs *);
void uw_update_context(UnwCtx *, UnwFs *);
void uw_init_context_1(UnwCtx *, void *, void *);
long uw_install_context_1(UnwCtx *, UnwCtx *);

s32 _Unwind_ForcedUnwind_Phase2(UnwExc *exc, UnwCtx *context)
{
    UnwStop stop = (UnwStop)(u32)exc->private_1;
    void *stop_argument = (void *)(u32)exc->private_2;
    s32 code, stop_code;

    while (1) {
        UnwFs fs;
        s32 action;

        code = uw_frame_state_for(context, &fs);
        if (code != 0 && code != 5)
            return 2;

        action = 2 | 8;
        if (code == 5)
            action |= 16;
        stop_code = (*stop)(1, action, exc->exception_class, exc, context, stop_argument);
        if (stop_code != 0)
            return 2;

        if (code == 5)
            break;

        if (fs.personality) {
            code = (*fs.personality)(1, 2 | 8, exc->exception_class, exc, context);
            if (code == 7)
                break;
            if (code != 8)
                return 2;
        }

        uw_update_context(context, &fs);
    }

    return code;
}

s32 _Unwind_ForcedUnwind(UnwExc *exc, UnwStop stop, void *stop_argument)
{
    UnwCtx this_context, cur_context;
    s32 code;

    do {
        __builtin_unwind_init();
        uw_init_context_1(&this_context, __builtin_dwarf_cfa(), __builtin_return_address(0));
    } while (0);
    cur_context = this_context;

    exc->private_1 = (u32)stop;
    exc->private_2 = (u32)stop_argument;

    code = _Unwind_ForcedUnwind_Phase2(exc, &cur_context);
    if (code != 7)
        return code;

    do {
        long offset = uw_install_context_1(&this_context, &cur_context);
        void *handler = __builtin_frob_return_addr(cur_context.ra);
        __builtin_eh_return(offset, handler);
    } while (0);
}
