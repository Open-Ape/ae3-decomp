#include "common.h"

/* libgcc unwind-dw2-fde.c: fde_mixed_encoding_compare */

typedef unsigned int _Unwind_Ptr;

struct dwarf_cie;

struct dwarf_fde {
    u32 length;
    s32 CIE_delta;
    unsigned char pc_begin[1];
};

struct object;

extern int get_cie_encoding(struct dwarf_cie *cie);
extern _Unwind_Ptr base_from_object(unsigned char encoding, struct object *ob);
extern const unsigned char *read_encoded_value_with_base_00426F30(unsigned char encoding, _Unwind_Ptr base,
                                          const unsigned char *p, _Unwind_Ptr *val);

static inline struct dwarf_cie *get_cie(struct dwarf_fde *f)
{
    return (struct dwarf_cie *)((char *)&f->CIE_delta - f->CIE_delta);
}

static inline int get_fde_encoding(struct dwarf_fde *f)
{
    return get_cie_encoding(get_cie(f));
}

int fde_mixed_encoding_compare(struct object *ob, struct dwarf_fde *x, struct dwarf_fde *y)
{
    int x_encoding, y_encoding;
    _Unwind_Ptr x_ptr, y_ptr;

    x_encoding = get_fde_encoding(x);
    read_encoded_value_with_base_00426F30(x_encoding, base_from_object(x_encoding, ob), x->pc_begin, &x_ptr);

    y_encoding = get_fde_encoding(y);
    read_encoded_value_with_base_00426F30(y_encoding, base_from_object(y_encoding, ob), y->pc_begin, &y_ptr);

    if (x_ptr > y_ptr)
        return 1;
    if (x_ptr < y_ptr)
        return -1;
    return 0;
}
