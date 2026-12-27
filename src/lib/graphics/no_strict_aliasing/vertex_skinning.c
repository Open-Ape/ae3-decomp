#include "common.h"

/* matching device: -fno-strict-aliasing keeps the tag writes in source order. */

/* Layouts inferred from the loads here and in I3dVertexStream_reserveCopy. Each influence names a point by its byte offset. */
typedef struct { u128 row[4]; } Matrix;
typedef struct { u32 offset, weight; } Influence;
typedef struct { Influence *influences; u16 bone; u8 count; } Batch;
typedef struct { Batch *batch; u8 pad[12]; } Slot;
typedef struct { u128 *data; u32 left, count, position, active; } Buffer;
typedef struct { u16 count; u8 pad, id; u32 address; u32 pad8[2]; } __attribute__((aligned(16))) Tag;

extern void i3d_clearQuadwords(u128 *p, u32 count);
extern u128 *I3dVertexStream_reserveCopy(Buffer *buffer, u128 *next);

static inline u32 physical(u32 address)
{
    return (address << 4) >> 4;
}

/* matching device: wait for the DMA channel and program it as one block; the scratch registers are outputs.
 * The assembler pads the short loop. */
static inline void toScratchpad(u32 destination, const void *source, u32 count)
{
    u32 base, status, start;
    __asm__ volatile(
        "1:\tlui %0,0x1001\n\tli %1,0x200\n\tli %2,0x100\n\tbc0f 1b\n\t"
        "sw %1,-0x1FF0(%0)\n\tsync.p\n\tsync\n\tsw %5,-0x2BE0(%0)\n\tsw %3,-0x2B80(%0)\n\t"
        "sw %4,-0x2BF0(%0)\n\tsw %2,-0x2C00(%0)"
        : "=&r"(base), "=&r"(status), "=&r"(start)
        : "r"(destination), "r"(physical((u32)source)), "r"(count) : "memory");
}

/* matching device: the same block for the chain that sends the scratchpad back. */
static inline void sendChain(const Tag *tag)
{
    u32 base, status, start;
    __asm__ volatile(
        "1:\tlui %0,0x1001\n\tli %1,0x100\n\tli %2,0x104\n\tbc0f 1b\n\t"
        "sw %1,-0x1FF0(%0)\n\tsync.p\n\tsync\n\tsw $0,-0x2FE0(%0)\n\tsw %3,-0x2F80(%0)\n\t"
        "sw %2,-0x3000(%0)"
        : "=&r"(base), "=&r"(status), "=&r"(start) : "r"(tag) : "memory");
}

static inline void setTag(Tag *tag, u32 count, u32 id, const Buffer *buffer)
{
    u32 address;
    /* matching device: the EE stores a zero quadword directly from $zero. */
    __asm__ volatile("sq $0,0(%0)" : : "r"(tag) : "memory");
    tag->count = count;
    address = physical((u32)buffer->data);
    tag->id = id;
    tag->address = address;
}

/* matching device: load both matrices and start the VU0 program that combines them. The two unused outputs
 * raise the use count of the batch pointer, which gives it t5 ahead of the bone index. */
static inline void selectBone(const Matrix *local, const Matrix *parent, const Batch *batch)
{
    u32 unused0, unused1;
    __asm__ volatile(
        "pref 0,0(%3)\n\tlqc2 $vf8,0(%2)\n\tlqc2 $vf9,16(%2)\n\tlqc2 $vf10,32(%2)\n\tlqc2 $vf11,48(%2)\n\t"
        "pref 0,0(%4)\n\tlqc2 $vf4,0(%3)\n\tlqc2 $vf5,16(%3)\n\tlqc2 $vf6,32(%3)\n\tlqc2 $vf7,48(%3)\n\t"
        "vcallms 0xF0" : "=r"(unused0), "=r"(unused1) : "r"(local), "r"(parent), "r"(batch) : "memory");
}

/* matching device: the VU0 microprogram loop. It alternates two register sets, so each pass stores the sums of
 * one influence while the next is computed. Offsets go through v1 and weights through v0. */
static inline void addInfluences(Influence *influence, const Influence *stop, u32 scratchpad, u128 *second)
{
    __asm__ volatile(
        "lw $3,0(%0)\n\tlw $2,4(%0)\n\taddu $12,%1,$3\n\taddu $13,%2,$3\n\tqmtc2.i $2,$vf3\n\t"
        "lqc2 $vf4,0($12)\n\tlqc2 $vf5,0x1010($12)\n\tlqc2 $vf6,0x800($12)\n\tlqc2 $vf7,0($13)\n\t"
        "vcallms 0x88\n"
        "1:\tlw $3,8(%0)\n\taddiu %0,8\n\tlw $2,4(%0)\n\tpref 0,64(%0)\n\taddu $14,%1,$3\n\t"
        "lqc2 $vf1,0($14)\n\taddu $15,%2,$3\n\tlqc2 $vf2,0x1010($14)\n\tlqc2 $vf15,0x800($14)\n\t"
        "lqc2 $vf16,0($15)\n\tqmtc2.i $2,$vf3\n\tvcallms 0xCD0\n\tsqc2 $vf5,0x1010($12)\n\t"
        "sqc2 $vf7,0($13)\n\tbeq %0,%3,2f\n\t"
        "lw $3,8(%0)\n\taddiu %0,8\n\tlw $2,4(%0)\n\tpref 0,64(%0)\n\taddu $12,%1,$3\n\t"
        "lqc2 $vf4,0($12)\n\taddu $13,%2,$3\n\tlqc2 $vf5,0x1010($12)\n\tlqc2 $vf6,0x800($12)\n\t"
        "lqc2 $vf7,0($13)\n\tqmtc2.i $2,$vf3\n\tvcallms 0x88\n\tsqc2 $vf2,0x1010($14)\n\t"
        "sqc2 $vf16,0($15)\n\tbne %0,%3,1b\n2:"
        : "+r"(influence) : "r"(scratchpad), "r"(second), "r"(stop)
        : "$2", "$3", "$12", "$13", "$14", "$15", "memory");
}

/* Skins two point sets on the scratchpad. Copies both inputs in, clears the two sums, adds every weighted
 * influence and sends the sums to the output buffers with a two-tag chain. Returns the uncached end address. */
u32 I3dVertexStream_skin(Buffer *points, Buffer *normals, u32 end, Slot *slot, Slot *last,
                  const Matrix *parents, const Matrix *locals, const u16 *bones)
{
    u32 count = points->count;
    u128 *pointSums = (u128 *)0x70001010;
    u128 *normalSums = pointSums + count + 1;
    u32 normalInput = 0x70000800;
    u32 scratchpad;
    u128 *next;
    Tag *head, *tail;
    const Tag *chain;

    toScratchpad(0x70000000, points->data, count);
    i3d_clearQuadwords(pointSums, count);
    toScratchpad(normalInput, normals->data, count);
    i3d_clearQuadwords(normalSums, count);
    /* matching device: wait for the DMA condition on COP0. */
    __asm__ volatile("1:\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tbc0f 1b" : : : "memory");
    scratchpad = 0x70000000;
    /* matching device: vf16 is saved in VU0 memory around the loop. */
    __asm__ volatile("vsqi.xyzw $vf16,($vi0++)" : : : "memory");
    do {
        Batch *batch = slot->batch;
        Influence *influences;

        selectBone(locals + batch->bone, parents + bones[batch->bone], batch);
        influences = batch->influences;
        addInfluences(influences, influences + batch->count - 2, scratchpad, normalSums);
    } while (++slot != last);
    __asm__ volatile("vlqi.xyzw $vf16,($vi0++)" : : : "memory");
    next = I3dVertexStream_reserveCopy(points, (u128 *)physical((end + 127) & ~127));
    next = I3dVertexStream_reserveCopy(normals, next);
    end = physical(((u32)next + 127) & ~127) | 0x30000000;
    head = (Tag *)(pointSums - 1);
    chain = head;
    tail = (Tag *)(normalSums - 1);
    setTag(head, count, 0, points);
    setTag(tail, count, 0x70, normals);
    sendChain(chain);
    return end;
}
