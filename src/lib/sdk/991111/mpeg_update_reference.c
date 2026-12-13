#include "common.h"

typedef struct {
    u8 reserved[0x18];
    s64 pts, dts;
    int decoded, pictureType, structure, progressiveSequence, progressiveFrame;
    int topFieldFirst, repeatFirstField, horizontal[3], vertical[3], width, height;
} RefPicture;

typedef struct {
    u8 reserved[0xb4];
    int frames, fields;
    u8 reservedBC[0x40];
    int picturePending;
    u8 reserved100[0x4c];
    int progressiveSequence;
    u8 reserved150[8];
    int width, height, pictureType;
    u8 reserved164[0x20];
    int structure, topFieldFirst;
    u8 reserved18C[8];
    int repeatFirstField, progressiveFrame;
    int horizontal[3], vertical[3];
    int closedGroup, brokenLink;
    u8 reserved1BC[12];
    RefPicture *frame[4], *top[4], *bottom[4];
    u8 reserved1F8[0x640];
    s64 pts, dts;
} Decoder;

static inline int prepare(Decoder *s, int secondField)
{
    int ready = 0;
    int required = s->structure == 3 ? 2 : 4;
    if (s->pictureType == 3) {
        s->frame[2] = s->frame[3];
        s->top[2] = s->top[3];
        s->bottom[2] = s->bottom[3];
        if (s->frames + s->fields >= required) {
            s->picturePending = 0;
            s->brokenLink = 0;
            s->closedGroup = 0;
        }
        if ((s->picturePending || s->brokenLink) && !s->closedGroup) {
            s->frame[0]->decoded = 0;
            s->top[0]->decoded = 0;
            s->bottom[0]->decoded = 0;
        }
        s->picturePending = 0;
        s->brokenLink = 0;
        if (s->structure == 3) {
            if ((s->frame[0]->decoded == 1 || s->closedGroup) && s->frame[1]->decoded == 1)
                ready = 1;
        } else {
            if (((s->top[0]->decoded == 1 && s->bottom[0]->decoded == 1) || s->closedGroup) &&
                s->top[1]->decoded == 1 && s->bottom[1]->decoded == 1)
                ready = 1;
        }
    } else {
        if (!secondField) {
            RefPicture *tmp;
            tmp = s->frame[0];
            s->frame[0] = s->frame[1];
            s->frame[1] = tmp;
            tmp = s->top[0];
            s->top[0] = s->top[1];
            s->top[1] = tmp;
            tmp = s->bottom[0];
            s->bottom[0] = s->bottom[1];
            s->bottom[1] = tmp;
        }
        s->frame[2] = s->frame[1];
        s->top[2] = s->top[1];
        s->bottom[2] = s->bottom[1];
        if (s->structure == 3) {
            if (s->pictureType != 2 || s->frame[0]->decoded == 1)
                ready = 1;
        } else {
            RefPicture *other = s->structure == 1 ? s->bottom[1] : s->top[1];
            if (s->pictureType != 2 || (secondField && other->decoded == 1) ||
                (s->top[0]->decoded == 1 && s->bottom[0]->decoded == 1))
                ready = 1;
        }
    }

    return ready;
}

int _updateRefImage(Decoder *s, int secondField)
{
    register RefPicture *current __asm__("$8") = 0;
    int ready = prepare(s, secondField);
    switch (s->structure) {
    case 1: current = s->top[2]; break;
    case 2: current = s->bottom[2]; break;
    case 3: current = s->frame[2]; break;
    }
    current->decoded = 0;
    current->pictureType = s->pictureType;
    current->pts = s->pts;
    current->structure = s->structure;
    current->dts = s->dts;
    current->progressiveSequence = s->progressiveSequence;
    current->progressiveFrame = s->progressiveFrame;
    current->topFieldFirst = s->topFieldFirst;
    current->repeatFirstField = s->repeatFirstField;
    current->horizontal[0] = s->horizontal[0];
    current->horizontal[1] = s->horizontal[1];
    current->horizontal[2] = s->horizontal[2];
    current->vertical[0] = s->vertical[0];
    current->vertical[1] = s->vertical[1];
    current->vertical[2] = s->vertical[2];
    current->width = s->width;
    current->height = s->height;
    return ready;
}
