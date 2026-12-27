/*
 * Helpers for code that writes its own drawing packets (include/game/files/draw_packets.h).
 *
 * Words such as 0x6C0001DC are UNPACK commands for the VIF: it stores the data behind the command in the memory of VU1. The
 * highest byte is the form of the data, then come the number of elements and the address there. With the bit 0x8000 the
 * address counts from the half of the double buffer that is being filled.
 *
 * The programs of VU1 come from the graphics library. A block of data for them begins with the address of a routine: VU_COPY
 * copies the quadwords behind it to a place that is given by its end and its start. The block ends with the address of the
 * next routine, or with 0.
 */
#include "game/files/draw_packets.h"

extern "C" {
extern void *i3dRender;                                    /* what the graphics library knows about the present picture */
s32 I3dRender_beginData(void *graphics);                          /* the next free place of its memory, a multiple of 128 */
void I3dRender_endData(void *graphics, s32 next);

/* Writes a DMA tag: number of quadwords, kind of tag, address of the data, two commands for the VIF. */
u64 *dmaPacket_addTag(u64 *p, s32 count, s32 kind, s64 address, u32 command1, s32 command2);
void vu0_copyMatrix(void *to, const void *from);             /* copies a matrix */

/* The first half of the head (GIF tag) for the drawing unit, with and without a texture: triangle fans with smooth colors that
 * are mixed with the picture. Probably for the triangles that VU1 has to cut at the border of the picture; the heads for the
 * strips themselves stand in drawPacket_stripConstants. */
extern const u64 drawPacket_fanHeadTextured, drawPacket_fanHeadPlain;
/* For each draw of 20 points, their numbers in the batch, 2 bytes each: 0 to 19, 18 to 37, ... and at last 72 to 79. */
extern const u8 drawPacket_pointNumbers[5][48];
/* The constants for a draw, without a texture and with one. */
extern const Qword drawPacket_stripConstants[2][4];
}

/* The kinds of DMA tags. */
enum DmaKind {
    DMA_CNT = 0x10000000,           /* the data stands behind the tag, and behind the data the next tag */
    DMA_NEXT = 0x20000000,          /* the next tag stands at the address */
    DMA_REF = 0x30000000            /* the data stands at the address, the next tag behind this one */
};

enum VifCommand {
    VIF_CYCLE_1 = 0x01000101,       /* STCYCL: unpack without gaps */
    VIF_CYCLE_FILL = 0x01005000,    /* STCYCL: unpack 80 quadwords without any data, only from the row register */
    VIF_FLUSH_PATH1 = 0x10000000,   /* FLUSHE: wait for the end of the program */
    VIF_FLUSH_ALL = 0x13000000,     /* FLUSHA */
    VIF_START = 0x14000001,         /* MSCAL: start VU1 at its address 1, for the block that was just stored */
    VIF_MASK = 0x20000000,          /* STMASK: the mask follows */
    VIF_ROW = 0x30000000,           /* STROW: the row register follows */
    VIF_DIRECT = 0x50000000         /* DIRECT: the data goes to the graphics chip */
};

enum {
    VU_COPY = 0x190,
    BATCH_POINTS = 80,              /* so many points fit into the memory of VU1 */
    DRAW_POINTS = 20                /* so many are drawn at a time */
};

static inline u64 vifPair(s32 first, s32 second)
{
    return ((s64)second << 32) | (s64)first;
}

static inline u64 secondCommand(s32 second)
{
    return (s64)second << 32;
}

static inline u64 dmaTag(s32 kind, u64 count, s32 address)
{
    u64 tag = (s64)address << 32;
    tag |= (s64)kind;
    tag |= count;
    return tag;
}

/* matching device: through a pointer, the compiler computes the address of the quadword first, as retail does. */
static inline void set(u64 *to, u64 value)
{
    *to = value;
}

/* The next DMA tag stands at the address. */
static inline void addDmaNext(Qword *p, s32 address)
{
    p->d[1] = 0;
    p->d[0] = ((s64)address << 32) | (s64)DMA_NEXT;
}

/* What the color of the points is multiplied with. */
struct Tint {
    u128 quad;

    Tint(f32 red, f32 green, f32 blue, f32 alpha)
    {
        /* matching device: the compiler has no operation that packs two floats in general registers. */
        typedef int Words __attribute__((vector_size(16)));
        Words low, high;
        asm("ppacw %0,%1,%2" : "=r"(low) : "r"(blue), "r"(red));
        asm("ppacw %0,%1,%2" : "=r"(high) : "r"(alpha), "r"(green));
        quad = (u128)__builtin_mips5900_ppacw(high, low);
    }
};

/* The points go to VU1 in batches of 80. A batch is drawn in pieces of 20 points. Batches and pieces begin with the last two
 * points of the one before, so that no triangle is missing. */
Qword *drawPacket_addTriangleStrip(Qword *p, const Qword *transform, u32 count, const u128 *texture, u128 color,
                                   const u128 *points, const Qword *view, f32 depth)
{
    /* What stays the same for all points. */
    p->d[0] = DMA_CNT | 11;
    p->d[1] = vifPair(VIF_CYCLE_1, VIF_FLUSH_PATH1);
    p++;
    p[0].w[0] = 0;
    p[0].w[1] = 0;
    p[0].w[2] = 0;
    p[0].w[3] = 0x6C098000;         /* UNPACK of 9 quadwords */
    p[1].w[0] = VU_COPY;
    p[1].w[1] = 0x3F7;
    p[1].w[2] = 0x3F4;
    set(&p[2].d[0], texture ? drawPacket_fanHeadTextured : drawPacket_fanHeadPlain);
    p[2].d[1] = 0x512A;
    /* The graphics chip multiplies a texture with the color and takes 128 as 1 there. */
    Tint *tint = (Tint *)&p[3];
    *tint = texture ? Tint(128.0f, 128.0f, 128.0f, 128.0f) : Tint(255.0f, 255.0f, 255.0f, 128.0f);
    p[4].f[0] = p[4].f[1] = p[4].f[2] = p[4].f[3] = 1.0f;
    p[5].w[0] = VU_COPY;
    p[5].w[1] = 0x3D6;
    p[5].w[2] = 0x3D2;
    p[5].w[3] = 0;
    vu0_copyMatrix(p + 6, transform);
    p[10].w[0] = 0x60018009;        /* UNPACK of one word */
    p[10].w[1] = 0;                 /* no further routine */
    p[10].w[2] = VIF_START;
    p[10].w[3] = 0;
    p += 11;

    /* The same color for all 80 points, probably in both halves of a double buffer. */
    p->d[0] = DMA_CNT | 3;
    p->d[1] = vifPair(VIF_CYCLE_FILL, VIF_ROW);
    p++;
    p[0].quad = color;
    p[1].w[0] = VIF_MASK;
    p[1].w[1] = 0x55555555;         /* everything from the row register */
    p[1].w[2] = 0x7C50003C;         /* UNPACK of 80 quadwords with the mask */
    p[1].w[3] = 0x7C500121;
    p[2].w[0] = VIF_CYCLE_1;
    p[2].w[1] = 0;
    p[2].w[2] = 0;
    p[2].w[3] = 0;
    p += 3;

    for (;;) {
        s32 batch = count > BATCH_POINTS ? BATCH_POINTS : count;
        p->d[0] = dmaTag(DMA_CNT, (u16)(batch + 4), 0);
        p->d[1] = vifPair(VIF_FLUSH_PATH1, (batch << 16) | 0x6C0001DC);
        p++;
        /* matching device: the address as a number, here and below. As points[i] the operands of the addition change places. */
        for (s32 i = 0; i < batch; i++)
            p[i].quad = *(const u128 *)((u32)points + (i << 4));
        p += batch;
        p[0].w[0] = 0;
        p[0].w[1] = 0;
        p[0].w[2] = 0;
        p[0].w[3] = 0x6C028000;
        p[1].w[0] = VU_COPY;
        p[1].w[1] = 0x3F4;
        p[1].w[2] = 0x3F3;
        p[2].w[0] = 0;
        p[2].w[1] = 0x8000;
        p[2].w[2] = 0;
        p[2].w[3] = batch;
        p[3].w[0] = 0x60028002;
        p[3].w[1] = 0x15;           /* the next routine; probably prepares the points of the batch */
        p[3].w[2] = 0;
        p[3].w[3] = VIF_START;
        p += 4;

        /* A copy of the texture coordinates. The DMA jumps over it; the draws below refer to it. */
        Qword *jump = p;
        p++;
        Qword *copy;
        if (texture) {
            s32 i = batch - 1;
            do {
                p[i].quad = *(const u128 *)((u32)texture + (i << 4));
                i--;
                /* matching device: loads the next points into the cache; there is no C for it. */
                asm("pref 0,0(%0)" : : "r"(&texture[i - 4]));
            } while (i >= 0);
            copy = p;
            p += batch;
        } else {
            copy = 0;
        }
        addDmaNext(jump, (s32)p);

        s32 first = 0;
        do {
            s32 number = batch - first;
            s32 overlap = 0;
            if (number > DRAW_POINTS) {
                number = DRAW_POINTS;
                overlap = 2;
            }
            if (texture) {
                p->d[1] = secondCommand((number << 16) | 0x6C008028);
                p->d[0] = dmaTag(DMA_REF, (u16)number, (s32)(copy + first));
                p++;
            }
            s32 groups = (number + 7) / 8;
            p->d[1] = secondCommand((groups << 19) | 0x66008050);
            p->d[0] = dmaTag(DMA_REF, (u16)groups, (s32)drawPacket_pointNumbers[first / (DRAW_POINTS - 2)]);
            p++;

            p->d[0] = DMA_CNT | 5;
            p->d[1] = 0x6C058000ULL << 32;
            p++;
            p[0].w[0] = VU_COPY;
            p[0].w[1] = 0x3F1;
            p[0].w[2] = 0x3EE;
            p[0].w[3] = 0;
            p[1] = view[2];
            p[2] = view[3];
            p[3].f[0] = depth;
            p[4].w[0] = 0x62C;      /* the next routine; probably moves the points by depth */
            p += 5;
            first += number - overlap;

            const Qword *next = drawPacket_stripConstants[0];
            /* matching device: the register of retail; the compiler would take another one. */
            register const Qword *constants asm("$11") = next;
            next += 4;
            if (texture)
                constants = next;
            p->d[0] = dmaTag(DMA_REF, 4, (s32)constants);
            p->d[1] = vifPair(0x68048005, VU_COPY);
            p++;
            p->d[0] = DMA_CNT;
            p->d[1] = ((u64)VIF_START << 32) | (u32)number;
            p++;
        } while (first != batch);

        batch -= 2;
        count -= batch;
        if (count < 3)
            break;
        if (texture)
            texture += batch;
        points += batch;
    }
    return p;
}

/* The registers of the graphics chip for a transfer. */
enum TransferRegister {
    GS_BITBLTBUF = 0x50,            /* address, width of the buffer and format of the destination */
    GS_TRXPOS = 0x51,               /* position in the buffer */
    GS_TRXREG = 0x52,               /* size of the image */
    GS_TRXDIR = 0x53                /* 0: to the graphics chip. Starts the transfer. */
};

u64 *drawPacket_addImage(u64 *p, u32 format, u32 width, u32 height, u32 address, u8 *data)
{
    u64 bufferWidth = (width + 63) >> 6;        /* in units of 64 pixels */
    u64 count = (width * height) >> 2;          /* quadwords of data */

    switch (format) {
    case PIXEL_FORMAT_16:
        count >>= 1;
        break;
    case PIXEL_FORMAT_PALETTE_8:
        count >>= 2;
        bufferWidth += bufferWidth & 1;
        break;
    case PIXEL_FORMAT_PALETTE_4:
        count >>= 3;
        bufferWidth += bufferWidth & 1;
        break;
    }

    p = dmaPacket_addTag(p, 5, DMA_CNT >> 24, 0, VIF_FLUSH_ALL, VIF_DIRECT | 5);
    p[0] = (1ULL << 60) | 0x8004;               /* four pairs of a value and the register for it */
    p[1] = 0xE;
    p[2] = ((u64)(s32)address << 32) | (bufferWidth << 48) | ((u64)(s32)format << 56);
    p[3] = GS_BITBLTBUF;
    p[4] = ((u64)(s32)height << 32) | width;
    p[5] = GS_TRXREG;
    p[6] = 0;
    p[7] = GS_TRXPOS;
    p[8] = 0;
    p[9] = GS_TRXDIR;
    p += 10;

    /* The pixels, at most 256 KB with one DMA tag. */
    if (count != 0) {
        u8 *pixels = data;
        /* matching device: a variable of its own; with count itself the two registers of the loop are exchanged. */
        u64 left = count;
        do {
            u64 size = left > 0x4000 ? 0x4000 : left;
            p = dmaPacket_addTag(p, 1, DMA_CNT >> 24, 0, VIF_FLUSH_ALL, VIF_DIRECT | 1);
            p[0] = (1ULL << 59) | 0x8000 | size;
            p[1] = 0;
            p += 2;
            p = dmaPacket_addTag(p, (u16)size, DMA_REF >> 24, (s32)pixels, 0, VIF_DIRECT | (s32)size);
            pixels += size * 16;
            left -= size;
        } while (left != 0);
    }
    return p;
}

void *drawPacket_allocateData(s32 size)
{
    void *graphics = i3dRender;
    s32 data = I3dRender_beginData(graphics);
    I3dRender_endData(graphics, data + (size + 15) / 16 * 16);
    return (void *)data;
}
