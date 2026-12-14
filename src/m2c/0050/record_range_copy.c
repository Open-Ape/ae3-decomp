#include "common.h"

typedef struct { s128 words[1]; } Record16;
typedef struct { s128 words[3]; } Record48;
typedef struct { s128 words[4]; } Record64;
typedef struct { s128 words[5]; } Record80;
typedef struct { s128 words[6]; } Record96;

#define COPY_FORWARD_BODY { \
        int count = end - first; \
        while (count > 0) { \
            *dest = *first; \
            ++first; \
            ++dest; \
            --count; \
        } \
        return dest; \
    }

#define DEFINE_COPY_FORWARD(name, type) \
    type *name(const type *first, const type *end, type *dest) COPY_FORWARD_BODY

/* The iterator category tag is passed in a3 by the range erase callers. */
#define DEFINE_TAGGED_COPY_FORWARD(name, type) \
    type *name(const type *first, const type *end, type *dest, int category) COPY_FORWARD_BODY

#define DEFINE_COPY_BACKWARD(name, type) \
    type *name(const type *first, const type *end, type *dest) { \
        int count = end - first; \
        while (count > 0) { \
            --end; \
            --dest; \
            *dest = *end; \
            --count; \
        } \
        return dest; \
    }

DEFINE_TAGGED_COPY_FORWARD(func_00462238, Record16)
DEFINE_COPY_BACKWARD(func_00463384, Record16)
DEFINE_COPY_FORWARD(func_0050DF74, Record48)
DEFINE_COPY_BACKWARD(func_0050DFC0, Record48)
DEFINE_COPY_FORWARD(func_0050E224, Record48)
DEFINE_COPY_FORWARD(func_00513A54, Record64)
DEFINE_COPY_FORWARD(func_00513FC8, Record48)
DEFINE_COPY_BACKWARD(func_00514014, Record48)
DEFINE_COPY_FORWARD(func_00514150, Record64)
DEFINE_COPY_FORWARD(func_005159FC, Record48)
DEFINE_COPY_BACKWARD(func_00515A48, Record64)
DEFINE_COPY_BACKWARD(func_00515A90, Record64)
DEFINE_COPY_BACKWARD(func_00515AD8, Record48)
DEFINE_COPY_BACKWARD(func_00515B24, Record48)
DEFINE_TAGGED_COPY_FORWARD(func_00519EC8, Record16)
DEFINE_COPY_FORWARD(func_00573F28, Record48)
DEFINE_COPY_FORWARD(func_00573FD0, Record48)
DEFINE_COPY_BACKWARD(func_0057401C, Record48)
DEFINE_COPY_BACKWARD(func_00574068, Record80)
DEFINE_COPY_BACKWARD(func_005740C4, Record48)
DEFINE_TAGGED_COPY_FORWARD(func_005E8160, Record64)
DEFINE_TAGGED_COPY_FORWARD(func_005E840C, Record96)
DEFINE_COPY_BACKWARD(func_00615324, Record96)
