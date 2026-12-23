#include "common.h"

/* matching device: x030926 with -O2 -G0 follows the graphics routines. */

typedef union {
    u64 halves[2];
    u32 words[4];
} DmaTag;

typedef struct {
    u32 address;
} DmaAddress;

/* Layout inferred from the resource traversal and the packet address lists. */
typedef struct { DmaAddress *links; u32 address; u8 pad, value; } Data;
typedef struct { u8 pad[0x30]; u8 *matrix; } Part;
typedef struct { Data *data; s32 field4; Part *part; s32 fieldC; } Entry;
typedef struct {
    u8 pad[0x834];
    union { void *camera; u32 address; };
} Context;
typedef union { f32 depth; s32 bits; } SortKey;
typedef f32 Vec4[4] __attribute__((aligned(16)));
typedef f32 Matrix[16] __attribute__((aligned(16)));

/* Resource descriptors have a 24-bit count and a 16-byte stride. */
typedef struct { u32 pad[2]; s8 *map; s16 index; } Item;
typedef struct { Item *item; u8 pad[12]; } Group;
/* matching device: the word views preserve possible aliases when loading the map and queue. */
typedef union Resource {
    struct {
        s32 id;
        u32 count;
        union Resource *children;
        s32 fieldC;
    };
    u32 words[4];
} Resource;
typedef struct {
    u8 transform[0x40];
    u8 view[0x40];
    u8 source[0x10];
    union { u32 address; void *ptr; };
    u8 pad94[8];
    Resource *root;
    u8 padA0[8];
    s32 fieldA8, fieldAC;
} State;
typedef union {
    struct {
        u8 pad[0x10];
        u32 *queue;
        s32 sorted, field18;
        DmaAddress *targets;
        s32 index;
    };
    u32 words[9];
} Packet;

Packet *func_003BBB50(Context *, Resource *, s32);
char *func_003A9300(char *);
u32 *func_003B57C0(u64 *, const void *, u8, u32);
DmaTag *func_003B5890(DmaTag *, const s8 *, const DmaAddress *, const DmaAddress *, u32);
void func_003B5900(Group *, u32 *, s32, u32, DmaAddress *, s8 *, u32, u8 *, s32, s32, u8, Context *, State *);
void func_003B6740(Group *, u32 *, s32, u32, DmaAddress *, s8 *, u32, u8 *, Context *, State *);

s32 func_003A9270(char *);
s32 func_003A9280(void *);
void func_003BD368(void *, void *, void *);
f32 func_003BAC00(void *, void *);
u32 func_003B8840(u32 *, u32, s32, s32);
s32 func_003B8898(void *, s32);
void func_003BD690(void *, void *, void *);
s32 func_003BA898(void *, void *);

/* matching device: the last word is declared with 32 bits here; the definition takes 64 and uses the low half. */
extern u64 *func_003AFD98(u64 *, u16, u8, s64, u32, s32);
extern void func_003BD2E0(u32 *, const void *);

/* Emit one DMA CALL tag with no VIF commands. */
static inline DmaTag *tag(DmaTag *packet, u32 address)
{
    packet->halves[0] = ((u64)address << 32) | 0x50000000;
    packet->halves[1] = 0;
    return packet + 1;
}

/* Pair enabled addresses as in func_003B5890. */
static inline DmaTag *links(DmaTag *packet, const s8 *indices, const DmaAddress *first,
                            const DmaAddress *second, u32 count)
{
    u32 i;
    for (i = 0; i < count; i++) {
        s32 index = indices[i];
        if (index != -1) {
            packet = tag(packet, first[i].address);
            packet = tag(packet, second[index].address);
        }
    }
    return packet;
}

/* Flip the sign bit for nonnegative depths and complement negative depths. */
static inline u32 depthKey(f32 depth)
{
    SortKey key;
    key.depth = depth;
    /* matching device: preserve the separate copy and sign shift before queue insertion. */
    register s32 bits asm("$15") = key.bits;
    register s32 copy asm("$5") = bits;
    register s32 sign asm("$14") = bits >> 31;
    return copy ^ (sign | 0x80000000);
}

/* Inlined form of the control upload in func_003B57C0. */
static inline DmaTag *control(DmaTag *packet, const void *source, u8 clipping, u32 value)
{
    u32 cursor = (u32)func_003AFD98((u64 *)packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
    u32 *words = (u32 *)cursor;
    DmaTag *header = (DmaTag *)cursor;
    header->words[0] = 0x190;
    header->words[1] = 0x3F4;
    header->words[2] = 0x3F2;
    func_003BD2E0(words + 4, source);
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

void func_003B62C0(Group *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, u32 n,
                   u8 *special, Context *ctx, State *state)
{
    Matrix matrix;
    Entry *it = (Entry *)func_003A9270((char *)obj);
    Entry *end = (Entry *)func_003A9280(obj);
    u8 *source = state->source;
    DmaTag *packet = (DmaTag *)func_003B8840(queue, 0, 0, index);
    packet = tag(packet, address);
    /* matching device: keep the camera in s7 across the clipping calls. */
    register void *cam asm("$23") = ctx->camera;
    do {
        s32 result = 2;
        if (special != it->part->matrix) {
            func_003BD690(matrix, state->transform, it->part->matrix);
            result = func_003BA898(cam, matrix);
            if (!result)
                continue;
        }
        Data *data = it->data;
        packet = tag(packet, data->address);
        packet = control(packet, source, result == 2, data->value);
        packet = links(packet, map, targets, data->links, n);
    } while (++it != end);
    func_003B8898(queue, (s32)packet);
}

void func_003B6508(Group *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, u32 n,
                  Context *ctx, State *state)
{
    Vec4 pos;
    Entry *it = (Entry *)func_003A9270((char *)obj);
    Entry *end = (Entry *)func_003A9280(obj);
    u8 *source = state->source;
    void *cam = ctx->camera;
    do {
        func_003BD368(pos, state->transform, it->part->matrix + 0x30);
        f32 depth = func_003BAC00(cam, pos);
        DmaTag *packet = (DmaTag *)func_003B8840(queue, depthKey(depth), 0, index);
        Data *data = it->data;
        packet = tag(packet, address);
        packet = tag(packet, data->address);
        packet = control(packet, source, 0, data->value);
        packet = links(packet, map, targets, data->links, n);
        func_003B8898(queue, (s32)packet);
    } while (++it != end);
}

void func_003B6FE0(Group *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, u32 n,
                  Context *ctx, State *state)
{
    Matrix matrix;
    Entry *it = (Entry *)func_003A9270((char *)obj);
    Entry *end = (Entry *)func_003A9280(obj);
    u8 *source = state->source;
    DmaTag *packet = (DmaTag *)func_003B8840(queue, 0, 0, index);
    packet = tag(packet, address);
    void *cam = ctx->camera;
    do {
        s32 result;
        func_003BD690(matrix, state->view, it->part->matrix);
        result = func_003BA898(cam, matrix);
        if (!result)
            continue;
        Data *data = it->data;
        packet = tag(packet, data->address);
        packet = control(packet, source, result == 2, data->value);
        packet = links(packet, map, targets, data->links, n);
    } while (++it != end);
    func_003B8898(queue, (s32)packet);
}

void func_003B7220(Group *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, u32 n,
                  Context *ctx, State *state)
{
    Vec4 pos;
    Entry *it = (Entry *)func_003A9270((char *)obj);
    Entry *end = (Entry *)func_003A9280(obj);
    u8 *source = state->source;
    void *cam = ctx->camera;
    do {
        func_003BD368(pos, state->view, it->part->matrix + 0x30);
        f32 depth = func_003BAC00(cam, pos);
        DmaTag *packet = (DmaTag *)func_003B8840(queue, depthKey(depth), 0, index);
        Data *data = it->data;
        packet = tag(packet, address);
        packet = tag(packet, data->address);
        packet = control(packet, source, 0, data->value);
        packet = links(packet, map, targets, data->links, n);
        func_003B8898(queue, (s32)packet);
    } while (++it != end);
}

void func_003B7460(Group *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, u32 n,
                  Context *ctx, State *state)
{
    Matrix matrix;
    Entry *it = (Entry *)func_003A9270((char *)obj);
    Entry *end = (Entry *)func_003A9280(obj);
    u8 *source = state->source;
    u8 *view = state->view;
    void *cam = ctx->camera;
    /* matching device: separate the two advances so the visible path can fill the call delay slot. */
    do {
        f32 depth;
        DmaTag *packet;
        Data *data;
        s32 result;
        func_003BD690(matrix, view, it->part->matrix);
        result = func_003BA898(cam, matrix);
        if (__builtin_expect(result != 0, 1))
            goto draw;
        ++it;
    next:
        if (it == end)
            return;
        continue;
    draw:
        depth = func_003BAC00(cam, &matrix[12]);
        packet = (DmaTag *)func_003B8840(queue, depthKey(depth), 0, index);
        data = it->data;
        packet = tag(packet, address);
        packet = tag(packet, data->address);
        packet = control(packet, source, result == 2, data->value);
        packet = links(packet, map, targets, data->links, n);
        func_003B8898(queue, (s32)packet);
        ++it;
        goto next;
    } while (1);
}

static inline s32 useBatch(s32 flags, State *state)
{
    s32 enabled = 0;
    if (flags & 3) {
        if (!state->fieldAC) {
            /* matching device: preserve the branch-likely that sets the flag in its delay slot. */
            asm("");
        } else {
            enabled = 1;
        }
    }
    return enabled;
}

void func_003B5048(Context *ctx, Group *begin, Group *end, u8 *special, s32 initial, s32 flags, State *state)
{
    /* matching device: move the initial group to a0 before testing the flags. */
    register Group *first asm("$4") = begin;
    s32 enabled = useBatch(flags, state);
    Group *p = first;
    u8 active = enabled;
    do {
        Matrix matrix;
        Item *item;
        s32 mode = initial;
        u8 *ref = special;
        if (mode == 2) {
            u8 *current = *(u8 **)func_003A9300((char *)p);
            if (ref != current) {
                ref = current;
                func_003BD690(matrix, state->transform, current);
                mode = func_003BA898(ctx->camera, matrix);
                if (mode)
                    goto draw;
                if (++p == end)
                    return;
                continue;
            }
        }
    draw:
        item = p->item;
        Resource *resource = &state->root->children->children[item->index];
        Packet *info = func_003BBB50(ctx, resource, state->fieldA8);
        u32 count = (resource->children->count << 8) >> 8;
        u32 *queue = info->queue;
        s8 *map = item->map;
        u32 address = state->address;
        s32 index = info->index;
        DmaAddress *targets = info->targets;
        if (!active) {
            if (!info->sorted) {
                if (mode == 1) {
                    Entry *it = (Entry *)func_003A9270((char *)p);
                    Entry *last = (Entry *)func_003A9280(p);
                    u8 *source = state->source;
                    DmaTag *packet = (DmaTag *)func_003B8840(queue, 0, 0, index);
                    packet = tag(packet, address);
                    do {
                        Data *data = it->data;
                        packet = tag(packet, data->address);
                        packet = (DmaTag *)func_003B57C0((u64 *)packet, source, 0, data->value);
                        packet = func_003B5890(packet, map, targets, data->links, count);
                    } while (++it != last);
                    func_003B8898(queue, (s32)packet);
                } else {
                    func_003B62C0(p, queue, index, address, targets, map, count, ref, ctx, state);
                }
            } else if (mode == 1) {
                func_003B6508(p, queue, index, address, targets, map, count, ctx, state);
            } else {
                func_003B6740(p, queue, index, address, targets, map, count, ref, ctx, state);
            }
        } else {
            func_003B5900(p, queue, index, address, targets, map, count, ref, mode, flags, info->sorted != 0, ctx, state);
        }
        if (++p == end)
            return;
    } while (1);
}

void func_003B5508(Context *ctx, Group *begin, Group *end, s32 mode, s32 flags, State *st)
{
    /* matching device: keep the draw state in s4 and the initial group in a0. */
    register State *state asm("$20") = st;
    register Group *first asm("$4") = begin;
    s32 enabled = useBatch(flags, state);
    Group *p = first;
    u8 active = enabled;
    do {
        Item *item = p->item;
        Resource *resource = &state->root->children->children[item->index];
        Packet *info = func_003BBB50(ctx, resource, state->fieldA8);
        s8 *map = item->map;
        u32 count = (resource->children->count << 8) >> 8;
        u32 *queue = info->queue;
        u32 address = state->address;
        s32 index = info->index;
        DmaAddress *targets = info->targets;
        if (!active) {
            if (!info->sorted) {
                if (mode == 1) {
                    Entry *it = (Entry *)func_003A9270((char *)p);
                    Entry *last = (Entry *)func_003A9280(p);
                    u8 *source = state->source;
                    /* matching device: move the queue into a0 before the index into a3. */
                    register u32 *q asm("$4") = queue;
                    asm("");
                    DmaTag *packet = (DmaTag *)func_003B8840(q, 0, 0, index);
                    packet = tag(packet, address);
                    do {
                        Data *data = it->data;
                        packet = tag(packet, data->address);
                        packet = (DmaTag *)func_003B57C0((u64 *)packet, source, 0, data->value);
                        packet = func_003B5890(packet, map, targets, data->links, count);
                    } while (++it != last);
                    func_003B8898(queue, (s32)packet);
                } else {
                    func_003B6FE0(p, queue, index, address, targets, map, count, ctx, state);
                }
            } else if (mode == 1) {
                func_003B7220(p, queue, index, address, targets, map, count, ctx, state);
            } else {
                func_003B7460(p, queue, index, address, targets, map, count, ctx, state);
            }
        } else {
            func_003B5900(p, queue, index, address, targets, map, count, 0, mode, flags, info->sorted != 0, ctx, state);
        }
        if (++p == end)
            return;
    } while (1);
}
