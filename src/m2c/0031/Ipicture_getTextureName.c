#include "common.h"

typedef struct {
    s32 unk0;
    s32 index;
} S_319C38;

s32 *getTexDb(void);
void *TexDb_getName(s32 *arg0, int i);

/* The name under which the texture of the picture is found in the texture database. */
void *Ipicture_getTextureName(S_319C38 *self)
{
    s32 *table = getTexDb();
    s32 index = self->index;

    if (index >= 0) {
        return TexDb_getName(table, index);
    }
    return NULL;
}
