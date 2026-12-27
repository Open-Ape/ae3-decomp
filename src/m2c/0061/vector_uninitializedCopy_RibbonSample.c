#include "common.h"

typedef struct {
    s128 a, b;
} Entry;

/* Copies the last ribbon points of the list to the unused room behind them and returns the end; makes place for
 * inserted points when no new memory is needed. */
Entry *vector_uninitializedCopy_RibbonSample(Entry *p, Entry *end, Entry *dest) {
    for (; p != end; ++p, ++dest)
        if (dest)
            *dest = *p;
    return dest;
}
