#include "common.h"

/* matching device: -fno-strict-aliasing preserves the entry load before the buffer load. */
/* Layout inferred from the 16-byte entries and the matrix uploads. */
typedef struct { u128 row[4]; } Matrix;
typedef struct { u128 row[3]; } Basis;
typedef struct Node Node;
struct Node { void *data; u32 count; Node *child; u32 fieldC; };
typedef struct {
    u8 pad[0x814];
    void *buffer;
    u8 pad818[0x1C];
    void *camera;
} Context;
typedef struct {
    Matrix matrices[2];
    u128 source;
    u32 address;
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
void i3d_queueRigidMeshes(Context *, Node *, Node *, void *, s32, s32, State *);
s32 I3dPreparedCamera_testBox(void *, void *);
void vu0_copyMatrix(void *, void *);
void vu0_normalizeVector(void *, void *);
void vu0_invertAffineMatrix(void *, void *);
void vu0_transposeMatrix(void *, void *);
void vu0_multiplyMatrices(void *, void *, void *);

/* matching device: wait for the DMA condition on COP0. */
static inline void wait_dma(void)
{
    __asm__ volatile(".set push\n\t.set noreorder\n1:\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tbc0f 1b\n\tnop\n\t.set pop"
                     : : : "memory");
}

static inline Node *range_end(Node *r)
{
    return (Node *)((u8 *)r->child + ((r->count << 8) >> 4));
}

/* matching device: inline the upload as in the skinned path. */
static inline __attribute__((always_inline)) void upload(Context *ctx, State *state, Matrix *m)
{
    Matrix normalized;
    u32 start = (I3dRender_getWritePointer(ctx->buffer) + 15) & ~15;
    u32 address = (start << 4) >> 4;
    s32 count;
    Upload *p;
    state->address = address;
    wait_dma();
    p = dmaPacket_addTag((void *)0x70000000, 17, 0x60, 0, 0x01000101, 0x6C108000);
    p->header[0] = 0x190;
    p->header[1] = 0x3E1;
    p->header[2] = 0x3D2;
    vu0_normalizeVector(&normalized.row[0], &m->row[0]);
    vu0_normalizeVector(&normalized.row[1], &m->row[1]);
    vu0_normalizeVector(&normalized.row[2], &m->row[2]);
    vu0_copyMatrix(&p->transform, m);
    vu0_invertAffineMatrix(&p->inverse, m);
    {
        Basis *dst = &p->basis;
        u128 a = normalized.row[0], b = normalized.row[1], c = normalized.row[2];
        dst->row[0] = a;
        dst->row[1] = b;
        dst->row[2] = c;
    }
    vu0_transposeMatrix(&p->normal, &normalized);
    p->end[0] = 0x14000008;
    p->end[1] = 0;
    p->end[2] = 0;
    p->end[3] = 0;
    count = (s32)((u32)(p + 1) - 0x70000000) >> 4;
    i3d_copyFromScratchpad(address, (void *)0x70000000, count);
    p = (Upload *)(start + count * 16);
    I3dRender_setWritePointer(ctx->buffer, (u32)p);
}

/* Upload the matrices of a group, then queue each of its draw ranges. Mode 2 asks for a visibility
   test, and zero means that the group is not visible. */
s32 i3d_drawRigidGeometry(Context *ctx, Node *group, s32 mode, State *state)
{
    Matrix work;
    void *local = NULL;
    Node *it, *end;
    if (mode == 2) {
        local = group->child->data;
        vu0_multiplyMatrices(&work, state, local);
        mode = I3dPreparedCamera_testBox(ctx->camera, &work);
        if (!mode) return 0;
    }
    state->source = *(u128 *)group->data;
    upload(ctx, state, &state->matrices[0]);
    {
        Node *r = &group->child[1];
        it = r->child;
        end = range_end(r);
    }
    do {
        Node *r = it->child;
        i3d_queueRigidMeshes(ctx, r->child, range_end(r), local, mode, *(u8 *)it->data, state);
    } while (++it != end);
    return mode;
}
