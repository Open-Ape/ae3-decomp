/* libstdc++ ctype<char>::ctype(__c_locale, const mask *table, bool del, size_t refs). */
#include "common.h"

typedef struct Ctype_00417448 {
    void *vtbl;
    s32 _M_references;
    void *_M_c_locale_ctype;
    u8 _M_del;
    void *_M_toupper;
    void *_M_tolower;
    const u16 *_M_table;
} Ctype_00417448;

extern u8 std_ctype_char_vtable[];
void std_locale_facet_construct_base(void *facet, s32 refs);
const u16 *std_ctype_char_classic_table(void);




void std_ctype_char_constructWithCLocale_base(Ctype_00417448 *this, void *cloc, const u16 *table, u8 del, s32 refs)
{
    std_locale_facet_construct_base(this, refs);
    this->vtbl = std_ctype_char_vtable;
    this->_M_del = table != 0 && del;
    this->_M_toupper = 0;
    this->_M_tolower = 0;
    this->_M_table = table == 0 ? std_ctype_char_classic_table() : table;
}
