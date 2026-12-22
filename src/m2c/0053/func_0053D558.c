#include "common.h"
#include "m2c_macros.h"

void *func_0044E280();                       /* extern */

void *func_00101584();
typedef struct Node53D558 { void *a; void *b; } Node53D558;
void func_0053D558(Node53D558 **arg0) {
    Node53D558 *p;

    p = func_00101584(0xA0);
    if (p == NULL) {
        p = func_0044E280(0xA0);
    }
    *arg0 = p;
    p->a = p;
    p->b = p;
}
