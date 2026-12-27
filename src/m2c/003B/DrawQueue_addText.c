#include "common.h"

/* matching device: the pointer fields and the list tail share one pointer type, and next is a
 * word like the count. The compiler's alias rules then give the order of the stores and restores. */
typedef struct {
    s32 value;
    s32 next;
    s32 state;
    void *handler;
    void *name;
    u8 pad14[0xC];
} Node;

typedef struct {
    u8 pad0[0x18];
    s32 top;
} Pool;

typedef struct {
    u8 pad0[0xC];
    void *tail;
    Pool *pool;
    u8 pad14[0x10];
    s32 count;
} List;

s32 DrawQueueNode_printText(s32, void *);
u32 strlen(const char *);
char *strcpy(char *, const char *);

/* Appends a node that keeps its own copy of the name. The copy and the node come off the top of
 * the pool, the name rounded up to whole quadwords. */
void DrawQueue_addText(List *list, s32 value, const char *name)
{
    s32 text = strlen(name) + 16;
    Pool *pool = list->pool;
    /* matching device: the old top and the new node share one variable, as do the size and the copy. */
    Node *node;

    text &= ~15;
    node = (Node *)pool->top;
    text = (s32)node - text;
    node = (Node *)text - 1;
    pool->top = (s32)node;
    strcpy((char *)text, name);
    node->name = (void *)text;
    node->value = value;
    node->handler = DrawQueueNode_printText;
    node->state = 0;
    ((Node *)list->tail)->next = (s32)node;
    list->tail = node;
    list->count++;
}
