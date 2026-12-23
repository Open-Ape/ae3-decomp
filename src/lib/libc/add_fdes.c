#include "unw.h"

static inline void unw_insert(UnwAccu *accu, UnwFde *f)
{
    if (accu->linear)
        accu->linear->array[accu->linear->count++] = f;
}

void add_fdes(UnwObj *ob, UnwAccu *accu, UnwFde *f)
{
    void *last_cie = 0;
    s32 enc = ob->s.b.encoding;
    u32 base = base_from_object(ob->s.b.encoding, ob);

    for (; f->length != 0; f = unw_next_fde(f)) {
        void *cie;

        if (f->cie_delta == 0)
            continue;

        if (ob->s.b.mixed_encoding) {
            cie = unw_get_cie(f);
            if (cie != last_cie) {
                last_cie = cie;
                enc = get_cie_encoding(cie);
                base = base_from_object(enc, ob);
            }
        }

        if (enc == 0) {
            if (*(u32 *)f->pc_begin == 0)
                continue;
        } else {
            u32 pc, mask;

            read_encoded_value_with_base_00426F30(enc, base, f->pc_begin, &pc);
            mask = size_of_encoded_value_00426E38(enc);
            if (mask < 4)
                mask = (1L << (mask << 3)) - 1;
            else
                mask = -1;
            if ((pc & mask) == 0)
                continue;
        }

        unw_insert(accu, f);
    }
}
