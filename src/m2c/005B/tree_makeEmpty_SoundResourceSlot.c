#include "common.h"

typedef struct List {
    struct List *head;
    struct List *count;
    struct List *a;
    struct List *b;
} List;

/* Links the header node of a new map of sound sets to itself, which means that the map is empty. */
void tree_makeEmpty_SoundResourceSlot(List **arg0) {
    List *l = *arg0;
    l->head = 0;
    l->count = 0;
    (*arg0)->a = *arg0;
    (*arg0)->b = *arg0;
}
