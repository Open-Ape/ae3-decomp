#include "common.h"

typedef struct {
    u128 a, b;
} Pair;

void attentionMark_showQuestion(void *, Pair *);

/* Shows a question mark that belongs to nobody, so a later call cannot replace it by name; it takes the next place in
 * the ring of marks. Nothing calls it. */
void attentionMark_showUnnamedQuestion(void *self) {
    Pair p;
    p.a = 0;
    p.b = 0;
    attentionMark_showQuestion(self, &p);
}
