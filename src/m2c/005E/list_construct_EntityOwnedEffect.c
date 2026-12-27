#include "common.h"
#include "m2c_macros.h"

M2C_UNK *malloc();
M2C_UNK *malloc_alloc_oom_malloc();

typedef struct Node5E4 { struct Node5E4 *next; struct Node5E4 *prev; s32 pad; } Node5E4;

/* Makes an empty list of small effects. */
void list_construct_EntityOwnedEffect(Node5E4 **arg0) {
    Node5E4 *n;

    n = (Node5E4 *)malloc(0xC);
    if (n == NULL) {
        n = (Node5E4 *)malloc_alloc_oom_malloc(0xC);
    }
    *arg0 = n;
    M2C_FIELD(n, void **, 0) = n;
    M2C_FIELD(n, void **, 4) = n;
}
