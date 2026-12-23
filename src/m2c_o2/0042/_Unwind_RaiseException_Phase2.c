// _Unwind_RaiseException_Phase2 (libgcc unwind.inc, GCC 3.2 -O2): phase-2 unwind loop. func_00428B28 = abort.
#include "common.h"

typedef u64 _Unwind_Word;
typedef u32 _Unwind_Ptr;
typedef u64 _Unwind_Exception_Class;
typedef s32 _Unwind_Reason_Code;
typedef s32 _Unwind_Action;

struct _Unwind_Exception {
    _Unwind_Exception_Class exception_class;
    void (*exception_cleanup)(_Unwind_Reason_Code, struct _Unwind_Exception *);
    _Unwind_Word private_1;
    _Unwind_Word private_2;
};

struct _Unwind_Context {
    void *reg[178];
    void *cfa;
    void *ra;
};

typedef _Unwind_Reason_Code (*_Unwind_Personality_Fn)(s32, _Unwind_Action, _Unwind_Exception_Class,
                                                      struct _Unwind_Exception *, struct _Unwind_Context *);

typedef struct {
    u8 regs[0xB34];
    _Unwind_Personality_Fn personality;
    u8 rest[0xB50 - 0xB38];
} _Unwind_FrameState;

_Unwind_Reason_Code uw_frame_state_for(struct _Unwind_Context *context, _Unwind_FrameState *fs);
void uw_update_context(struct _Unwind_Context *context, _Unwind_FrameState *fs);
void func_00428B28(void) __attribute__((noreturn));

static inline _Unwind_Word uw_identify_context(struct _Unwind_Context *context)
{
    return (_Unwind_Ptr)context->cfa;
}

_Unwind_Reason_Code _Unwind_RaiseException_Phase2(struct _Unwind_Exception *exc, struct _Unwind_Context *context)
{
    _Unwind_Reason_Code code;

    while (1) {
        _Unwind_FrameState fs;
        int match_handler;

        code = uw_frame_state_for(context, &fs);

        match_handler = (uw_identify_context(context) == exc->private_2 ? 4 : 0);

        if (code != 0)
            return 2;

        if (fs.personality) {
            code = (*fs.personality)(1, 2 | match_handler, exc->exception_class, exc, context);
            if (code == 7)
                break;
            if (code != 8)
                return 2;
        }

        if (match_handler)
            func_00428B28();

        uw_update_context(context, &fs);
    }

    return code;
}
