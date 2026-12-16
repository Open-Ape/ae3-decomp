#include "common.h"

extern u8 D_006EF498[];
s32 func_001D8594(void);
void *func_00246F88(void *, s32);
s32 func_001D8518(void *);
void *func_001D8530(void *, s32);

void *func_002907FC(s32 index) {
    void *table = func_00246F88(D_006EF498, func_001D8594());
    if (index < func_001D8518(table))
        return func_001D8530(table, index);
    else
        return func_001D8530(table, 0);
}
