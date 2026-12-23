/* _Unwind_RaiseException (libgcc unwind.inc, GCC 3.2). */
typedef unsigned _Unwind_Word __attribute__((__mode__(__word__)));
typedef signed _Unwind_Sword __attribute__((__mode__(__word__)));
typedef unsigned _Unwind_Ptr __attribute__((__mode__(__pointer__)));
typedef unsigned _Unwind_Exception_Class __attribute__((__mode__(__DI__)));

typedef enum {
    _URC_NO_REASON = 0,
    _URC_FOREIGN_EXCEPTION_CAUGHT = 1,
    _URC_FATAL_PHASE2_ERROR = 2,
    _URC_FATAL_PHASE1_ERROR = 3,
    _URC_NORMAL_STOP = 4,
    _URC_END_OF_STACK = 5,
    _URC_HANDLER_FOUND = 6,
    _URC_INSTALL_CONTEXT = 7,
    _URC_CONTINUE_UNWIND = 8
} _Unwind_Reason_Code;

typedef int _Unwind_Action;
#define _UA_SEARCH_PHASE 1

struct _Unwind_Exception;
typedef void (*_Unwind_Exception_Cleanup_Fn)(_Unwind_Reason_Code, struct _Unwind_Exception *);

struct _Unwind_Exception {
    _Unwind_Exception_Class exception_class;
    _Unwind_Exception_Cleanup_Fn exception_cleanup;
    _Unwind_Word private_1;
    _Unwind_Word private_2;
} __attribute__((__aligned__));

#define DWARF_FRAME_REGISTERS 176

struct dwarf_eh_bases {
    void *tbase;
    void *dbase;
    void *func;
};

struct _Unwind_Context {
    void *reg[DWARF_FRAME_REGISTERS + 1];
    void *cfa;
    void *ra;
    void *lsda;
    struct dwarf_eh_bases bases;
    _Unwind_Word args_size;
};

typedef _Unwind_Reason_Code (*_Unwind_Personality_Fn)(int, _Unwind_Action, _Unwind_Exception_Class,
                                                       struct _Unwind_Exception *, struct _Unwind_Context *);

typedef struct {
    struct frame_state_reg_info {
        struct {
            union {
                _Unwind_Word reg;
                _Unwind_Sword offset;
                const unsigned char *exp;
            } loc;
            enum {
                REG_UNSAVED,
                REG_SAVED_OFFSET,
                REG_SAVED_REG,
                REG_SAVED_EXP
            } how;
        } reg[DWARF_FRAME_REGISTERS + 1];
        struct frame_state_reg_info *prev;
    } regs;
    _Unwind_Sword cfa_offset;
    _Unwind_Word cfa_reg;
    const unsigned char *cfa_exp;
    enum {
        CFA_UNSET,
        CFA_REG_OFFSET,
        CFA_EXP
    } cfa_how;
    void *pc;
    _Unwind_Personality_Fn personality;
    _Unwind_Sword data_align;
    _Unwind_Word code_align;
    unsigned char retaddr_column;
    unsigned char fde_encoding;
    unsigned char lsda_encoding;
    unsigned char saw_z;
    void *eh_ptr;
} _Unwind_FrameState;

/* static helpers of unwind-dw2.c */
_Unwind_Reason_Code uw_frame_state_for(struct _Unwind_Context *context, _Unwind_FrameState *fs);
void uw_update_context(struct _Unwind_Context *context, _Unwind_FrameState *fs);
void uw_init_context_1(struct _Unwind_Context *context, void *outer_cfa, void *outer_ra);
long uw_install_context_1(struct _Unwind_Context *current, struct _Unwind_Context *target);
_Unwind_Reason_Code _Unwind_RaiseException_Phase2(struct _Unwind_Exception *exc, struct _Unwind_Context *context); /* _Phase2 */

static inline _Unwind_Ptr _Unwind_GetIP(struct _Unwind_Context *context)
{
    return (_Unwind_Ptr)context->ra;
}

static inline _Unwind_Ptr uw_identify_context(struct _Unwind_Context *context)
{
    return _Unwind_GetIP(context);
}

#define uw_init_context(CONTEXT)                                                         \
    do {                                                                                 \
        __builtin_unwind_init();                                                         \
        uw_init_context_1(CONTEXT, __builtin_dwarf_cfa(), __builtin_return_address(0));       \
    } while (0)

#define uw_install_context(CURRENT, TARGET)                                              \
    do {                                                                                 \
        long offset = uw_install_context_1((CURRENT), (TARGET));                                \
        void *handler = __builtin_frob_return_addr((TARGET)->ra);                        \
        __builtin_eh_return(offset, handler);                                            \
    } while (0)

_Unwind_Reason_Code _Unwind_RaiseException(struct _Unwind_Exception *exc)
{
    struct _Unwind_Context this_context, cur_context;
    _Unwind_Reason_Code code;

    uw_init_context(&this_context);
    cur_context = this_context;

    while (1) {
        _Unwind_FrameState fs;

        code = uw_frame_state_for(&cur_context, &fs);

        if (code == _URC_END_OF_STACK)
            return _URC_END_OF_STACK;

        if (code != _URC_NO_REASON)
            return _URC_FATAL_PHASE1_ERROR;

        if (fs.personality) {
            code = (*fs.personality)(1, _UA_SEARCH_PHASE, exc->exception_class, exc, &cur_context);
            if (code == _URC_HANDLER_FOUND)
                break;
            else if (code != _URC_CONTINUE_UNWIND)
                return _URC_FATAL_PHASE1_ERROR;
        }

        uw_update_context(&cur_context, &fs);
    }

    exc->private_1 = 0;
    exc->private_2 = uw_identify_context(&cur_context);

    cur_context = this_context;
    code = _Unwind_RaiseException_Phase2(exc, &cur_context);
    if (code != _URC_INSTALL_CONTEXT)
        return code;

    uw_install_context(&this_context, &cur_context);
}
