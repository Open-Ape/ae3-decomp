#include "mpeg_bit_reader.h"

typedef struct { u8 reserved[0x60]; void *streams; int streamCount; } Decoder;

/* One packet of an elementary stream. The two offsets count bits from the origin of the reader. */
typedef struct {
    u64 id;
    int length, scramblingControl;
    s64 pts, dts;
    int dataOffset, dataLength;
    int headerOffset;
} PesPacket;

/* Stream numbers, held in the upper half of a packet id. The lower half is the number of a private substream. */
#define STREAM_ID(number) ((u64)(number) << 32)
#define PROGRAM_STREAM_MAP STREAM_ID(0xbc)
#define PRIVATE_STREAM_1 STREAM_ID(0xbd)
#define PADDING_STREAM STREAM_ID(0xbe)
#define PRIVATE_STREAM_2 STREAM_ID(0xbf)
#define ECM_STREAM STREAM_ID(0xf0)
#define EMM_STREAM STREAM_ID(0xf1)
#define DSMCC_STREAM STREAM_ID(0xf2)
#define H222_TYPE_E_STREAM STREAM_ID(0xf8)
#define PROGRAM_STREAM_DIRECTORY STREAM_ID(0xff)

void _sceMpegError(Decoder *, const char *);

/* Go to another position of the ring and fill the bit buffer again. */
static inline void skipBytes(BitReader *r, int count)
{
    r->buffer = 0;
    r->bits = 0;
    r->consumed += count * 8;
    r->next = r->origin + (int)(r->consumed >> 3);
    if (r->next >= r->end)
        r->next -= r->ringSize;
    skip(r, 0);
}

static inline s64 readTimeStamp(BitReader *r)
{
    u32 high, middle, low, lower, upper;
    skip(r, 4);
    high = readBits(r, 3);
    skip(r, 1);
    middle = readBits(r, 15);
    skip(r, 1);
    low = readBits(r, 15);
    skip(r, 1);
    lower = (high << 30) | (middle << 15) | low;
    upper = high >> 2;
    return ((u64)upper << 32) | lower;
}

/* Read the header of one PES packet and move the reader past its data. Returns 0 for an invalid header. */
int _PES_packet(Decoder *s, BitReader *r, PesPacket *p)
{
    /* Bits taken by the optional ES rate, trick mode, copy info and CRC fields, indexed by their four flags. */
    u8 optionalBits[16] = {0, 16, 8, 24, 8, 24, 16, 32, 24, 40, 32, 48, 32, 48, 40, 56};

    p->headerOffset = r->consumed;
    skip(r, 24);
    p->id = STREAM_ID(readBits(r, 8));
    p->length = readBits(r, 16);
    p->pts = p->dts = -1;

    if (p->id != PROGRAM_STREAM_MAP && p->id != PADDING_STREAM && p->id != PRIVATE_STREAM_2 && p->id != ECM_STREAM
        && p->id != EMM_STREAM && p->id != PROGRAM_STREAM_DIRECTORY && p->id != DSMCC_STREAM
        && p->id != H222_TYPE_E_STREAM) {
        u32 timeStamps, hasClock, optional, hasExtension, headerLength;
        int start, unread, remaining;

        skip(r, 2);
        p->scramblingControl = readBits(r, 2);
        skip(r, 4);
        timeStamps = readBits(r, 2);
        hasClock = readBits(r, 1);
        optional = readBits(r, 4);
        hasExtension = readBits(r, 1);
        headerLength = readBits(r, 8);
        start = r->consumed;
        if (timeStamps & 2)
            p->pts = readTimeStamp(r);
        if (timeStamps == 3)
            p->dts = readTimeStamp(r);
        if (hasClock == 1)
            skip(r, 48);
        if (optional)
            skip(r, optionalBits[optional]);
        if (hasExtension == 1) {
            u32 hasPrivateData = readBits(r, 1);
            u32 hasPackHeader = readBits(r, 1);
            u32 hasSequenceCounter = readBits(r, 1);
            u32 hasBufferSize = readBits(r, 1);
            u32 hasMore;
            skip(r, 3);
            hasMore = readBits(r, 1);
            if (hasPrivateData == 1) {
                skip(r, 48);
                skip(r, 48);
                skip(r, 32);
            }
            if (hasPackHeader == 1) {
                _sceMpegError(s, "pack_header_field_flag needs to be '0' in PS\n");
                return 0;
            }
            if (hasSequenceCounter == 1)
                skip(r, 16);
            if (hasBufferSize == 1)
                skip(r, 16);
            if (hasMore == 1) {
                u32 count, i;
                skip(r, 1);
                count = readBits(r, 7);
                for (i = 0; i < count; i++)
                    skip(r, 8);
            }
        }
        unread = headerLength - (int)((r->consumed - start) >> 3);
        if (unread)
            skipBytes(r, unread);
        remaining = p->length - headerLength - 3;
        p->dataLength = remaining;
        p->dataOffset = r->consumed;
        if (p->id == PRIVATE_STREAM_1) {
            p->id |= readBits(r, 32);
            remaining -= 4;
        }
        if (remaining)
            skipBytes(r, remaining);
    } else if (p->id == PROGRAM_STREAM_MAP || p->id == PRIVATE_STREAM_2 || p->id == ECM_STREAM || p->id == EMM_STREAM
               || p->id == PROGRAM_STREAM_DIRECTORY || p->id == DSMCC_STREAM || p->id == H222_TYPE_E_STREAM) {
        int remaining = p->length;
        if (p->id == PRIVATE_STREAM_2) {
            p->id |= readBits(r, 32);
            remaining -= 4;
        }
        if (remaining)
            skipBytes(r, remaining);
    } else if (p->id == PADDING_STREAM) {
        int remaining = p->length;
        if (remaining)
            skipBytes(r, remaining);
    }
    return 1;
}
