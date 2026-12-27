#include "common.h"

/* matching device: -fno-strict-aliasing preserves the order of the descriptor loads and packet stores. */

typedef union {
    u64 halves[2];
    u32 words[4];
} DmaTag;

typedef struct {
    u32 address;
} DmaAddress;

/* Layout inferred from the resource traversal and the packet address lists. */
typedef struct { DmaAddress *links; u32 address; u8 pad, value; } Data;
typedef struct {
    u32 id, count;
    u8 *base;
    u32 fieldC;
} Range;
typedef struct {
    u8 pad[0x28];
    void *second;
    u8 pad2C[0x1C];
    void *first;
    u32 field4C;
    Range range;
} Part;
typedef struct { Data *data; s32 field4; Part *part; s32 fieldC; } Entry;
typedef struct {
    u8 pad[0x814];
    char *buffer;
    u8 pad818[0x1C];
    void *camera;
} Context;
typedef union { f32 depth; s32 bits; } SortKey;
typedef f32 Vec4[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad[0x80];
    u8 source[16];
    u32 address;
    void *transform;
    void *param;
    void *root;
    void **second;
    void **first;
} State;

typedef struct {
    u32 addr, qwc, length, kind, copied;
} VifSource;

typedef struct {
    u32 address;
    DmaAddress *links;
    u32 value;
    SortKey key;
    u32 clip;
} Record;

s32 I3dMeshGroup_getMeshesBegin(char *);
s32 I3dMeshGroup_getMeshesEnd(void *);
s32 I3dRender_getWritePointer(char *);
s32 I3dRender_setWritePointer(void *, s32);
u32 DrawQueue_beginUnalignedPacketWithSetup(u32 *, u32, s32, s32);
s32 DrawQueue_endUnalignedPacketWithSetup(void *, s32);
void I3dVertexStream_setSource(VifSource *, void *);
u32 I3dVertexStream_skin(VifSource *, VifSource *, u32, void *, void *, void *, void *, void *);
DmaTag *I3dVertexStream_addToPacket(const VifSource *, DmaTag *, u32, u8);
DmaTag *dmaPacket_addLayerCalls(DmaTag *, const s8 *, const DmaAddress *, const DmaAddress *, u32);

u32 DrawQueue_beginUnalignedPlainPacket(u32 *, s32);
/* matching device: the definition returns s32 and takes a byte pointer; the result is not used here. */
void DrawQueue_endUnalignedPlainPacket(u32 *, u32);
/* matching device: the definition takes s32 and s64 parameters. The narrow types here give the constants used at
   the call. */
extern u64 *dmaPacket_addTag(u64 *, u16, u8, s64, u32, s64);
extern void vu0_copyVector(u32 *, const void *);

/* Emit one DMA CALL tag with no VIF commands. */
static inline DmaTag *tag(DmaTag *packet, u32 address)
{
    packet->halves[0] = ((u64)address << 32) | 0x50000000;
    packet->halves[1] = 0;
    return packet + 1;
}

/* Inlined form of the control upload in dmaPacket_addMeshStart. */
static inline DmaTag *control(DmaTag *packet, const void *source, u8 clipping, u32 value)
{
    u32 cursor = (u32)dmaPacket_addTag((u64 *)packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
    u32 *words = (u32 *)cursor;
    DmaTag *header = (DmaTag *)cursor;
    header->words[0] = 0x190;
    header->words[1] = 0x3F4;
    header->words[2] = 0x3F2;
    vu0_copyVector(words + 4, source);
    words[8] = 0;
    words[9] = clipping ? 0x8000 : 0;
    words[10] = 0;
    words[11] = value;
    words[12] = 0x60028003;
    words[13] = 0x15;
    words[14] = 0;
    words[15] = 0x14000001;
    cursor += 64;
    return (DmaTag *)cursor;
}

/* Close a chain with a DMA RET tag. */
static inline DmaTag *finish(DmaTag *packet)
{
    packet->halves[0] = 0x60000000;
    packet->halves[1] = 0;
    packet++;
    return packet;
}

void i3d_queueSkinnedGroup(char *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, const u32 count,
                  const u8 clip, char *buffer, State *state)
{
    /* The 0x140-byte batch holds sixteen 20-byte records. */
    Record records[16];
    VifSource first __attribute__((aligned(16)));
    VifSource second __attribute__((aligned(16)));
    Entry *it = (Entry *)I3dMeshGroup_getMeshesBegin(obj);
    Entry *end = (Entry *)I3dMeshGroup_getMeshesEnd(obj);
    DmaTag *packet = (DmaTag *)DrawQueue_beginUnalignedPacketWithSetup(queue, 0, 0, index);
    DrawQueue_endUnalignedPacketWithSetup(queue, (s32)tag(packet, address));
    void *param = state->param;
    void *firstParam = *state->first;
    void *secondParam = *state->second;
    u8 *source = state->source;

    do {
        Record *next = records;
        u32 cursor = I3dRender_getWritePointer(buffer);
        u32 n = end - it;
        if (n > 16)
            n = 16;
        Entry *limit = it + n;
        do {
            I3dVertexStream_setSource(&first, it->part->first);
            I3dVertexStream_setSource(&second, it->part->second);
            Range *range = &it->part->range;
            u8 *start = range->base;
            u8 *stop = start + ((range->count << 8) >> 4);
            cursor = I3dVertexStream_skin(&first, &second, cursor, start, stop, param, firstParam, secondParam);
            cursor = (cursor + 15) & ~15U;
            next->address = (cursor << 4) >> 4;
            DmaTag *tag1 = I3dVertexStream_addToPacket(&first, (DmaTag *)cursor, 0x1DC, 0);
            cursor = (u32)finish(I3dVertexStream_addToPacket(&second, tag1, 0x22C, 0));
            Data *data = it->data;
            next->value = data->value;
            next->links = data->links;
            next->clip = clip;
            ++next;
        } while (++it != limit);
        I3dRender_setWritePointer(buffer, cursor);
        packet = (DmaTag *)DrawQueue_beginUnalignedPlainPacket(queue, 0);
        Record *r;
        for (r = records; r != next; ++r) {
            packet = tag(packet, r->address);
            packet = control(packet, source, r->clip != 0, r->value);
            packet = dmaPacket_addLayerCalls(packet, map, targets, r->links, count);
        }
        DrawQueue_endUnalignedPlainPacket(queue, (u32)packet);
    } while (it != end);
}
