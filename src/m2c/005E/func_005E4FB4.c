#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_00101584();             /* extern */
M2C_UNK *func_0044E280();                        /* extern */

typedef struct Node5E4 { struct Node5E4 *next; struct Node5E4 *prev; s32 pad; } Node5E4;

void func_005E4FB4(Node5E4 **arg0) {
    Node5E4 *n;

    n = (Node5E4 *)func_00101584(0xC);
    if (n == NULL) {
        n = (Node5E4 *)func_0044E280(0xC);
    }
    *arg0 = n;
    M2C_FIELD(n, void **, 0) = n;
    M2C_FIELD(n, void **, 4) = n;
}
