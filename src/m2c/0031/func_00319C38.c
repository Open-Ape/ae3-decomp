#include "common.h"

typedef struct {
    s32 unk0;
    s32 index;
} S_319C38;

s32 *func_0028A31C(void);
void *func_0028A5BC(s32 *arg0, int i);

void *func_00319C38(S_319C38 *self)
{
    s32 *table = func_0028A31C();
    s32 index = self->index;

    if (index >= 0) {
        return func_0028A5BC(table, index);
    }
    return NULL;
}
