#include "common.h"
typedef struct Node { int pad[2]; struct Node *next; } Node;
typedef struct { Node *current; int pad[3]; Node *end; int tail[3]; } Iter;
extern Node *D_00745158;
void func_0049C150(Iter *);
void func_0037C090(void) {
    Iter i;
    i.current = D_00745158->next;
    i.end = D_00745158;
    while (i.current != i.end) {
        func_0049C150(&i);
        i.end = D_00745158;
    }
}
