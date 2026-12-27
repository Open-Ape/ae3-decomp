#include "common.h"
typedef struct Node { int pad[2]; struct Node *next; } Node;
typedef struct { Node *current; int pad[3]; Node *end; int tail[3]; } Iter;
extern Node *D_0073A050;
void tree_incrementIterator(Iter *);
/* Goes through all text memory in use without doing anything; probably listed it for the developers, when a phone call
 * opens or fortune telling ends. */
void textMemory_walkUsed(void) {
    Iter i;
    i.current = D_0073A050->next;
    i.end = D_0073A050;
    while (i.current != i.end) {
        tree_incrementIterator(&i);
        i.end = D_0073A050;
    }
}
