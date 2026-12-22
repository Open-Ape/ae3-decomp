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

s32 func_003A9270(char *);
s32 func_003A9280(void *);
s32 func_003B3D80(char *);
s32 func_003B3D88(void *, s32);
u32 func_003B8840(u32 *, u32, s32, s32);
s32 func_003B8898(void *, s32);
void func_003BA090(VifSource *, void *);
u32 func_003BA2A0(VifSource *, VifSource *, u32, void *, void *, void *, void *, void *);
DmaTag *func_003BA7D8(const VifSource *, DmaTag *, u32, u8);
void func_003BA5F8(VifSource *, Vec4);
void func_003BD368(void *, void *, void *);
f32 func_003BAC00(void *, void *);
u32 *func_003B57C0(u64 *, const void *, u8, u32);
DmaTag *func_003B5890(DmaTag *, const s8 *, const DmaAddress *, const DmaAddress *, u32);

u32 func_003B8740(u32 *, s32);
/* matching device: the definition returns s32 and takes a byte pointer; the result is not used here. */
void func_003B8780(u32 *, u32);
/* matching device: the definition takes s32 and s64 parameters. The narrow types here give the constants used at
   the call. */
extern u64 *func_003AFD98(u64 *, u16, u8, u32, u32, u32);
extern void func_003BD2E0(u32 *, const void *);

/* Emit one DMA CALL tag with no VIF commands. */
static inline DmaTag *tag(DmaTag *packet, u32 address)
{
    packet->halves[0] = ((u64)address << 32) | 0x50000000;
    packet->halves[1] = 0;
    return packet + 1;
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

/* Close a chain with a DMA RET tag. */
static inline DmaTag *finish(DmaTag *packet)
{
    packet->halves[0] = 0x60000000;
    packet->halves[1] = 0;
    packet++;
    return packet;
}

void func_003B69D8(char *obj, u32 *queue, s32 index, u32 address, DmaAddress *targets, s8 *map, const u32 count,
                  const u8 clip, char *buffer, State *state)
{
    /* The 0x140-byte batch holds sixteen 20-byte records. */
    Record records[16];
    VifSource first __attribute__((aligned(16)));
    VifSource second __attribute__((aligned(16)));
    Entry *it = (Entry *)func_003A9270(obj);
    Entry *end = (Entry *)func_003A9280(obj);
    DmaTag *packet = (DmaTag *)func_003B8840(queue, 0, 0, index);
    func_003B8898(queue, (s32)tag(packet, address));
    void *param = state->param;
    void *firstParam = *state->first;
    void *secondParam = *state->second;
    u8 *source = state->source;

    do {
        Record *next = records;
        u32 cursor = func_003B3D80(buffer);
        u32 n = end - it;
        if (n > 16)
            n = 16;
        Entry *limit = it + n;
        do {
            func_003BA090(&first, it->part->first);
            func_003BA090(&second, it->part->second);
            Range *range = &it->part->range;
            u8 *start = range->base;
            u8 *stop = start + ((range->count << 8) >> 4);
            cursor = func_003BA2A0(&first, &second, cursor, start, stop, param, firstParam, secondParam);
            cursor = (cursor + 15) & ~15U;
            next->address = (cursor << 4) >> 4;
            DmaTag *tag1 = func_003BA7D8(&first, (DmaTag *)cursor, 0x1DC, 0);
            cursor = (u32)finish(func_003BA7D8(&second, tag1, 0x22C, 0));
            Data *data = it->data;
            next->value = data->value;
            next->links = data->links;
            next->clip = clip;
            ++next;
        } while (++it != limit);
        func_003B3D88(buffer, cursor);
        packet = (DmaTag *)func_003B8740(queue, 0);
        Record *r;
        for (r = records; r != next; ++r) {
            packet = tag(packet, r->address);
            packet = control(packet, source, r->clip != 0, r->value);
            packet = func_003B5890(packet, map, targets, r->links, count);
        }
        func_003B8780(queue, (u32)packet);
    } while (it != end);
}
