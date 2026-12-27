#include "common.h"

/* matching device: -O2 -G0 -fno-strict-aliasing preserves the packet and list access order. */

/* Resource layout inferred from the four-entry batches and matrix uploads. */
typedef struct { s128 row[4]; } Matrix;
typedef struct { Matrix matrix; u8 slot, kind; } Item;
typedef struct { Item *item; u32 pad[3]; } Entry;
typedef struct { u8 pad[0x34]; u32 count; Entry *entries; } List;
typedef struct { u32 pad[2]; List *list; } Surface;
typedef struct { u8 pad[0xE0]; Matrix transform; } Camera;
extern Matrix D_007214E0;
extern void vu0_multiplyMatrices(Matrix *out, Matrix *a, Matrix *b);

/* matching device: the matrix copy uses the four argument registers as a group. */
static inline u32 *copyMatrix(u32 *dst, const Matrix *src)
{
    u32 *out = dst;
    /* matching device: advance the cursor before the first load. */
    __asm__ volatile("" : : "r"(out) : "memory");
    register s128 row0 asm("a0") = src->row[0];
    register s128 row1 asm("a1") = src->row[1];
    register s128 row2 asm("a2") = src->row[2];
    /* matching device: keep the first three rows live until the final load. */
    __asm__ volatile("" : "+r"(row0), "+r"(row1), "+r"(row2));
    register s128 row3 asm("a3") = src->row[3];
    ((Matrix *)out)->row[0] = row0;
    ((Matrix *)out)->row[1] = row1;
    ((Matrix *)out)->row[2] = row2;
    ((Matrix *)out)->row[3] = row3;
    /* matching device: measure the packet from the cursor after the copy. */
    __asm__ volatile("" : "+r"(out));
    return out;
}

/* matching device: each call keeps its own link register and uses s1 for the cursor. */
#define UPLOAD(p, matrix, code, reg) do { \
    u32 *start = p; \
    register u32 *cur asm("s1") = p; \
    cur += 4; \
    cur = copyMatrix(cur, matrix); \
    cur += 16; \
    p = cur; \
    ((u64 *)start)[0] = (((u64)(((u32)p - (u32)start) >> 4) + 0x3ED) << 32) | 0x190; \
    register u64 link asm(reg) = 0x3EE; \
    ((u64 *)start)[1] = link; \
    /* matching device: reload the end code after writing the 64-bit link. */ \
    __asm__("" : "+r"(link)); \
    u32 tag = code; \
    /* matching device: store both trailer words together with the end code in t5. */ \
    register u32 end asm("t5") = 0x3EE; \
    __asm__ volatile("sw %1,0(%0)\n\tsw %2,4(%0)" : : "r"(cur), "r"(tag), "r"(end) : "memory"); \
    p += 4; \
} while (0)

u32 *I3dMaterialPackets_addTextureMatrices(u32 *packet, Surface *surface, Camera *camera, u8 *active)
{
    /* matching device: keep the empty return in v0 and the list owner in s5. */
    register u32 *cursor asm("v0") = packet;
    register Surface *owner asm("s5") = surface;
    u32 count = (surface->list->count << 8) >> 8;
    u32 used = 0;
    if (count) {
        u32 *p = packet;
        u32 *base = p;
        /* matching device: reserve s2 for the index across uploads. */
        register u32 i asm("s2") = 0;
        Matrix *src = &camera->transform;
        u32 flags = 0x0C008000;

        p[2] = 0x01000101;
        p += 3;
        do {
            u32 end = i + 4;
            u32 *unpack = p++;
            if (end > count)
                end = count;
            do {
                u32 off = i << 4;
                Entry *entries = owner->list->entries;
                Item *item = ((Entry *)((u8 *)entries + off))->item;
                u32 kind = item->kind;
                u32 slot = item->slot;
                if (!kind || !slot)
                    continue;
                used = 1;
                switch (kind) {
                case 1: {
                    Matrix result, view;
                    s128 v0 = camera->transform.row[0];
                    s128 v1 = src->row[1];
                    /* matching device: stage three rows, releasing t5 first. */
                    register s128 v2 asm("t5") = src->row[2];
                    __asm__("" : "+r"(v0), "+r"(v1), "+r"(v2));
                    view.row[2] = v2;
                    view.row[0] = v0;
                    /* matching device: reuse t5 to store the VU constant (0, 0, 0, 1). */
                    register s128 *identity asm("t5") = &view.row[3];
                    view.row[1] = v1;
                    __asm__ volatile("sqc2 $vf0,0(%0)" : : "r"(identity) : "memory");
                    vu0_multiplyMatrices(&result, &D_007214E0, &view);
                    switch (slot) {
                    case 1: UPLOAD(p, &result, 0x320, "t7"); break;
                    case 2: UPLOAD(p, &result, 0x398, "t4"); break;
                    }
                    break;
                }
                case 2:
                    *p = 0x34D;
                    p += 4;
                    *(s128 *)p = item->matrix.row[0];
                    p += 4;
                    *(s128 *)p = item->matrix.row[1];
                    p += 4;
                    break;
                case 3:
                    switch (slot) {
                    case 1: UPLOAD(p, &item->matrix, 0x321, "t5"); break;
                    case 2: UPLOAD(p, &item->matrix, 0x39B, "t7"); break;
                    }
                    break;
                case 4:
                    switch (slot) {
                    case 1: UPLOAD(p, &item->matrix, 0x320, "t4"); break;
                    case 2: UPLOAD(p, &item->matrix, 0x398, "t5"); break;
                    }
                    break;
                }
            } while (++i < end);
            *p = 0;
            p += 4;
            u32 header = 0x60000000 | ((((u32)p - (u32)unpack - 4) >> 4) << 16);
            *unpack = header | flags;
            *p++ = 0x14000001;
            /* matching device: emit two zero words from separate registers. */
            __asm__ volatile("sw %1,0(%0)\n\tsw %2,4(%0)" : : "r"(p), "r"(0), "r"(0) : "memory");
            p += 2;
        } while (i < count);
        /* matching device: keep the DMA base live until the last batch. */
        __asm__("" : "+r"(base));
        *p++ = 0;
        u64 qwc = ((u32)p - (u32)base - 16) >> 4;
        *(u64 *)base = qwc | 0x10000000ULL;
        packet = p;
        /* matching device: reload the returned cursor from its stack slot. */
        __asm__("" : "+m"(packet));
        cursor = packet;
    }
    *active = used;
    return cursor;
}
