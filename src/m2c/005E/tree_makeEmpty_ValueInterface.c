#include "common.h"

typedef struct List {
    struct List *head;
    struct List *count;
    struct List *a;
    struct List *b;
} List;

/* Sets the head node of the map of named values for an empty map. */
void tree_makeEmpty_ValueInterface(List **arg0) {
    List *l = *arg0;
    l->head = 0;
    l->count = 0;
    (*arg0)->a = *arg0;
    (*arg0)->b = *arg0;
}
