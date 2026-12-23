/* _Unwind_Resume (GCC 3.2 libgcc unwind-dw2.c). */
typedef unsigned int _Unwind_Word __attribute__((__mode__(__word__)));
typedef int _Unwind_Reason_Code;
#define _URC_INSTALL_CONTEXT 7

struct _Unwind_Exception {
    _Unwind_Word exception_class;
    void (*exception_cleanup)(int, struct _Unwind_Exception *);
    _Unwind_Word private_1;
    _Unwind_Word private_2;
};

struct dwarf_eh_bases {
    void *tbase;
    void *dbase;
    void *func;
};

struct _Unwind_Context {
    void *reg[177];
    void *cfa;
    void *ra;
    void *lsda;
    struct dwarf_eh_bases bases;
    _Unwind_Word args_size;
};

void uw_init_context_1(struct _Unwind_Context *context, void *outer_cfa, void *outer_ra);
long uw_install_context_1(struct _Unwind_Context *current, struct _Unwind_Context *target);
_Unwind_Reason_Code _Unwind_RaiseException_Phase2(struct _Unwind_Exception *exc, struct _Unwind_Context *context);
_Unwind_Reason_Code _Unwind_ForcedUnwind_Phase2(struct _Unwind_Exception *exc, struct _Unwind_Context *context);
void func_00428B28(void) __attribute__((noreturn));

#define uw_init_context(CONTEXT)                                                   \
    do {                                                                           \
        __builtin_unwind_init();                                                   \
        uw_init_context_1(CONTEXT, __builtin_dwarf_cfa(), __builtin_return_address(0)); \
    } while (0)

#define uw_install_context(CURRENT, TARGET)                          \
    do {                                                             \
        long offset = uw_install_context_1((CURRENT), (TARGET));            \
        void *handler = __builtin_frob_return_addr((TARGET)->ra);    \
        __builtin_eh_return(offset, handler);                        \
    } while (0)

void _Unwind_Resume(struct _Unwind_Exception *exc)
{
    struct _Unwind_Context this_context, cur_context;
    _Unwind_Reason_Code code;

    uw_init_context(&this_context);
    cur_context = this_context;

    if (exc->private_1 == 0)
        code = _Unwind_RaiseException_Phase2(exc, &cur_context);
    else
        code = _Unwind_ForcedUnwind_Phase2(exc, &cur_context);

    if (code != _URC_INSTALL_CONTEXT)
        func_00428B28();

    uw_install_context(&this_context, &cur_context);
}
