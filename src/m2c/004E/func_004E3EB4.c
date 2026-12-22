#include "common.h"
#include "m2c_macros.h"

void *func_0044E280();                       /* extern */
void *malloc(M2C_UNK);                              /* extern */

typedef struct Node4E3EB4 {
    s32 next;
    s32 prev;
    s32 pad;
} Node4E3EB4;

void func_004E3EB4(Node4E3EB4 **arg0) {
    Node4E3EB4 *n;

    n = malloc(0xC);
    if (n == NULL) {
        n = func_0044E280(0xC);
    }
    *arg0 = n;
    n->next = (s32)n;
    n->prev = (s32)n;
}
