#include "common.h"

void std_locale_M_coalesce(void *, const void *, const void *, u32);

/* std::locale::locale(const locale &base, const locale &add, category cat): calls _M_coalesce. The compiler emits a
   constructor twice; this is the copy for a base class, std_locale_constructCombined the one for a whole object. */
void std_locale_constructCombined_base(void *self, const void *base, const void *add, u32 cat)
{
    std_locale_M_coalesce(self, base, add, cat);
}
