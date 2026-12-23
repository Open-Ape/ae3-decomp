#include "common.h"

void func_00416478(void *, const void *, const void *, u32);

/* std::locale::locale(const locale &base, const locale &add, category cat), the copy for a whole object; see
   func_00416B10. */
void func_00416B28(void *self, const void *base, const void *add, u32 cat)
{
    func_00416478(self, base, add, cat);
}
