#include "common.h"

/* Three words per entry. Type 3 uses the name in the third word. */
typedef struct { u32 type, id; const char *name; } Entry;
typedef struct { u32 type, id; u8 pad[8]; char name[]; } Query;
extern Entry D_00699A10[];
int strcmp(const char *, const char *);

Entry *func_00385D18(const Query *query)
{
    u32 i = 0;
    do {
        u32 type = query->type;
        Entry *e = &D_00699A10[i];
        if (type == 3) {
            if (strcmp(e->name, query->name) == 0)
                return e;
        } else if (e->type == type && e->id == query->id) {
            return e;
        }
    } while (++i < 35);
    return 0;
}
