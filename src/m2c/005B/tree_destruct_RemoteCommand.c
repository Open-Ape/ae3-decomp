#include "common.h"

extern s32 tree_clear_RemoteCommand(s32 *a);
extern void tree_freeNode_RemoteCommand(s32 a, s32 b);

/* Destructor of the map from names to commands; the commands themselves are not deleted. */
void tree_destruct_RemoteCommand(s32 *a) {
    tree_clear_RemoteCommand(a);
    tree_freeNode_RemoteCommand(*a, 1);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
