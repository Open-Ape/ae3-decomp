#include "common.h"
typedef struct Node { int pad[2]; struct Node *next; } Node;
typedef struct { Node *current; int pad[3]; Node *end; int tail[3]; } Iter;
extern Node *D_0073A050;
void func_0049C150(Iter *);
void func_001E222C(void) {
    Iter i;
    i.current = D_0073A050->next;
    i.end = D_0073A050;
    while (i.current != i.end) {
        func_0049C150(&i);
        i.end = D_0073A050;
    }
}
