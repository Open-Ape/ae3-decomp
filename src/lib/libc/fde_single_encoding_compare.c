typedef unsigned int _Unwind_Ptr;
typedef unsigned int uword;
typedef int sword;

struct dwarf_fde {
    uword length;
    sword CIE_delta;
    unsigned char pc_begin[];
};
typedef struct dwarf_fde fde;

struct object {
    void *pc_begin;
    void *tbase;
    void *dbase;
    union {
        const struct dwarf_fde *single;
        struct dwarf_fde **array;
        struct fde_vector *sort;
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
    struct object *next;
};

_Unwind_Ptr base_from_object(unsigned char encoding, struct object *ob);
const unsigned char *read_encoded_value_with_base_00426F30(unsigned char encoding, _Unwind_Ptr base, const unsigned char *p, _Unwind_Ptr *val);

int fde_single_encoding_compare(struct object *ob, fde *x, fde *y)
{
    _Unwind_Ptr base, x_ptr, y_ptr;

    base = base_from_object(ob->s.b.encoding, ob);
    read_encoded_value_with_base_00426F30(ob->s.b.encoding, base, x->pc_begin, &x_ptr);
    read_encoded_value_with_base_00426F30(ob->s.b.encoding, base, y->pc_begin, &y_ptr);

    if (x_ptr > y_ptr)
        return 1;
    if (x_ptr < y_ptr)
        return -1;
    return 0;
}
