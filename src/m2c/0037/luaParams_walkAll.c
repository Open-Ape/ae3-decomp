#include "common.h"
typedef struct Node { int pad[2]; struct Node *next; } Node;
typedef struct { Node *current; int pad[3]; Node *end; int tail[3]; } Iter;
extern Node *D_00745158;
void tree_incrementIterator(Iter *);
/* Goes through all values set by lua_param without using them; probably printed them once, before they are cleared. */
void luaParams_walkAll(void) {
    Iter i;
    i.current = D_00745158->next;
    i.end = D_00745158;
    while (i.current != i.end) {
        tree_incrementIterator(&i);
        i.end = D_00745158;
    }
}
