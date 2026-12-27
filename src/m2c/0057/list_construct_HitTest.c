#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *malloc_alloc_oom_malloc();
void *malloc(s32);

typedef struct Node { struct Node *next; struct Node *prev; s32 x; } Node;
/* Makes an empty list of pointers to attacks. */
void list_construct_HitTest(void **arg0) {
    void **var_s0;
    void *var_v0;

    var_s0 = arg0;
    var_v0 = malloc(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = malloc_alloc_oom_malloc(0xC);
block_2:
    *var_s0 = var_v0;
    ((Node *)var_v0)->next = var_v0;
    ((Node *)var_v0)->prev = var_v0;
    return;
}
