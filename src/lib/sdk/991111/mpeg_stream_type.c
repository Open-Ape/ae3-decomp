#include "common.h"

typedef struct {
    u64 id, mask;
} StreamType;

extern const StreamType D_0069E3B8[];

#define STREAM_ID(id) ((u64)(id) << 24)

/* Identify the stream class and channel in a packed MPEG program-stream ID. */
int _sceMpegId2type(int *type, int *channel, u64 stream)
{
    int found = 0;
    unsigned i;
    const StreamType *entry = D_0069E3B8;

    for (i = 0; i < 10 && !found; ++i, ++entry) {
        u64 id;
        u64 channelMask;
        switch (entry->mask) {
        case 0xffffffffffULL:
            id = stream & 0xffffff0000ULL;
            if (id == entry->id) {
                *type = i;
                *channel = stream & 0xffff;
                found = 1;
            }
            break;
        case STREAM_ID(0xffff):
            switch (entry->id) {
            case STREAM_ID(0xbd20):
                id = stream & STREAM_ID(0xffe0);
                channelMask = 31;
                break;
            case STREAM_ID(0xbd80):
            case STREAM_ID(0xbd88):
            case STREAM_ID(0xbd90):
            case STREAM_ID(0xbda0):
                id = stream & STREAM_ID(0xfff8);
                channelMask = 7;
                break;
            default:
                id = stream & STREAM_ID(0xffff);
                channelMask = 0;
                break;
            }
            if (id == entry->id) {
                *type = i;
                *channel = (stream >> 24) & channelMask;
                found = 1;
            }
            break;
        case STREAM_ID(0xff00):
            if (entry->id == STREAM_ID(0xe000)) {
                id = stream & STREAM_ID(0xf000);
                channelMask = 15;
            } else if (entry->id == STREAM_ID(0xc000)) {
                id = stream & STREAM_ID(0xe000);
                channelMask = 31;
            } else {
                id = stream & entry->mask;
                channelMask = 0;
            }
            if (id == entry->id) {
                *type = i;
                *channel = (stream >> 32) & channelMask;
                found = 1;
            }
            break;
        }
    }
    return found;
}
