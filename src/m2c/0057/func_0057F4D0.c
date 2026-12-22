#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
void *func_0044E280();                           /* extern */
void *func_00101584(s32);                                  /* extern */

typedef struct Node { struct Node *next; struct Node *prev; s32 x; } Node;
void func_0057F4D0(void **arg0) {
    void **var_s0;
    void *var_v0;

    var_s0 = arg0;
    var_v0 = func_00101584(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = func_0044E280(0xC);
block_2:
    *var_s0 = var_v0;
    ((Node *)var_v0)->next = var_v0;
    ((Node *)var_v0)->prev = var_v0;
    return;
}
