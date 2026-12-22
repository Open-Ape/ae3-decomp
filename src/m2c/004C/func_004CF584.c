#include "common.h"
#include "m2c_macros.h"

u32 *func_0044E280();                            /* extern */
u32 *func_00101584(u32);                                   /* extern */

typedef struct Node4CF584 {
    struct Node4CF584 *a;
    struct Node4CF584 *b;
} Node4CF584;

void func_004CF584(void **arg0) {
    Node4CF584 *v;

    v = (Node4CF584 *)func_00101584(0xCU);
    if (v == NULL) {
        v = (Node4CF584 *)func_0044E280(0xCU);
    }
    *arg0 = v;
    ((Node4CF584 *)*arg0)->a = *arg0;
    ((Node4CF584 *)*arg0)->b = *arg0;
}
