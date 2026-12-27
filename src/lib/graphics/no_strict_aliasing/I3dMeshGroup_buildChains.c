#include "common.h"

/* matching device: -fno-strict-aliasing preserves the order of the strip loads and packet stores. */

typedef union {
    u64 half[2];
    u32 word[4];
} Tag;

typedef struct {
    u32 addr, qwc, length, kind, copied;
} VifSource;

/* Resource nodes have a 24-bit count of 16-byte children. Field names are inferred. */
typedef struct Node Node;
struct Node { void *data; u32 count; void *child; u32 fieldC; };
typedef struct { u32 *links; u32 address; } Mesh;
typedef struct { u32 indices; u8 qwc, kind; } Strip;
typedef struct { u32 data; s32 kind; } Stream;
typedef struct { u128 row[3]; } Trailer;

extern const Trailer D_00720D40[];

void I3dVertexStream_setSource(VifSource *, Stream *);
s32 I3dVertexStream_setUnpackAddress(const VifSource *, u32, u8);
Tag *I3dVertexStream_addToPacket(const VifSource *, Tag *, u32, u8);

static inline Node *range_begin(Node *range)
{
    return (Node *)range->child;
}

static inline Node *range_end(Node *range)
{
    return (Node *)((u8 *)range->child + ((range->count << 8) >> 4));
}

static inline u32 physical(u32 address)
{
    return (address << 4) >> 4;
}

static inline u32 align16(u32 address)
{
    return (address + 15) & ~15;
}

static inline u64 vif_pair(u32 a, u32 b)
{
    return ((u64)b << 32) | a;
}

static inline u64 dma_tag(u32 addr, u32 kind, u16 qwc)
{
    return ((u64)addr << 32) | kind | qwc;
}

static inline void open_stream(VifSource *source, Stream *stream, u32 offset, u8 relative)
{
    I3dVertexStream_setSource(source, stream);
    /* matching device: the relocation is the unlikely path. */
    if (__builtin_expect(stream->kind >= 0, 0))
        I3dVertexStream_setUnpackAddress(source, offset, relative);
}

/* An empty range leaves the source without data. */
static inline void open_range(VifSource *source, Node *range, u32 offset, u8 relative)
{
    if ((range->count << 8) != 0)
        open_stream(source, range->child, offset, relative);
    else
        source->addr = 0;
}

/* Close a chain with DMA RET. */
static inline Tag *finish(Tag *tag)
{
    tag->half[0] = 0x60000000;
    tag->half[1] = 0;
    return tag + 1;
}

/* Build the shared vertex chain and one chain per strip group for every mesh below root. */
Tag *I3dMeshGroup_buildChains(Node *root, Tag *packet)
{
    VifSource first __attribute__((aligned(16)));
    VifSource second __attribute__((aligned(16)));
    VifSource third __attribute__((aligned(16)));
    Node *it = range_begin(root->child);
    Node *end = range_end(root->child);

    do {
        Mesh *mesh = it->data;
        Node *part = it->child;
        Node *range, *group, *last;
        Tag *start, *result;
        u32 *link;

        open_stream(&first, part[4].child, 0x1DC, 0);
        open_range(&second, &((Node *)it->child)[2], 0x22C, 0);
        start = (Tag *)align16((u32)packet);
        mesh->address = physical((u32)start);
        result = I3dVertexStream_addToPacket(&first, start, 0x1DC, 0);
        result = I3dVertexStream_addToPacket(&second, result, 0x22C, 0);
        packet = finish(result);

        link = mesh->links;
        range = it->child;
        group = range->child;
        last = range_end(range);
        do {
            Tag *cursor = (Tag *)align16((u32)packet);
            Node *strips, *s, *stop;
            *link = physical((u32)cursor);
            strips = group->child;
            s = strips->child;
            stop = range_end(strips);
            do {
                Strip *strip;
                u32 n;
                u64 tag, vif;
                open_range(&first, &((Node *)s->child)[0], 0x17, 1);
                open_range(&third, &((Node *)s->child)[1], 0x2B, 1);
                strip = s->data;
                n = strip->qwc;
                tag = dma_tag(strip->indices, 0x30000000, n);
                vif = vif_pair(0x01000101, (n << 18) | 0x65008003);
                cursor->half[0] = tag;
                cursor->half[1] = vif;
                cursor++;
                cursor = I3dVertexStream_addToPacket(&first, cursor, 0x17, 1);
                cursor = I3dVertexStream_addToPacket(&third, cursor, 0x2B, 1);
                cursor->half[0] = dma_tag((u32)&D_00720D40[strip->kind], 0x30000000, 3);
                cursor->half[1] = 0x6C02800001000101ULL;
                cursor++;
            } while (++s != stop);
            result = finish(cursor);
            packet = result;
            group++;
            link++;
        } while (group != last);
    } while (++it != end);
    return packet;
}
