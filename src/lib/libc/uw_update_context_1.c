typedef unsigned long long _Unwind_Word;
typedef long long _Unwind_Sword;
typedef unsigned int _Unwind_Ptr;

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

typedef struct {
    struct frame_state_reg_info {
        struct {
            union {
                unsigned int reg;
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
} _Unwind_FrameState;

extern void func_00428B28(void) __attribute__((noreturn));
extern const unsigned char *read_uleb128_00424628(const unsigned char *p, _Unwind_Word *val);
extern _Unwind_Word execute_stack_op(const unsigned char *op_ptr, const unsigned char *op_end,
                                  struct _Unwind_Context *context, _Unwind_Word initial);

static inline _Unwind_Word _Unwind_GetGR(struct _Unwind_Context *context, int index)
{
    return *(_Unwind_Word *)context->reg[index];
}

void uw_update_context_1(struct _Unwind_Context *context, _Unwind_FrameState *fs)
{
    struct _Unwind_Context orig_context = *context;
    void *cfa;
    long i;

    switch (fs->cfa_how) {
    case CFA_REG_OFFSET:
        if (context->reg[fs->cfa_reg] == 0)
            cfa = context->cfa;
        else
            cfa = (void *)(_Unwind_Ptr)_Unwind_GetGR(context, fs->cfa_reg);
        cfa = (char *)cfa + fs->cfa_offset;
        break;
    case CFA_EXP: {
        const unsigned char *exp = fs->cfa_exp;
        _Unwind_Word len;
        exp = read_uleb128_00424628(exp, &len);
        cfa = (void *)(_Unwind_Ptr)execute_stack_op(exp, exp + len, context, 0);
        break;
    }
    default:
        func_00428B28();
    }
    context->cfa = cfa;

    for (i = 0; i < DWARF_FRAME_REGISTERS + 1; ++i)
        switch (fs->regs.reg[i].how) {
        case REG_UNSAVED:
            break;
        case REG_SAVED_OFFSET:
            context->reg[i] = (char *)cfa + fs->regs.reg[i].loc.offset;
            break;
        case REG_SAVED_REG:
            context->reg[i] = orig_context.reg[fs->regs.reg[i].loc.reg];
            break;
        case REG_SAVED_EXP: {
            const unsigned char *exp = fs->regs.reg[i].loc.exp;
            _Unwind_Word len;
            _Unwind_Ptr val;
            exp = read_uleb128_00424628(exp, &len);
            val = execute_stack_op(exp, exp + len, &orig_context, (_Unwind_Ptr)cfa);
            context->reg[i] = (void *)val;
            break;
        }
        }
}
