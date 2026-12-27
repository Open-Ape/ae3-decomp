#include "common.h"
#include "m2c_macros.h"

s32 strcmp(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006E7030;
extern M2C_UNK D_006E7140;

typedef struct {
    s32 used;
    char *name0;
    char *name1;
    s32 pad;
    u8 v0;
    u8 v1;
} Ent_0022CA8C;

/* Tells whether the disc has a real-time demo with this name; in the finished game every demo of the tables has the
 * flag. */
u8 strDemo_exists(char *arg0) {
    Ent_0022CA8C *p;
    s32 i;

    p = (Ent_0022CA8C *)&D_006E7030;
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            p = (Ent_0022CA8C *)&D_006E7140;
        }
        while (p->used != 0) {
            if (strcmp(p->name0, arg0) == 0) {
                return p->v0;
            }
            if (strcmp(p->name1, arg0) == 0) {
                return p->v1;
            }
            p++;
        }
    }
    return 0;
}
