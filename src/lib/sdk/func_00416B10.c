#include "common.h"

void func_00416478(void *, const void *, const void *, u32);

/* std::locale::locale(const locale &base, const locale &add, category cat): calls _M_coalesce. The compiler emits a
   constructor twice; this is the copy for a base class, func_00416B28 the one for a whole object. */
void func_00416B10(void *self, const void *base, const void *add, u32 cat)
{
    func_00416478(self, base, add, cat);
}
