#include "common.h"

/* matching device: -fno-strict-aliasing preserves the order of the packet loads and stores. */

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
    Range groups;
    u8 pad10[0x10];
    Range second;
    u8 *matrix;
    u8 pad34[0xC];
    Range first, range;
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

typedef f32 Matrix[16] __attribute__((aligned(16)));
typedef struct { u32 address; u8 qwc, index; } DmaBlock;
typedef struct { DmaBlock *block; u32 field4; Range *ranges; u32 fieldC; } Piece;
typedef struct { u32 mask; f32 weights[5]; } Blend;
typedef struct { u8 data[64]; s32 count; } Weights;

typedef struct {
    u8 transform0[0x40], view[0x40];
    u8 source[16];
    u32 address;
    void *transform;
    void *param;
    void *root;
    void **second;
    void **first;
    s32 fieldA8;
    Blend *blend;
    u8 padB0[0x44];
    Weights weights[5];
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
s32 I3dRender_setWritePointer(void *, u32);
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

u32 DrawQueue_beginUnalignedPlainPacket(u32 *, u32);
s32 DrawQueue_endUnalignedPlainPacket(void *, u8 *);
void vu0_multiplyMatrices(void *, void *, void *);
s32 I3dPreparedCamera_testBox(void *, void *);
u32 I3dVertexStream_prepare(VifSource *, u32, void *, u32, void *, s32, s32, f32);
/* matching device: the definition takes s32 and s64 parameters. The narrow types here give the constants used at
   the call. */
u64 *dmaPacket_addTag(u64 *, u16, u8, s64, u32, s32);
void vu0_copyVector(u32 *, const void *);

/* Three quadwords that close one block, chosen by the block index. */
typedef struct { u128 row[3]; } Trailer;
extern const Trailer D_00720D40[];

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
static inline DmaTag *finish_tag(DmaTag *packet)
{
    packet->halves[0] = 0x60000000;
    packet->halves[1] = 0;
    packet++;
    return packet;
}

/* First quadword half of a DMA tag. */
static inline u64 make_tag(u32 address, u8 id, u16 qwc)
{
    return ((u64)address << 32) | (id << 24) | qwc;
}

/* Emit one DMA tag with its two VIF commands. */
static inline DmaTag *emit(DmaTag *packet, u32 address, u32 id, u32 qwc, u32 vif0, u64 vif1)
{
    u64 low = ((u64)address << 32) | (id << 24) | qwc;
    u64 high = (vif1 << 32) | vif0;
    packet->halves[0] = low;
    packet->halves[1] = high;
    packet++;
    return packet;
}

void i3d_queueDeformedMeshes(char *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map,
                   const u32 count, u8 *special, s32 initial, s32 flags, u8 sorted, Context *ctx, State *state)
{
    Record records[16];
    VifSource first __attribute__((aligned(16)));
    VifSource second __attribute__((aligned(16)));
    Entry *it = (Entry *)I3dMeshGroup_getMeshesBegin(obj);
    Entry *end = (Entry *)I3dMeshGroup_getMeshesEnd(obj);
    u32 mask = 0;
    Blend *blend = state->blend;
    if (blend)
        mask = blend->mask;
    if (!sorted) {
        DmaTag *head = (DmaTag *)DrawQueue_beginUnalignedPacketWithSetup(queue, 0, 0, index);
        head = tag(head, address);
        DrawQueue_endUnalignedPacketWithSetup(queue, (s32)head);
    }
    void *param = state->param;
    void *firstParam = 0;
    void *secondParam = *state->second;
    u8 *view = state->view;
    char *buffer = ctx->buffer;
    void *cam = ctx->camera;
    u32 kind = flags & 12;
    if (kind == 4)
        firstParam = *state->first;

    do {
        Record *next = records;
        u32 cursor = I3dRender_getWritePointer(buffer);
        u32 n = end - it;
        if (n > 16)
            n = 16;
        Entry *limit = it + n;
        do {
            s32 mode = initial;
            u8 *model = special;
            if (mode == 2 && !(mask & 1)) {
                Matrix matrix;
                switch (kind) {
                case 0:
                    if (model != it->part->matrix) {
                        model = it->part->matrix;
                        vu0_multiplyMatrices(matrix, state, model);
                        mode = I3dPreparedCamera_testBox(cam, matrix);
                    }
                    break;
                case 4:
                    break;
                case 12:
                    model = it->part->matrix;
                    vu0_multiplyMatrices(matrix, view, model);
                    mode = I3dPreparedCamera_testBox(cam, matrix);
                    break;
                }
            }
            if (!mode) {
                if (++it == end)
                    break;
                continue;
            }
            next->clip = mode == 2;
            if ((mask & 7) || kind == 4) {
                if (mask & 1) {
                    Range *src = &it->part->first;
                    cursor = I3dVertexStream_prepare(&first, cursor, src->base, src->count << 8 >> 8,
                                           state->weights[0].data, state->weights[0].count, flags, blend->weights[0]);
                } else {
                    I3dVertexStream_setSource(&first, it->part->first.base);
                }
                Range *src = &it->part->second;
                if (src->count << 8 >> 8) {
                    if (mask & 2) {
                        cursor = I3dVertexStream_prepare(&second, cursor, src->base, src->count << 8 >> 8,
                                               state->weights[1].data, state->weights[1].count, flags, blend->weights[1]);
                    } else {
                        I3dVertexStream_setSource(&second, src->base);
                    }
                } else {
                    second.addr = 0;
                }
                if (kind == 4) {
                    Range *range = &it->part->range;
                    u8 *start = range->base;
                    u8 *stop = start + ((range->count << 8) >> 4);
                    cursor = I3dVertexStream_skin(&first, &second, cursor, start, stop, param, firstParam, secondParam);
                }
                u32 aligned = (cursor + 15) & ~15U;
                next->address = (aligned << 4) >> 4;
                DmaTag *result = I3dVertexStream_addToPacket(&first, (DmaTag *)aligned, 0x1DC, 0);
                result = I3dVertexStream_addToPacket(&second, result, 0x22C, 0);
                cursor = (u32)finish_tag(result);
            } else {
                next->address = it->data->address;
            }
            if (sorted) {
                Vec4 depth;
                switch (kind) {
                case 0:
                    vu0_transformVector(depth, state, it->part->matrix + 0x30);
                    break;
                case 4: {
                    Vec4 position;
                    I3dVertexStream_getCenter(&first, position);
                    vu0_transformVector(depth, state->transform, position);
                    break;
                }
                case 12:
                    vu0_transformVector(depth, view, it->part->matrix + 0x30);
                    break;
                }
                next->key.depth = I3dPreparedCamera_getDepth(cam, depth);
            }
            next->value = it->data->value;
            if (mask & 0x18) {
                VifSource left[80], right[80];
                DmaAddress *start = (DmaAddress *)(((cursor + 127) & ~127U) << 4 >> 4);
                next->links = start;
                Range *groups = &it->part->groups;
                u32 numGroups = groups->count << 8 >> 8;
                u32 ending = (u32)(start + numGroups);
                DmaAddress *links = start;
                Entry *group = (Entry *)groups->base;
                Entry *last = group + numGroups;
                cursor = (((ending + 127) & ~127U) << 4 >> 4) | 0x30000000;
                do {
                    Range *pieces = &group->part->groups;
                    Piece *p = (Piece *)pieces->base;
                    Piece *finish = p + (pieces->count << 8 >> 8);
                    VifSource *l = left, *r = right;
                    do {
                        Range *src = p->ranges;
                        if (src->count << 8 >> 8) {
                            if (mask & 8) {
                                cursor = I3dVertexStream_prepare(l, cursor, src->base, src->count << 8 >> 8,
                                                       state->weights[3].data, state->weights[3].count, flags, blend->weights[3]);
                            } else {
                                I3dVertexStream_setSource(l, src->base);
                            }
                        } else {
                            l->addr = 0;
                        }
                        Range *src2 = p->ranges + 1;
                        if (src2->count << 8 >> 8) {
                            if (mask & 16) {
                                cursor = I3dVertexStream_prepare(r, cursor, src2->base, src2->count << 8 >> 8,
                                                       state->weights[4].data, state->weights[4].count, flags, blend->weights[4]);
                            } else {
                                I3dVertexStream_setSource(r, src2->base);
                            }
                        } else {
                            r->addr = 0;
                        }
                        ++p;
                        ++l;
                        ++r;
                    } while (p != finish);
                    DmaTag *q = (DmaTag *)((cursor + 15) & ~15U);
                    links->address = (u32)q << 4 >> 4;
                    {
                        VifSource *l = left, *r = right;
                        Range *pieces = &group->part->groups;
                        Piece *p = (Piece *)pieces->base;
                        Piece *finish = p + (pieces->count << 8 >> 8);
                        do {
                            DmaBlock *block = p++->block;
                            u32 qwc = block->qwc;
                            q = emit(q, block->address, 0x30, qwc, 0x01000101, (qwc << 18) | 0x65008003);
                            q = I3dVertexStream_addToPacket(l++, q, 23, 1);
                            q = I3dVertexStream_addToPacket(r++, q, 43, 1);
                            q->halves[0] = make_tag((u32)&D_00720D40[block->index], 0x30, 3);
                            q->halves[1] = 0x6C02800001000101ULL;
                            q++;
                        } while (p != finish);
                    }
                    cursor = (u32)finish_tag(q);
                    ++group;
                    ++links;
                } while (group != last);
            } else {
                next->links = it->data->links;
            }
            ++it;
            ++next;
        } while (it != limit);
        I3dRender_setWritePointer(buffer, cursor);
        u8 *source = state->source;
        if (sorted) {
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
        } else {
            DmaTag *packet = (DmaTag *)DrawQueue_beginUnalignedPlainPacket(queue, 0);
            Record *r;
            for (r = records; r != next; ++r) {
                packet = tag(packet, r->address);
                packet = control(packet, source, r->clip != 0, r->value);
                packet = dmaPacket_addLayerCalls(packet, map, targets, r->links, count);
            }
            DrawQueue_endUnalignedPlainPacket(queue, (u8 *)packet);
        }
    } while (it != end);
}
