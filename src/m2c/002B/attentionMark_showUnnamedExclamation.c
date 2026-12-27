#include "common.h"

typedef struct {
    u128 a, b;
} Pair;

void attentionMark_showExclamation(void *, Pair *);

/* Shows an exclamation mark that belongs to nobody, so a later call cannot replace it by name; it takes the next place
 * in the ring of marks. Nothing calls it. */
void attentionMark_showUnnamedExclamation(void *self) {
    Pair p;
    p.a = 0;
    p.b = 0;
    attentionMark_showExclamation(self, &p);
}
