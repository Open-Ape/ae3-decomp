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

DEFINE_COPY_FORWARD(vector_copy_MonkeyMapEntry, Record48)
DEFINE_COPY_BACKWARD(vector_copyBackward_MonkeyMapEntry, Record48)
DEFINE_COPY_FORWARD(vector_copyConst_MonkeyMapEntry, Record48)
DEFINE_COPY_FORWARD(HiddenShape_moveDown, Record48)
DEFINE_COPY_BACKWARD(TextureOffset_moveUp, Record64)
DEFINE_COPY_BACKWARD(TextureRotation_moveUp, Record64)
DEFINE_COPY_BACKWARD(HiddenShape_moveUp, Record48)
DEFINE_COPY_BACKWARD(Billboard_moveUp, Record48)
DEFINE_TAGGED_COPY_FORWARD(vector_moveDown_ZonePoint, Record16)
DEFINE_COPY_FORWARD(vector_copy_PathSequenceSpan, Record48)
DEFINE_COPY_FORWARD(vector_copy_PathSequenceSound, Record48)
DEFINE_COPY_BACKWARD(vector_copyBackward_PathSequenceSpan, Record48)
DEFINE_COPY_BACKWARD(vector_copyBackward_PathSequenceEffect, Record80)
DEFINE_COPY_BACKWARD(vector_copyBackward_PathSequenceSound, Record48)
DEFINE_TAGGED_COPY_FORWARD(vector_moveDown_FogParam, Record64)
DEFINE_TAGGED_COPY_FORWARD(vector_moveDown_SpringParam, Record96)
DEFINE_COPY_BACKWARD(vector_copyBackward_SubCameraEntityArea, Record96)
