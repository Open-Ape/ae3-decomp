#include "common.h"
#include "m2c_macros.h"

void ***func_0041B800(s32);                   /* extern */
void **func_0044E280(s32);                    /* extern */
void **func_00101584(s32);                           /* extern */
extern void ***D_00630280;

void func_0010D9E8(void) {
    s32 pad[4];
    void ***list;
    void **node;

    list = func_0041B800(4);
    node = func_00101584(0x30);
    if (node == NULL) {
        node = func_0044E280(0x30);
    }
    *list = node;
    D_00630280 = list;
    node[0] = node;
    node[1] = node;
}
