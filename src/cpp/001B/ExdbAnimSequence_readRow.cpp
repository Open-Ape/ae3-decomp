#include "common.h"

struct Name { u128 a, b; };
struct Pair { Name a, b; };

extern "C" {
extern char D_006D6BA8[];
extern char D_006D6BB0[];
extern char D_006D6BB8[];
extern char D_006D6BC0[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
}

/* Fills one clip of a motion sequence: the name of the motion and the text with its options, which later tells where a
 * sequence begins; 32 bytes each. */
extern "C" void ExdbAnimSequence_readRow(void *self, Pair *out, void *x)
{
    out->a = exdb_getName(x, D_006D6BB0, Octaword_fromText(D_006D6BA8));
    out->b = exdb_getName(x, D_006D6BC0, Octaword_fromText(D_006D6BB8));
}
