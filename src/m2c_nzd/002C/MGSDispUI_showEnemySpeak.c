/* The linked nodes and the 32-byte names are inferred from the traversal and calls. */
/* matching device: -mno-check-zero-division omits a trap for the constant divisor. */
#include "common.h"

typedef struct { s128 lo, hi; } Name;
typedef struct Node {
    u8 pad[8];
    struct Node *next;
    s32 fieldC;
    u32 flags;
} Node;

u8 *MGSDispUI_show(s32, s32, f32);
Name Octaword_fromText(const char *);
u32 Random_next(void *);
extern Node *D_00693A20;
extern u8 gameRandom[];
extern const char D_006FA098[], D_006FA0A8[];

void MGSDispUI_showEnemySpeak(s32 index)
{
    Name name, other;
    Node *node = D_00693A20;
    if (node) {
        Node *next = node->next;
        node->flags |= 6;
        while (next) {
            next->flags |= 6;
            next = next->next;
        }
        D_00693A20 = NULL;
    }
    s32 base = index * 3;
    s32 value = base + (Random_next(gameRandom) >> 4) % 3;

    other = Octaword_fromText(D_006FA098);
    name = Octaword_fromText(D_006FA0A8);
    D_00693A20 = (Node *)MGSDispUI_show((s32)&other, (s32)&name, (f32)value);
}
