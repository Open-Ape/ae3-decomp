#ifndef RECORD_STATE_H
#define RECORD_STATE_H

#include "common.h"

typedef struct {
    void *resource;
    void *entries;
    void *records;
    u32 word0C;
    u32 word10;
    u32 word14;
    u32 word18;
} RecordState;

void *_Znwj(u32);

static inline RecordState *allocate_record_state(void) {
    RecordState *state = _Znwj(sizeof(RecordState));
    state->resource = NULL;
    state->records = NULL;
    state->entries = NULL;
    state->word0C = 0;
    state->word10 = 0;
    state->word14 = 0;
    return state;
}

#endif
