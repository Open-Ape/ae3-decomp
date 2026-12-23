/* libgcc unwind-dw2 (GCC 3.2): execute_cfa_program - interpret the DWARF call frame instructions
   from insn_ptr to insn_end into the frame state, stopping at the context's return address. */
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

union unaligned {
    void *p;
    unsigned u2 __attribute__((mode(HI)));
    unsigned u4 __attribute__((mode(SI)));
    unsigned u8 __attribute__((mode(DI)));
    signed s2 __attribute__((mode(HI)));
    signed s4 __attribute__((mode(SI)));
    signed s8 __attribute__((mode(DI)));
} __attribute__((packed));

static inline int read_1u(const void *p) { return *(const unsigned char *)p; }
static inline int read_2u(const void *p) { const union unaligned *up = p; return up->u2; }
static inline unsigned int read_4u(const void *p) { const union unaligned *up = p; return up->u4; }

extern void func_00428B28(void) __attribute__((noreturn));
extern const unsigned char *read_uleb128_00424628(const unsigned char *p, _Unwind_Word *val);
extern const unsigned char *read_sleb128_00424660(const unsigned char *p, _Unwind_Sword *val);
extern _Unwind_Ptr base_of_encoded_value(unsigned char encoding, struct _Unwind_Context *context);
extern const unsigned char *read_encoded_value_with_base_004246B8(unsigned char encoding, _Unwind_Ptr base, const unsigned char *p,
                                          _Unwind_Ptr *val);

#define read_uleb128 read_uleb128_00424628
#define read_sleb128 read_sleb128_00424660
#define abort func_00428B28

static inline const unsigned char *read_encoded_value(struct _Unwind_Context *context, unsigned char encoding,
                                                      const unsigned char *p, _Unwind_Ptr *val)
{
    return read_encoded_value_with_base_004246B8(encoding, base_of_encoded_value(encoding, context), p, val);
}

enum {
    DW_CFA_advance_loc = 0x40,
    DW_CFA_offset = 0x80,
    DW_CFA_restore = 0xc0,
    DW_CFA_nop = 0x00,
    DW_CFA_set_loc = 0x01,
    DW_CFA_advance_loc1 = 0x02,
    DW_CFA_advance_loc2 = 0x03,
    DW_CFA_advance_loc4 = 0x04,
    DW_CFA_offset_extended = 0x05,
    DW_CFA_restore_extended = 0x06,
    DW_CFA_undefined = 0x07,
    DW_CFA_same_value = 0x08,
    DW_CFA_register = 0x09,
    DW_CFA_remember_state = 0x0a,
    DW_CFA_restore_state = 0x0b,
    DW_CFA_def_cfa = 0x0c,
    DW_CFA_def_cfa_register = 0x0d,
    DW_CFA_def_cfa_offset = 0x0e,
    DW_CFA_def_cfa_expression = 0x0f,
    DW_CFA_expression = 0x10,
    DW_CFA_offset_extended_sf = 0x11,
    DW_CFA_def_cfa_sf = 0x12,
    DW_CFA_def_cfa_offset_sf = 0x13,
    DW_CFA_GNU_window_save = 0x2d,
    DW_CFA_GNU_args_size = 0x2e,
    DW_CFA_GNU_negative_offset_extended = 0x2f
};

void execute_cfa_program(const unsigned char *insn_ptr, const unsigned char *insn_end,
                   struct _Unwind_Context *context, _Unwind_FrameState *fs)
{
    struct frame_state_reg_info *unused_rs = 0;

    fs->regs.prev = 0;

    while (insn_ptr < insn_end && fs->pc < context->ra) {
        unsigned char insn = *insn_ptr++;
        _Unwind_Word reg, utmp;
        _Unwind_Sword offset, stmp;

        if ((insn & 0xc0) == DW_CFA_advance_loc)
            fs->pc += (insn & 0x3f) * fs->code_align;
        else if ((insn & 0xc0) == DW_CFA_offset) {
            reg = insn & 0x3f;
            insn_ptr = read_uleb128(insn_ptr, &utmp);
            offset = (_Unwind_Sword)utmp * fs->data_align;
            fs->regs.reg[reg].how = REG_SAVED_OFFSET;
            fs->regs.reg[reg].loc.offset = offset;
        } else if ((insn & 0xc0) == DW_CFA_restore) {
            reg = insn & 0x3f;
            fs->regs.reg[reg].how = REG_UNSAVED;
        } else
            switch (insn) {
            case DW_CFA_set_loc:
                insn_ptr = read_encoded_value(context, fs->fde_encoding, insn_ptr, (_Unwind_Ptr *)&fs->pc);
                break;

            case DW_CFA_advance_loc1:
                fs->pc += read_1u(insn_ptr) * fs->code_align;
                insn_ptr += 1;
                break;
            case DW_CFA_advance_loc2:
                fs->pc += read_2u(insn_ptr) * fs->code_align;
                insn_ptr += 2;
                break;
            case DW_CFA_advance_loc4:
                fs->pc += read_4u(insn_ptr) * fs->code_align;
                insn_ptr += 4;
                break;

            case DW_CFA_offset_extended:
                insn_ptr = read_uleb128(insn_ptr, &reg);
                insn_ptr = read_uleb128(insn_ptr, &utmp);
                offset = (_Unwind_Sword)utmp * fs->data_align;
                fs->regs.reg[reg].how = REG_SAVED_OFFSET;
                fs->regs.reg[reg].loc.offset = offset;
                break;

            case DW_CFA_restore_extended:
                insn_ptr = read_uleb128(insn_ptr, &reg);
                fs->regs.reg[reg].how = REG_UNSAVED;
                break;

            case DW_CFA_undefined:
            case DW_CFA_same_value:
            case DW_CFA_nop:
                break;

            case DW_CFA_register: {
                _Unwind_Word reg2;
                insn_ptr = read_uleb128(insn_ptr, &reg);
                insn_ptr = read_uleb128(insn_ptr, &reg2);
                fs->regs.reg[reg].how = REG_SAVED_REG;
                fs->regs.reg[reg].loc.reg = reg2;
            } break;

            case DW_CFA_remember_state: {
                struct frame_state_reg_info *new_rs;
                if (unused_rs) {
                    new_rs = unused_rs;
                    unused_rs = unused_rs->prev;
                } else
                    new_rs = __builtin_alloca(sizeof(struct frame_state_reg_info));

                *new_rs = fs->regs;
                fs->regs.prev = new_rs;
            } break;

            case DW_CFA_restore_state: {
                struct frame_state_reg_info *old_rs = fs->regs.prev;
                fs->regs = *old_rs;
                old_rs->prev = unused_rs;
                unused_rs = old_rs;
            } break;

            case DW_CFA_def_cfa:
                insn_ptr = read_uleb128(insn_ptr, &fs->cfa_reg);
                insn_ptr = read_uleb128(insn_ptr, &utmp);
                fs->cfa_offset = utmp;
                fs->cfa_how = CFA_REG_OFFSET;
                break;

            case DW_CFA_def_cfa_register:
                insn_ptr = read_uleb128(insn_ptr, &fs->cfa_reg);
                fs->cfa_how = CFA_REG_OFFSET;
                break;

            case DW_CFA_def_cfa_offset:
                insn_ptr = read_uleb128(insn_ptr, &utmp);
                fs->cfa_offset = utmp;
                break;

            case DW_CFA_def_cfa_expression:
                insn_ptr = read_uleb128(insn_ptr, &utmp);
                fs->cfa_exp = insn_ptr;
                fs->cfa_how = CFA_EXP;
                insn_ptr += utmp;
                break;

            case DW_CFA_expression:
                insn_ptr = read_uleb128(insn_ptr, &reg);
                insn_ptr = read_uleb128(insn_ptr, &utmp);
                fs->regs.reg[reg].how = REG_SAVED_EXP;
                fs->regs.reg[reg].loc.exp = insn_ptr;
                insn_ptr += utmp;
                break;

            case DW_CFA_offset_extended_sf:
                insn_ptr = read_uleb128(insn_ptr, &reg);
                insn_ptr = read_sleb128(insn_ptr, &stmp);
                offset = stmp * fs->data_align;
                fs->regs.reg[reg].how = REG_SAVED_OFFSET;
                fs->regs.reg[reg].loc.offset = offset;
                break;

            case DW_CFA_def_cfa_sf:
                insn_ptr = read_uleb128(insn_ptr, &fs->cfa_reg);
                insn_ptr = read_sleb128(insn_ptr, &fs->cfa_offset);
                fs->cfa_how = CFA_REG_OFFSET;
                break;

            case DW_CFA_def_cfa_offset_sf:
                insn_ptr = read_sleb128(insn_ptr, &fs->cfa_offset);
                break;

            case DW_CFA_GNU_window_save:
                for (reg = 16; reg < 32; ++reg) {
                    fs->regs.reg[reg].how = REG_SAVED_OFFSET;
                    fs->regs.reg[reg].loc.offset = (reg - 16) * sizeof(void *);
                }
                break;

            case DW_CFA_GNU_args_size:
                insn_ptr = read_uleb128(insn_ptr, &context->args_size);
                break;

            case DW_CFA_GNU_negative_offset_extended:
                insn_ptr = read_uleb128(insn_ptr, &reg);
                insn_ptr = read_uleb128(insn_ptr, &utmp);
                offset = (_Unwind_Word)utmp * fs->data_align;
                fs->regs.reg[reg].how = REG_SAVED_OFFSET;
                fs->regs.reg[reg].loc.offset = -offset;
                break;

            default:
                abort();
            }
    }
}
