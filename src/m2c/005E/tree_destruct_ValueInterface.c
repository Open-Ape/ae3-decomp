#include "common.h"

extern s32 tree_clear_RemoteCommand(s32 *a);
extern void tree_freeNode_RemoteCommand(s32 a, s32 b);
extern s32 tree_clear_ValueInterface(s32 *a);
extern void tree_freeNode_ValueInterface(s32 a, s32 b);



/* Frees the map of named values, not the values themselves. */
void tree_destruct_ValueInterface(s32 *a) {
    tree_clear_ValueInterface(a);
    tree_freeNode_ValueInterface(*a, 1);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
