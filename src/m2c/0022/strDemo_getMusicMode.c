#include "common.h"

typedef struct Entry22C {
    s32 used;
    char *name0;
    char *name1;
    s32 value;
    s32 pad;
} Entry22C;

extern Entry22C D_006E7030[];
extern Entry22C D_006E7140[];
s32 strcmp(const char *a, const char *b);

/* Look a name up in the two tables; return its value, or 0 if absent. */
s32 strDemo_getMusicMode(const char *name)
{
    Entry22C *e = D_006E7030;
    s32 t;

    for (t = 0; t < 2; t++) {
        if (t == 1) {
            e = D_006E7140;
        }
        for (; e->used != 0; e++) {
            if (strcmp(e->name0, name) == 0 || strcmp(e->name1, name) == 0) {
                return e->value;
            }
        }
    }
    return 0;
}
