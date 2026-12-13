#ifndef NUM_PUT_ITERATOR_H
#define NUM_PUT_ITERATOR_H

#include "common.h"

/* EE num_put passes this iterator by value and returns it through an output pointer. */
typedef struct {
    void *streambuf;
    u8 failed;
} OutputIterator;

#endif
