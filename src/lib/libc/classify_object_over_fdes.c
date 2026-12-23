#include "unw.h"

u32 classify_object_over_fdes(UnwObj *ob, UnwFde *f)
{
    void *last_cie = 0;
    u32 count = 0;
    s32 enc = 0;
    u32 base = 0;

    for (; f->length != 0; f = unw_next_fde(f)) {
        void *cie;
        u32 mask, pc;

        if (f->cie_delta == 0)
            continue;

        cie = unw_get_cie(f);
        if (cie != last_cie) {
            last_cie = cie;
            enc = get_cie_encoding(cie);
            base = base_from_object(enc, ob);
            if (ob->s.b.encoding == 0xFF)
                ob->s.b.encoding = (u8)enc;
            else if (ob->s.b.encoding != enc)
                ob->s.b.mixed_encoding = 1;
        }

        read_encoded_value_with_base_00426F30(enc, base, f->pc_begin, &pc);

        mask = size_of_encoded_value_00426E38(enc);
        if (mask < 4)
            mask = (1L << (mask << 3)) - 1;
        else
            mask = -1;

        if ((pc & mask) == 0)
            continue;

        count++;
        if ((void *)pc < ob->pc_begin)
            ob->pc_begin = (void *)pc;
    }
    return count;
}
