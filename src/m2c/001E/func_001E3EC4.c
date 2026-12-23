#include "text_panel.h"
#include "mmi.h"

/* Does the style have a name? */
int func_001E3EC4(const TextStyle *style)
{
    int empty = 0;
    if (EQ128_ZERO(style->name.lo))
        empty = EQ128_ZERO(style->name.hi) != 0;
    return empty ^ 1;
}
