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
void I3dVertexStream_getCenter(VifSource *, Vec4);
void vu0_transformVector(void *, void *, void *);
f32 I3dPreparedCamera_getDepth(void *, void *);
u32 *dmaPacket_addMeshStart(u64 *, const void *, u8, u32);
DmaTag *dmaPacket_addLayerCalls(DmaTag *, const s8 *, const DmaAddress *, const DmaAddress *, u32);

/* Emit one DMA CALL tag with no VIF commands. */
static inline DmaTag *tag(DmaTag *packet, u32 address)
{
    packet->halves[0] = ((u64)address << 32) | 0x50000000;
    packet->halves[1] = 0;
    return packet + 1;
}

void i3d_queueSkinnedGroupSorted(char *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, u32 count,
                  u8 clip, Context *ctx, State *state)
{
    /* The 0x140-byte batch holds sixteen 20-byte records. */
    Record records[16];
    VifSource first __attribute__((aligned(16)));
    VifSource second __attribute__((aligned(16)));
    Vec4 position;
    Entry *it = (Entry *)I3dMeshGroup_getMeshesBegin(obj);
    Entry *end = (Entry *)I3dMeshGroup_getMeshesEnd(obj);
    void *param = state->param;
    void *firstParam = *state->first;
    void *secondParam = *state->second;
    char *buffer = ctx->buffer;
    void *cam = ctx->camera;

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
            I3dVertexStream_getCenter(&first, position);
            vu0_transformVector(position, state->transform, position);
            next->key.depth = I3dPreparedCamera_getDepth(cam, position);
            cursor = (cursor + 15) & ~15U;
            next->address = (cursor << 4) >> 4;
            DmaTag *tag1 = I3dVertexStream_addToPacket(&first, (DmaTag *)cursor, 0x1DC, 0);
            /* matching device: advance the second reference in v0 before saving the cursor. */
            register DmaTag *tail asm("$2") = I3dVertexStream_addToPacket(&second, tag1, 0x22C, 0);
            tail->halves[0] = 0x60000000;
            tail->halves[1] = 0;
            tail++;
            cursor = (u32)tail;
            Data *data = it->data;
            next->value = data->value;
            next->links = data->links;
            next->clip = clip;
            ++next;
        } while (++it != limit);
        I3dRender_setWritePointer(buffer, cursor);
        u8 *source = state->source;
        Record *r;
        for (r = records; r != next; ++r) {
            s32 bits = r->key.bits;
            u32 key = bits ^ ((bits >> 31) | 0x80000000);
            DmaTag *packet = (DmaTag *)DrawQueue_beginUnalignedPacketWithSetup(queue, key, 0, index);
            packet = tag(packet, address);
            packet = tag(packet, r->address);
            packet = (DmaTag *)dmaPacket_addMeshStart((u64 *)packet, source, r->clip != 0, r->value);
            packet = dmaPacket_addLayerCalls(packet, map, targets, r->links, count);
            DrawQueue_endUnalignedPacketWithSetup(queue, (s32)packet);
        }
    } while (it != end);
}
