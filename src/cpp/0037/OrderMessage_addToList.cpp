#include "common.h"

struct Vec {
    int *first, *last, *limit;
};
extern "C" {
extern int D_00699820;
extern Vec D_00745098;
void vector_insert_OrderMessage(Vec *, int *, const int &);

/* Enters a new message order in the list of all living ones and counts it. */
void OrderMessage_addToList(int value)
{
    ++D_00699820;
    Vec &v = D_00745098;
    if (v.last != v.limit) {
        if (v.last)
            *v.last = value;
        ++v.last;
    } else {
        vector_insert_OrderMessage(&v, v.last, value);
    }
}
}
