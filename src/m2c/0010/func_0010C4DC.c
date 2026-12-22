#include "common.h"
#include "m2c_macros.h"

void ***func_0041B800(s32);                   /* extern */
void **func_0044E280(s32);                    /* extern */
void **func_00101584(s32);                           /* extern */
extern u8 D_00630274;
extern void ***D_00630278;

void func_0010C4DC(void) {
    s32 pad[4];
    void ***list;
    void **node;

    D_00630274 = 0;
    list = func_0041B800(4);
    node = func_00101584(0xC);
    if (node == NULL) {
        node = func_0044E280(0xC);
    }
    *list = node;
    D_00630278 = list;
    node[0] = node;
    node[1] = node;
}
