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
typedef f32 Vec4[4] __attribute__((aligned(16)));
typedef f32 Matrix[16] __attribute__((aligned(16)));

typedef struct Group Group;
typedef struct {
    u8 transform[0x40];
    u8 view[0x40];
    u8 source[0x10];
    union { u32 address; void *ptr; };
    u8 pad94[8];
    void *root;
    u8 padA0[8];
    s32 fieldA8, fieldAC;
} State;
/* matching device: these take plain pointers; the definitions use the vector and matrix types for the same data. */
s32 func_003A9270(char *);
s32 func_003A9280(void *);
void func_003BD368(void *, void *, void *);
f32 func_003BAC00(void *, void *);
u32 func_003B8840(u32 *, u32, s32, s32);
s32 func_003B8898(void *, s32);
void func_003BD690(void *, void *, void *);
s32 func_003BA898(void *, void *);

/* matching device: as in func_003B57C0, the counts are narrow and the DMA address and VIF commands are 32-bit here;
   the definition takes wider integers. */
extern u64 *func_003AFD98(u64 *, u16, u8, u32, u32, u32);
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

/* Turns the float depth into an integer sort key. */
static inline u32 depthKey(f32 depth)
{
    /* matching device: keep the bits in t6 and a separate copy in t5. */
    register s32 bits asm("$14") = *(s32 *)&depth;
    register s32 copy asm("$13") = bits;
    s32 sign = *(s32 *)&depth >> 31;
    s32 key;
    sign |= 0x80000000;
    /* matching device: one xor whose result does not share a register with the copy. */
    asm("xor %0,%1,%2" : "=&r"(key) : "r"(copy), "r"(sign));
    return key;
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

/* Queues every entry of a group by its camera depth. An entry that uses the special matrix skips the clipping test
   and takes its depth from the position in that matrix. Names are inferred. */
void func_003B6740(Group *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, u32 n,
                   u8 *special, Context *ctx, State *state)
{
    Matrix matrix;
    Vec4 pos;
    Entry *it = (Entry *)func_003A9270((char *)obj);
    Entry *end = (Entry *)func_003A9280(obj);
    u8 *source = state->source;
    void *cam = ctx->camera;
    do {
        s32 result = 2;
        f32 depth;
        DmaTag *packet;
        Data *data;
        if (special == it->part->matrix)
            goto same;
        func_003BD690(matrix, state->transform, it->part->matrix);
        result = func_003BA898(cam, matrix);
        /* matching device: place the visible path after the loop exit. */
        if (__builtin_expect(result != 0, 1))
            goto draw;
        ++it;
    next:
        {
            /* matching device: load the end pointer into t7. */
            register Entry *last asm("$15") = end;
            if (it == last)
                return;
        }
        continue;
    draw:
        depth = func_003BAC00(cam, &matrix[12]);
    emit:
        packet = (DmaTag *)func_003B8840(queue, depthKey(depth), 0, index);
        data = it->data;
        packet = tag(packet, address);
        packet = tag(packet, data->address);
        packet = control(packet, source, result == 2, data->value);
        packet = links(packet, map, targets, data->links, n);
        func_003B8898(queue, (s32)packet);
        ++it;
        goto next;
    same:
        {
            /* matching device: keep the special matrix in t6 and set the arguments in order. */
            register u8 *ref asm("$14") = special;
            register void *to asm("$4") = pos;
            register void *by asm("$5") = state->transform;
            u8 *at = ref + 0x30;
            /* matching device: ref stays live, so the last argument is built in its own register. */
            asm("" : : "r"(ref));
            func_003BD368(to, by, at);
        }
        depth = func_003BAC00(cam, pos);
        goto emit;
    } while (1);
}
