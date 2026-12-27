#include "common.h"

typedef u64 _Unwind_Word;
typedef s64 _Unwind_Sword;
typedef u32 _Unwind_Ptr;

struct dwarf_cie {
    u32 length;
    s32 CIE_id;
    u8 version;
    unsigned char augmentation[1];
};

extern s32 strlen(const char *);
extern const unsigned char *read_uleb128_fde(const unsigned char *p, _Unwind_Word *val);
extern const unsigned char *read_sleb128_fde(const unsigned char *p, _Unwind_Sword *val);
extern const unsigned char *read_encoded_value_with_base_fde(unsigned char encoding, _Unwind_Ptr base, const unsigned char *p, _Unwind_Ptr *val);

int get_cie_encoding(struct dwarf_cie *cie)
{
    const unsigned char *aug, *p;
    _Unwind_Ptr dummy;
    _Unwind_Word utmp;
    _Unwind_Sword stmp;

    aug = cie->augmentation;
    if (aug[0] != 'z')
        return 0;

    p = aug + strlen((const char *)aug) + 1;
    p = read_uleb128_fde(p, &utmp);
    p = read_sleb128_fde(p, &stmp);
    p++;

    aug++;
    p = read_uleb128_fde(p, &utmp);
    while (1) {
        if (*aug == 'R')
            return *p;
        else if (*aug == 'P')
            p = read_encoded_value_with_base_fde(*p & 0x7F, 0, p + 1, &dummy);
        else if (*aug == 'L')
            p++;
        else
            return 0;
        aug++;
    }
}
