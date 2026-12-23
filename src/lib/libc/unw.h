#include "common.h"

typedef struct UnwObj {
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
        unsigned long i;
    } s;
} UnwObj;

typedef struct UnwFde {
    u32 length;
    s32 cie_delta;
    u8 pc_begin[0];
} UnwFde;

typedef struct UnwFdeVec {
    void *orig;
    u32 count;
    UnwFde *array[0];
} UnwFdeVec;

typedef struct UnwAccu {
    UnwFdeVec *linear;
    UnwFdeVec *erratic;
} UnwAccu;

extern s32 get_cie_encoding(void *cie);
extern u32 base_from_object(u8 enc, UnwObj *ob);
extern u32 size_of_encoded_value_00426E38(u8 enc);
extern const u8 *read_encoded_value_with_base_00426F30(u8 enc, u32 base, const u8 *p, u32 *val);

static inline void *unw_get_cie(UnwFde *f)
{
    return (u8 *)&f->cie_delta - f->cie_delta;
}

static inline UnwFde *unw_next_fde(UnwFde *f)
{
    return (UnwFde *)((u8 *)f + f->length + 4);
}
