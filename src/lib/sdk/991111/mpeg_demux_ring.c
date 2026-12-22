#include "mpeg_bit_reader.h"

typedef int (*StreamHandler)(void *mpeg, void *event, void *argument);

typedef struct {
    u64 id, mask;
    StreamHandler handler;
    void *argument;
    void *gp;
} StreamCallback;

typedef struct {
    u8 reserved00[0x60];
    StreamCallback *streams;
    int streamCount;
} Decoder;

typedef struct { u8 reserved[0x40]; Decoder *state; } Mpeg;

/* One packet of an elementary stream, filled in by _PES_packet. The two offsets count bits from the origin. */
typedef struct {
    u64 id;
    u64 reserved08;
    s64 pts, dts;
    int dataOffset, dataLength;
    int headerOffset;
} PesPacket;

typedef struct {
    MpegPackHeader pack;
    u32 reserved10[2];
    PesPacket pes;
} PssWork;

typedef struct {
    int type;
    const u8 *header, *data;
    int length;
    s64 pts, dts;
} StreamEvent;

enum {
    PROGRAM_END = 0x1b9, PACK_START = 0x1ba,
    EVENT_STREAM_DATA = 6
};

/* The type sceMpegAddStrCallback registers for packets that no other callback takes. */
#define ANY_PRIVATE_STREAM 0xbdff000000ULL

void _PES_packet(Decoder *, BitReader *, PesPacket *);

/* matching device: callbacks run with the $gp they were registered with. */
static inline void *set_gp(void *gp)
{
    void *old;
    __asm__ volatile("move %0,$gp\n\tmove $gp,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

static inline const u8 *ringAddress(BitReader *r, int bits)
{
    const u8 *p = r->origin + (bits >> 3);
    if (p >= r->end)
        p -= r->ringSize;
    return p;
}

static inline void openRing(BitReader *r, const u8 *stream, const u8 *ring, int ringSize)
{
    r->ringSize = ringSize;
    r->origin = stream;
    r->next = stream;
    r->consumed = 0;
    r->begin = ring;
    r->end = ring + ringSize;
    r->buffer = 0;
    r->bits = 0;
    while (r->bits <= 56) {
        r->buffer |= (u64)*r->next++ << (56 - r->bits);
        if (r->next >= r->end)
            r->next = r->begin;
        r->bits += 8;
    }
    r->consumed = 0;
}

/* Split a program stream in a ring buffer and pass its packets on; returns the number of bytes taken. */
int sceMpegDemuxPssRing(Mpeg *mpeg, const u8 *stream, int length, const u8 *ring, int ringSize)
{
    BitReader reader;
    PssWork work;
    StreamEvent event;
    BitReader *r;
    PssWork *w = &work;
    Decoder *s = mpeg->state;
    void *defaultArgument = 0;
    StreamCallback *streams = s->streams;
    StreamHandler defaultHandler = 0;
    int accepted = 0;
    int go = 1;
    void *defaultGp = 0;
    int bits = length * 8;
    int i;

    openRing(&reader, stream, ring, ringSize);
    r = &reader;
    for (i = 0; !defaultHandler && i < s->streamCount; i++) {
        if (streams[i].id == ANY_PRIVATE_STREAM) {
            defaultHandler = streams[i].handler;
            defaultArgument = streams[i].argument;
            defaultGp = streams[i].gp;
        }
    }
    for (;;) {
        if (peek(r, 32) == PACK_START)
            _pack_header(r, &w->pack);
        while (peek(r, 24) == 1 && peek(r, 32) != PACK_START && peek(r, 32) != PROGRAM_END) {
            if (!((int)r->consumed < bits && go))
                break;
            _PES_packet(s, r, &w->pes);
            if ((int)r->consumed <= bits) {
                for (i = 0; i < s->streamCount; i++) {
                    if (streams[i].id == (w->pes.id & streams[i].mask)) {
                        void *savedGp;
                        int offset = w->pes.headerOffset;
                        event.type = EVENT_STREAM_DATA;
                        event.header = ringAddress(r, offset);
                        event.data = ringAddress(r, w->pes.dataOffset);
                        event.length = w->pes.dataLength;
                        event.pts = w->pes.pts;
                        event.dts = w->pes.dts;
                        savedGp = set_gp(streams[i].gp);
                        go = streams[i].handler(mpeg, &event, streams[i].argument);
                        set_gp(savedGp);
                        break;
                    }
                }
                if (i == s->streamCount && defaultHandler) {
                    void *savedGp;
                    int offset = w->pes.headerOffset;
                    event.type = EVENT_STREAM_DATA;
                    event.header = ringAddress(r, offset);
                    event.data = ringAddress(r, w->pes.dataOffset);
                    event.length = w->pes.dataLength;
                    event.pts = w->pes.pts;
                    event.dts = w->pes.dts;
                    savedGp = set_gp(defaultGp);
                    go = defaultHandler(mpeg, &event, defaultArgument);
                    set_gp(savedGp);
                }
                if (go)
                    accepted = r->consumed >> 3;
            }
        }
        if ((int)r->consumed > bits || peek(r, 32) != PACK_START)
            break;
    }
    return accepted;
}
