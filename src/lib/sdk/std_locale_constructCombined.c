#include "common.h"

void std_locale_M_coalesce(void *, const void *, const void *, u32);

/* std::locale::locale(const locale &base, const locale &add, category cat), the copy for a whole object; see
   std_locale_constructCombined_base. */
void std_locale_constructCombined(void *self, const void *base, const void *add, u32 cat)
{
    std_locale_M_coalesce(self, base, add, cat);
}
