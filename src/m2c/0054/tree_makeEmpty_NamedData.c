#include "common.h"

typedef struct List {
    struct List *head;
    struct List *count;
    struct List *a;
    struct List *b;
} List;

/* Sets the end node to an empty tree, once when it is made; for the map from names to addresses (rows of exdb files,
 * layouts of the guide). */
void tree_makeEmpty_NamedData(List **arg0) {
    List *l = *arg0;
    l->head = 0;
    l->count = 0;
    (*arg0)->a = *arg0;
    (*arg0)->b = *arg0;
}
