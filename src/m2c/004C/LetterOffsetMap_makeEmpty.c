#include "common.h"

typedef struct List {
    struct List *head;
    struct List *count;
    struct List *a;
    struct List *b;
} List;

/* Links the head node of the map of letter corrections to itself, which means that the map is empty. */
void LetterOffsetMap_makeEmpty(List **arg0) {
    List *l = *arg0;
    l->head = 0;
    l->count = 0;
    (*arg0)->a = *arg0;
    (*arg0)->b = *arg0;
}
