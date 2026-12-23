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
    void *personality;
    _Unwind_Sword data_align;
    _Unwind_Word code_align;
    unsigned char retaddr_column;
    unsigned char fde_encoding;
    unsigned char lsda_encoding;
    unsigned char saw_z;
    void *eh_ptr;
} _Unwind_FrameState;


typedef struct {
    void *cfa;
    void *eh_ptr;
    _Unwind_Sword cfa_offset;
    _Unwind_Word args_size;
    _Unwind_Sword reg_or_offset[DWARF_FRAME_REGISTERS + 1];
    unsigned short cfa_reg, retaddr_column;
    char saved[DWARF_FRAME_REGISTERS + 1];
} LegacyFrameState;

int uw_frame_state_for(struct _Unwind_Context *, _Unwind_FrameState *);
void *memset(void *, int, unsigned int);

LegacyFrameState *__frame_state_for(void *pc, LegacyFrameState *state)
{
    struct _Unwind_Context context;
    _Unwind_FrameState fs;
    int i;
    memset(&context, 0, sizeof(context));
    context.ra = (char *)pc + 1;
    if (uw_frame_state_for(&context, &fs) != 0)
        return 0;
    if (fs.cfa_how == CFA_EXP)
        return 0;

    for (i = 0; i <= DWARF_FRAME_REGISTERS; ++i) {
        state->saved[i] = fs.regs.reg[i].how;
        if (state->saved[i] == REG_SAVED_OFFSET)
            state->reg_or_offset[i] = fs.regs.reg[i].loc.offset;
        else if (state->saved[i] == REG_SAVED_REG)
            state->reg_or_offset[i] = fs.regs.reg[i].loc.reg;
        else
            state->reg_or_offset[i] = 0;
    }
    state->cfa_offset = fs.cfa_offset;
    state->cfa_reg = fs.cfa_reg;
    state->retaddr_column = fs.retaddr_column;
    state->args_size = context.args_size;
    state->eh_ptr = fs.eh_ptr;
    return state;
}
