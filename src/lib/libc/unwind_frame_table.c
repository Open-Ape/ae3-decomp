#include "common.h"

u64 _Unwind_GetGR(u64 **saved, int reg)
{
    return *saved[reg];
}

struct Object {
    void *pc_begin;
    void *tbase;
    void *dbase;
    void *single;
    union {
        struct {
            unsigned long sorted : 1;
            unsigned long from_array : 1;
            unsigned long mixed_encoding : 1;
            unsigned long encoding : 8;
            unsigned long count : 21;
        } b;
        unsigned int i;
    } s;
    struct Object *next;
};

int DIntr(void);
int EIntr(void);
extern int D_00769784;
extern struct Object *D_00769788;

static inline int mutex_lock(int *m)
{
    *m = DIntr();
    return 0;
}

static inline int mutex_unlock(int *m)
{
    if (*m)
        EIntr();
    return 0;
}

void __register_frame_info_table_bases(void *begin, struct Object *ob, void *tbase, void *dbase)
{
    ob->pc_begin = (void *)-1;
    ob->tbase = tbase;
    ob->dbase = dbase;
    ob->single = begin;
    ob->s.i = 0;
    ob->s.b.encoding = 0xff;
    ob->s.b.from_array = 1;

    mutex_lock(&D_00769784);
    ob->next = D_00769788;
    D_00769788 = ob;
    mutex_unlock(&D_00769784);
}
