/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
void DrawQueueNode_linkPacketWithSetup(void);
/* Opens an unaligned packet under a sort key; when the queue is sent, the given setup packet is called first unless
 * its slot already holds it. */
u32 DrawQueue_beginUnalignedPacketWithSetup(u32 *queue, u32 key, int slot, int index) {
    u32 *arena = (u32 *)queue[4];
    /* matching device: keep node in $14 at initialization */
    register u32 *node asm("$14") = (u32 *)(arena[6] -= 32);
    asm("" : "+r"(node));
    queue[8] = (u32)node;
    /* matching device: keep cursor in $13 at initialization */
    register u32 cursor asm("$13") = arena[5];
    asm("" : "+r"(cursor));
    node[4] = slot;
    node[5] = index;
    node[6] = cursor;
    node[3] = (u32)DrawQueueNode_linkPacketWithSetup;
    node[0] = key;
    u32 *previous = (u32 *)queue[3];
    node[2] = 0;
    previous[1] = (u32)node;
    /* matching device: link the node before reading the queue count */
    asm("sw %1,%0" : "=m"(queue[3]) : "r"(node));
    queue[9]++;
    return cursor;
}
