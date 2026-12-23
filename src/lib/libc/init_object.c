#include "common.h"

typedef struct Fde Fde;

typedef struct FdeVec {
    void *orig_data;
    u32 count;
    Fde *array[1];
} FdeVec;

typedef struct Obj {
    void *pc_begin;
    void *tbase;
    void *dbase;
    union {
        Fde *single;
        Fde **array;
        FdeVec *sort;
    } u;
    union {
        struct {
            unsigned long sorted : 1;
            unsigned long from_array : 1;
            unsigned long mixed_encoding : 1;
            unsigned long encoding : 8;
            unsigned long count : 21;
        } b;
        unsigned long i;
    } s;
} Obj;

typedef struct Accu {
    FdeVec *linear;
    FdeVec *erratic;
} Accu;

typedef s32 (*FdeCmp)(Obj *, Fde *, Fde *);

void *malloc(u32);
void free(void *);
void func_00428B28(void) __attribute__((noreturn));
u32 classify_object_over_fdes(Obj *, Fde *);
void add_fdes(Obj *, Accu *, Fde *);
void fde_split(Obj *, FdeCmp, FdeVec *, FdeVec *);
void frame_heapsort(Obj *, FdeCmp, FdeVec *);
s32 fde_unencoded_compare(Obj *, Fde *, Fde *);
s32 fde_single_encoding_compare(Obj *, Fde *, Fde *);
s32 fde_mixed_encoding_compare(Obj *, Fde *, Fde *);

static inline s32 start_fde_sort(Accu *accu, u32 count)
{
    u32 size;

    if (!count)
        return 0;

    size = sizeof(FdeVec) - sizeof(Fde *) + sizeof(Fde *) * count;
    if ((accu->linear = (FdeVec *)malloc(size))) {
        accu->linear->count = 0;
        if ((accu->erratic = (FdeVec *)malloc(size)))
            accu->erratic->count = 0;
        return 1;
    } else
        return 0;
}

static inline void fde_merge(Obj *ob, FdeCmp fde_compare, FdeVec *v1, FdeVec *v2)
{
    u32 i1, i2;
    Fde *fde2;

    i2 = v2->count;
    if (i2 > 0) {
        i1 = v1->count;
        do {
            i2--;
            fde2 = v2->array[i2];
            while (i1 > 0 && fde_compare(ob, v1->array[i1 - 1], fde2) > 0) {
                v1->array[i1 + i2] = v1->array[i1 - 1];
                i1--;
            }
            v1->array[i1 + i2] = fde2;
        } while (i2 > 0);
        v1->count += v2->count;
    }
}

static inline void end_fde_sort(Obj *ob, Accu *accu, u32 count)
{
    FdeCmp fde_compare;

    if (accu->linear && accu->linear->count != count)
        func_00428B28();

    if (ob->s.b.mixed_encoding)
        fde_compare = fde_mixed_encoding_compare;
    else if (ob->s.b.encoding == 0)
        fde_compare = fde_unencoded_compare;
    else
        fde_compare = fde_single_encoding_compare;

    if (accu->erratic) {
        fde_split(ob, fde_compare, accu->linear, accu->erratic);
        if (accu->linear->count + accu->erratic->count != count)
            func_00428B28();
        frame_heapsort(ob, fde_compare, accu->erratic);
        fde_merge(ob, fde_compare, accu->linear, accu->erratic);
        free(accu->erratic);
    } else {
        frame_heapsort(ob, fde_compare, accu->linear);
    }
}

void init_object(Obj *ob)
{
    Accu accu;
    u32 count;

    count = ob->s.b.count;
    if (count == 0) {
        if (ob->s.b.from_array) {
            Fde **p = ob->u.array;
            for (count = 0; *p; ++p)
                count += classify_object_over_fdes(ob, *p);
        } else
            count = classify_object_over_fdes(ob, ob->u.single);

        ob->s.b.count = count;
        if (ob->s.b.count != count)
            ob->s.b.count = 0;
    }

    if (!start_fde_sort(&accu, count))
        return;

    if (ob->s.b.from_array) {
        Fde **p;
        for (p = ob->u.array; *p; ++p)
            add_fdes(ob, &accu, *p);
    } else
        add_fdes(ob, &accu, ob->u.single);

    end_fde_sort(ob, &accu, count);

    accu.linear->orig_data = ob->u.single;
    ob->u.sort = accu.linear;
    ob->s.b.sorted = 1;
}
