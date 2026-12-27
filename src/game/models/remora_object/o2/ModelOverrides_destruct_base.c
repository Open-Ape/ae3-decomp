/*
 * ModelOverrides::~ModelOverrides(), the first of the two in the executable: the second, ModelOverrides_destruct, stands in
 * remora_object.cpp. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

/* The three pointers and element strides suggest vector storage. */
typedef struct { u8 data[64]; } Large;
typedef struct { u8 data[48]; } Small;
typedef struct { Large *begin, *end, *limit; } LargeList;
typedef struct { Small *begin, *end, *limit; } SmallList;

typedef struct {
    u8 unknown_00[0x40];
    LargeList *textures;
    LargeList *changes[2]      /* offsets and rotations */;
    SmallList *small[2]        /* hiddenShapes and billboards */;
} ModelOverridesImpl;

void TextureSwapVector_free(void *);
void _ZdlPv(void *);
void free(void *);

static inline void releaseLarge(LargeList *buffer)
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

static inline void releaseSmall(SmallList *buffer)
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
void ModelOverrides_destruct_base(ModelOverridesImpl **self)
{
    ModelOverridesImpl *impl = *self;
    if (impl) {
        LargeList *first = impl->textures;
        if (first) {
            Large *end = first->end;
            Large *it = first->begin;
            for (;;) {
                if (it == end)
                    break;
                ++it;
            }
            TextureSwapVector_free(first);
            _ZdlPv(first);
        }
        releaseLarge(impl->changes[0]);
        releaseLarge(impl->changes[1]);
        releaseSmall(impl->small[0]);
        releaseSmall(impl->small[1]);
        _ZdlPv(impl);
    }
}
