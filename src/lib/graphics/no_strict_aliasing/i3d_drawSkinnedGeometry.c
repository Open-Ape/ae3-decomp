#include "common.h"

/* matching device: -fno-strict-aliasing preserves the entry load and mode spill order. */
/* Layout inferred from the 16-byte entries and the matrix uploads. */
typedef struct { u128 row[4]; } Matrix;
typedef struct { u128 row[3]; } Basis;
typedef struct { u16 *index; u8 pad; u8 flags; } Data;
typedef struct Range Range;
typedef struct { Data *data; u32 field4; Range *range; u32 fieldC; } Entry;
struct Range { u32 id, count; Entry *base; };
typedef struct {
    u8 pad[0x814];
    void *buffer;
    u8 pad818[0x1C];
    void *camera;
} Context;
typedef struct {
    Matrix matrices[2];
    u8 pad[16];
    u32 address;
    Matrix *transform;
    Matrix *local;
    u32 field9C;
    u16 **indices;
    Data *data;
} State;
typedef struct {
    u32 header[4];
    Matrix transform, inverse;
    Basis basis;
    Matrix normal;
    u32 end[4];
} Upload;

u32 I3dRender_getWritePointer(void *);
s32 I3dRender_setWritePointer(void *, u32);
Upload *dmaPacket_addTag(void *, s32, s32, s64, u32, s64);
void i3d_copyFromScratchpad(u32, void *, s32);
void i3d_queueSkinnedMeshes(Context *, Entry *, Entry *, s32, u8, State *);
void i3d_queueSingleBoneMeshes(Context *, Entry *, Entry *, s32, u8, State *);
s32 I3dPreparedCamera_testBoneBoxes(void *, u16 **, Data *, Matrix *, Matrix *);
void vu0_copyMatrix(void *, void *);
void vu0_normalizeVector(void *, void *);
void vu0_invertAffineMatrix(void *, void *);
void vu0_transposeMatrix(void *, void *);

/* matching device: VU0 microprogram call with interlocked result transfer */
static inline void compose(Matrix *out, const Matrix *parent, const Matrix *local)
{
    __asm__ volatile(
        "lqc2 $vf4,0(%1)\n\tpref 0,0(%2)\n\t"
        "lqc2 $vf5,16(%1)\n\tlqc2 $vf6,32(%1)\n\tlqc2 $vf7,48(%1)\n\t"
        "lqc2 $vf8,0(%2)\n\tlqc2 $vf9,16(%2)\n\t"
        "lqc2 $vf10,32(%2)\n\tlqc2 $vf11,48(%2)\n\t"
        "vcallms 0\n\tpref 0,0(%0)\n\tqmfc2.i $2,$vf3\n\t"
        "sqc2 $vf8,0(%0)\n\tsqc2 $vf9,16(%0)\n\t"
        "sqc2 $vf10,32(%0)\n\tsqc2 $vf11,48(%0)"
        : : "r"(out), "r"(parent), "r"(local) : "$2", "memory");
}

/* matching device: wait for the DMA condition on COP0. */
static inline void wait_dma(void)
{
    __asm__ volatile(".set push\n\t.set noreorder\n1:\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tbc0f 1b\n\tnop\n\t.set pop"
                     : : : "memory");
}

static inline Entry *range_end(Range *r)
{
    return (Entry *)((u8 *)r->base + ((r->count << 8) >> 4));
}

/* matching device: inline the two uploads to specialize the matrix source. */
static inline __attribute__((always_inline)) void upload(Context *ctx, State *state, s32 composed, Matrix *normalized)
{
    u32 start = (I3dRender_getWritePointer(ctx->buffer) + 15) & ~15;
    u32 address = (start << 4) >> 4;
    Matrix *m = composed ? &state->matrices[1] : state->transform;
    s32 count;
    Upload *p;
    state->address = address;
    wait_dma();
    p = dmaPacket_addTag((void *)0x70000000, 17, 0x60, 0, 0x01000101, 0x6C108000);
    p->header[0] = 0x190;
    p->header[1] = 0x3E1;
    p->header[2] = 0x3D2;
    vu0_normalizeVector(&normalized->row[0], &m->row[0]);
    vu0_normalizeVector(&normalized->row[1], &m->row[1]);
    vu0_normalizeVector(&normalized->row[2], &m->row[2]);
    vu0_copyMatrix(&p->transform, m);
    vu0_invertAffineMatrix(&p->inverse, m);
    {
        Basis *dst = &p->basis;
        u128 a = normalized->row[0], b = normalized->row[1], c = normalized->row[2];
        dst->row[0] = a;
        dst->row[1] = b;
        dst->row[2] = c;
    }
    vu0_transposeMatrix(&p->normal, normalized);
    p->end[0] = 0x14000008;
    p->end[1] = 0;
    p->end[2] = 0;
    p->end[3] = 0;
    count = (s32)((u32)(p + 1) - 0x70000000) >> 4;
    i3d_copyFromScratchpad(address, (void *)0x70000000, count);
    p = (Upload *)(start + count * 16);
    I3dRender_setWritePointer(ctx->buffer, (u32)p);
}

s32 i3d_drawSkinnedGeometry(Context *ctx, Entry *group, s32 mode, State *state)
{
    Matrix work[2];
    Entry *it, *end;
    state->data = group->data;
    if (mode == 2) {
        mode = I3dPreparedCamera_testBoneBoxes(ctx->camera, state->indices, state->data, state->transform, state->local);
        if (!mode) return 0;
    }
    it = group->range->base;
    end = range_end(group->range);
    do {
        Data *data = it->data;
        u8 flags = data->flags;
        if (flags & 8) {
            Matrix *m = &state->matrices[1];
            compose(m, state->transform, state->local + (*state->indices)[*data->index]);
            upload(ctx, state, 1, &work[0]);
            i3d_queueSingleBoneMeshes(ctx, it->range->base, range_end(it->range), mode, flags, state);
        } else {
            upload(ctx, state, 0, &work[1]);
            i3d_queueSkinnedMeshes(ctx, it->range->base, range_end(it->range), mode, flags, state);
        }
    } while (++it != end);
    return mode;
}
