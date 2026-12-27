#include "common.h"

typedef struct { u8 b[0x1C]; } X;
void FortuneDate_destruct(X *);

/* Copy for derived classes of the destructor of the data of a fortune; the dates in it need no work. */
void FortuneReading_destruct_base(X *p) {
    X *e;
    if (p + 1 != NULL) {
        e = p + 3;
    loop:
        if (p + 1 != e) {
            e--;
            FortuneDate_destruct(e);
            goto loop;
        }
    }
    FortuneDate_destruct(p);
}
