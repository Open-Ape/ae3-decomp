#ifndef QUADWORD_PAIR_H
#define QUADWORD_PAIR_H

#include "common.h"

typedef struct { s128 words[2]; } QuadwordPair;

/* These EE callers materialize a 32-byte argument copy in their stack frame. */
#define COPY_QUADWORD_PAIR(value) \
    ({ QuadwordPair copy = (value); copy; })

#endif
