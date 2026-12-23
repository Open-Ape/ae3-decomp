// Ribbon: builds the drawing packets for a strip of up to count points, in batches of 80 and draws of 20.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Vec4 {
    v4si q;
    Vec4() {}
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        /* matching device: ppacw through asm for the two pairs, which fixes the packing order. */
        v4si a, b;
        asm("ppacw %0,%1,%2" : "=r"(a) : "r"(z), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(b) : "r"(w), "r"(y));
        q = __builtin_mips5900_ppacw(b, a);
    }
};

union Quad { u32 w[4]; f32 f[4]; } __attribute__((aligned(16)));
struct Matrix { Quad rows[4]; };
struct Indices { u8 data[0x30]; };
struct Block { u32 data[16]; };

/* Two 32-bit words packed into one doubleword. */
static inline u64 Pair(s32 lo, s32 hi) { return ((s64)hi << 32) | (s64)lo; }
static inline u64 High(s32 hi) { return (s64)hi << 32; }

/* DMA tag: kind of tag, number of quadwords, address. */
static inline u64 Tag(s32 id, u64 qwc, s32 addr)
{
    u64 v = (s64)addr << 32;
    v |= (s64)id;
    v |= qwc;
    return v;
}

/* DMA tag that carries on at another address. */
static inline void LinkTag(u64 *tag, s32 addr)
{
    tag[1] = 0;
    tag[0] = ((s64)addr << 32) | (s64)0x20000000;
}

extern "C" {
extern const u64 D_006EB5E0, D_006EB5E8;
extern const Indices D_006EB600[5];
extern const Block D_006EB6F0[2];
void func_003BD2F0(void *, const void *);

u8 *func_00254638(u8 *p, const Matrix *transform, u32 count, u128 *colors, u128 row, u128 *points, Matrix *matrix,
                  f32 scale)
{
    ((u64 *)p)[0] = 0x1000000B;
    ((u64 *)p)[1] = Pair(0x1000101, 0x10000000);
    p += 0x10;
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0x6C098000;
    ((u32 *)p)[4] = 0x190;
    ((u32 *)p)[5] = 0x3F7;
    ((u32 *)p)[6] = 0x3F4;
    u64 *tagw = (u64 *)(p + 0x20);
    *tagw = colors ? D_006EB5E0 : D_006EB5E8;
    ((u64 *)p)[5] = 0x512A;
    Vec4 *tint = (Vec4 *)(p + 0x30);
    *tint = colors ? Vec4(128.0f, 128.0f, 128.0f, 128.0f) : Vec4(255.0f, 255.0f, 255.0f, 128.0f);
    ((f32 *)p)[16] = ((f32 *)p)[17] = ((f32 *)p)[18] = ((f32 *)p)[19] = 1.0f;
    ((u32 *)p)[20] = 0x190;
    ((u32 *)p)[21] = 0x3D6;
    ((u32 *)p)[22] = 0x3D2;
    ((u32 *)p)[23] = 0;
    func_003BD2F0(p + 0x60, transform);
    ((u32 *)p)[40] = 0x60018009;
    ((u32 *)p)[41] = 0;
    ((u32 *)p)[42] = 0x14000001;
    ((u32 *)p)[43] = 0;
    p += 0xB0;
    ((u64 *)p)[0] = 0x10000003;
    ((u64 *)p)[1] = Pair(0x1005000, 0x30000000);
    p += 0x10;
    *(u128 *)p = row;
    ((u32 *)p)[4] = 0x20000000;
    ((u32 *)p)[5] = 0x55555555;
    ((u32 *)p)[6] = 0x7C50003C;
    ((u32 *)p)[7] = 0x7C500121;
    ((u32 *)p)[8] = 0x1000101;
    ((u32 *)p)[9] = 0;
    ((u32 *)p)[10] = 0;
    ((u32 *)p)[11] = 0;
    p += 0x30;
    for (;;) {
        s32 n = count > 80 ? 80 : count;
        ((u64 *)p)[0] = Tag(0x10000000, (u16)(n + 4), 0);
        ((u64 *)p)[1] = Pair(0x10000000, (n << 16) | 0x6C0001DC);
        p += 0x10;
        for (s32 i = 0; i < n; i++)
            ((u128 *)p)[i] = *(u128 *)((u8 *)points + (i << 4));
        p += n * 16;
        ((u32 *)p)[0] = 0;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x6C028000;
        ((u32 *)p)[4] = 0x190;
        ((u32 *)p)[5] = 0x3F4;
        ((u32 *)p)[6] = 0x3F3;
        ((u32 *)p)[8] = 0;
        ((u32 *)p)[9] = 0x8000;
        ((u32 *)p)[10] = 0;
        ((u32 *)p)[11] = n;
        ((u32 *)p)[12] = 0x60028002;
        ((u32 *)p)[13] = 0x15;
        ((u32 *)p)[14] = 0;
        ((u32 *)p)[15] = 0x14000001;
        p += 0x40;
        u64 *tag = (u64 *)p;
        p += 0x10;
        u128 *copy;
        if (colors) {
            s32 i = n - 1;
            do {
                ((u128 *)p)[i] = *(u128 *)((u8 *)colors + (i << 4));
                i--;
                /* matching device: the prefetch has no C form. */
                asm("pref 0,0(%0)" : : "r"(&colors[i - 4]));
            } while (i >= 0);
            copy = (u128 *)p;
            p += n * 16;
        } else {
            copy = 0;
        }
        LinkTag(tag, (s32)p);
        s32 i = 0;
        do {
            s32 m = n - i;
            s32 overlap = 0;
            if (m > 20) {
                m = 20;
                overlap = 2;
            }
            if (colors) {
                ((u64 *)p)[1] = High((m << 16) | 0x6C008028);
                ((u64 *)p)[0] = Tag(0x30000000, (u16)m, (s32)(copy + i));
                p += 0x10;
            }
            s32 q = (m + 7) / 8;
            ((u64 *)p)[1] = High((q << 19) | 0x66008050);
            ((u64 *)p)[0] = Tag(0x30000000, (u16)q, (s32)&D_006EB600[i / 18]);
            p += 0x10;
            ((u64 *)p)[0] = 0x10000005;
            ((u64 *)p)[1] = 0x6C058000ULL << 32;
            p += 0x10;
            ((u32 *)p)[0] = 0x190;
            ((u32 *)p)[1] = 0x3F1;
            ((u32 *)p)[2] = 0x3EE;
            ((u32 *)p)[3] = 0;
            ((Quad *)p)[1] = matrix->rows[2];
            ((Quad *)p)[2] = matrix->rows[3];
            ((f32 *)p)[12] = scale;
            ((u32 *)p)[16] = 0x62C;
            p += 0x50;
            i += m - overlap;
            const Block *base = D_006EB6F0;
            /* matching device: the block pointer is pinned to the register retail uses. */
            register const Block *block asm("$11") = base;
            base++;
            if (colors)
                block = base;
            ((u64 *)p)[0] = Tag(0x30000000, 4, (s32)block);
            ((u64 *)p)[1] = Pair(0x68048005, 0x190);
            p += 0x10;
            ((u64 *)p)[0] = 0x10000000;
            ((u64 *)p)[1] = (0x14000001ULL << 32) | (u32)m;
            p += 0x10;
        } while (i != n);
        n -= 2;
        count -= n;
        if (count < 3)
            break;
        if (colors)
            colors += n;
        points += n;
    }
    return p;
}
}
