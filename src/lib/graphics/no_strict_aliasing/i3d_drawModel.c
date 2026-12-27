#include "common.h"

/* matching device: -fno-strict-aliasing preserves the state stores and the count reloads. */

/* Layout inferred from the 16-byte entries and the draw calls. */
typedef struct { u128 row[4]; } Matrix;
typedef struct Node Node;
struct Node { void *data; u32 count; Node *child; u32 fieldC; };
typedef struct {
    u8 pad[0x834];
    void *camera;
} Context;
typedef struct { u16 *index; s16 material; u8 pad6[2]; u8 visible; } Shape;
typedef struct { u8 pad[0x14]; Matrix *local; } Pose;
typedef struct { u8 pad[0x25]; u8 enabled; } Switch;
typedef struct {
    Matrix matrices[2];
    u128 source;
    u32 address;
    Matrix *transform;
    Matrix *local;
    Node *root;
    Shape *shape;
    void *data;
    Switch *toggle;
    void *param;
    u8 padB0[0x1A0];
} State;

s32 i3d_drawRigidGeometry(Context *, Node *, s32, State *);
s32 i3d_drawSkinnedGeometry(Context *, Node *, s32, State *);
void i3d_findBlendWeights(Node *, void *, State *);
s32 I3dPreparedCamera_testBox(void *, void *);
void vu0_multiplyMatrices(void *, void *, void *);
s32 sceDmaSync(void *, s32, s32);

static inline s32 range_count(Node *range)
{
    return (range->count << 8) >> 8;
}

static inline s32 status(s32 drawn)
{
    if (drawn)
        return 0;
    return 13;
}

/* Draw every visible shape of an object. Returns 0, or 13 when nothing was drawn. */
s32 i3d_drawModel(Context *ctx, Node *object, Matrix *local, Matrix *transform, void *param)
{
    State state;
    Matrix work;
    u128 unused[5]; /* matching device: the original frame has 80 more bytes. */
    Node *root = &object[1];
    Pose *pose = root->data;
    void *camera = ctx->camera;
    s32 mode = 2;
    s32 drawn;
    Node *range;
    u32 count;

    if (!local) {
        vu0_multiplyMatrices(&work, transform, root->child[4].data);
        mode = I3dPreparedCamera_testBox(camera, &work);
        if (!mode)
            return 13;
    }
    drawn = 0;
    if (!local)
        local = pose->local;
    state.transform = transform;
    state.local = local;
    state.root = root;
    state.param = param;
    range = &root->child[3];
    count = range_count(range);
    if (count) {
        Node *it = range->child;
        Node *end = it + count;
        s32 index = 0;
        /* matching device: the goto loop keeps the matrix index unreduced. */
    next:
        {
            Switch *toggle = it->child->data;
            /* matching device: the branch weight allocates the context before the loop end. */
            if (!toggle || __builtin_expect(toggle->enabled, 1)) {
                Node *shapes;
                state.toggle = toggle;
                shapes = &it->child[1];
                count = range_count(shapes);
                if (count) {
                    Node *s = shapes->child;
                    Node *last = s + count;
                    vu0_multiplyMatrices(&state, transform, local + index);
                    while (1) {
                        Shape *shape = s->data;
                        if (shape->visible) {
                            Node *material = &root->child[2].child[shape->material];
                            state.shape = shape;
                            i3d_findBlendWeights(s, param, &state);
                            if (material->child[1].data) {
                                if (i3d_drawRigidGeometry(ctx, &material->child[1], mode, &state))
                                    drawn = 1;
                            }
                            if (material->child[0].data) {
                                if (i3d_drawSkinnedGeometry(ctx, &material->child[0], mode, &state))
                                    drawn = 1;
                            }
                        }
                        if (++s == last)
                            break;
                    }
                }
            }
            index++;
            if (++it != end)
                goto next;
        }
    }
    sceDmaSync((void *)0x1000D000, 0, 0);
    return status(drawn);
}
