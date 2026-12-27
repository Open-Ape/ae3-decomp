#include "common.h"

/* The copy loops use 48-byte and 80-byte records. */
struct Small { u128 data[3]; Small() {} };
struct Large { u128 data[5]; Large() {} };

template<class T> struct Array {
    T *data;
    s32 count;

    void allocate(s32 size)
    {
        data = new T[size];
    }
};

struct Data {
    Array<Small> a;
    Array<Large> b;
    Array<Small> c;
};

/* Makes a finished motion sequence with its own copies of the spans, effects and sounds that were read. */
extern "C" void PathSequenceData_construct(Data *d, const Small *a, s32 na, const Large *b, s32 nb, const Small *c, s32 nc)
{
    d->a.data = 0;
    d->a.count = na;
    d->b.data = 0;
    d->b.count = nb;
    d->c.data = 0;
    d->c.count = nc;
    if (na) {
        Array<Small> *array = &d->a;
        array->allocate(na);

        for (s32 i = 0; i < na; ++i)
            d->a.data[i] = a[i];
    }
    if (nb) {
        Array<Large> *array = &d->b;
        array->allocate(nb);

        for (s32 i = 0; i < nb; ++i)
            d->b.data[i] = b[i];
    }
    if (nc) {
        Array<Small> *array = &d->c;
        array->allocate(nc);

        for (s32 i = 0; i < nc; ++i)
            d->c.data[i] = c[i];
    }
}
