#include "common.h"

/* The three pointers and element strides suggest vector storage. */
typedef struct { u8 data[64]; } Large;
typedef struct { u8 data[48]; } Small;
typedef struct { Large *begin, *end, *limit; } LargeBuffer;
typedef struct { Small *begin, *end, *limit; } SmallBuffer;

typedef struct {
    u8 pad[0x40];
    LargeBuffer *first;
    LargeBuffer *large[2];
    SmallBuffer *small[2];
} Owner;

void func_00514C74(void *);
void _ZdlPv(void *);
void free(void *);

static inline void releaseLarge(LargeBuffer *buffer)
{
    if (buffer) {
        Large *begin = buffer->begin;
        Large *end = buffer->end;
        if (begin != end) {
            Large *it = begin;
            do {
                ++it;
            } while (it != end);
        }
        if (buffer->limit - begin != 0)
            free(begin);
        _ZdlPv(buffer);
    }
}

static inline void releaseSmall(SmallBuffer *buffer)
{
    if (buffer) {
        Small *begin = buffer->begin;
        Small *end = buffer->end;
        if (begin != end) {
            Small *it = begin;
            do {
                ++it;
            } while (it != end);
        }
        if (buffer->limit - begin != 0)
            free(begin);
        _ZdlPv(buffer);
    }
}

/* matching device: -O2 retains the empty element walks and fills their branch delay slots. */
void func_0026A55C(Owner **slot)
{
    Owner *owner = *slot;
    if (owner) {
        LargeBuffer *first = owner->first;
        if (first) {
            Large *end = first->end;
            Large *it = first->begin;
            for (;;) {
                if (it == end)
                    break;
                ++it;
            }
            func_00514C74(first);
            _ZdlPv(first);
        }
        releaseLarge(owner->large[0]);
        releaseLarge(owner->large[1]);
        releaseSmall(owner->small[0]);
        releaseSmall(owner->small[1]);
        _ZdlPv(owner);
    }
}
