#include "common.h"

typedef unsigned long long _Unwind_Word;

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

extern unsigned char D_007696D0[DWARF_FRAME_REGISTERS];
extern s32 D_006A1008;
s32 DIntr(void);
s32 EIntr(void);
void init_dwarf_reg_size_table(void);
void *memcpy(void *, const void *, unsigned int);

static inline s32 gthread_once(s32 *once, void (*func)(void)) {
    s32 done = 0;
    s32 st = DIntr();

    if (*once == 0) {
        *once = 1;
        done = 1;
    }
    if (st) {
        EIntr();
    }
    if (done) {
        func();
    }
    return 0;
}

long uw_install_context_1(struct _Unwind_Context *current, struct _Unwind_Context *target)
{
    long i;

    if (gthread_once(&D_006A1008, init_dwarf_reg_size_table) != 0 || D_007696D0[0] == 0)
        __builtin_init_dwarf_reg_size_table(D_007696D0);

    for (i = 0; i < DWARF_FRAME_REGISTERS; ++i) {
        void *c = current->reg[i];
        void *t = target->reg[i];
        if (t && c && t != c)
            memcpy(c, t, D_007696D0[i]);
    }

    return (char *)target->cfa - (char *)current->cfa + target->args_size;
}
