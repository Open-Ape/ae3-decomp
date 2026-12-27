#include "common.h"

/* matching device: -fno-strict-aliasing preserves the weight loads and list stores. */
/* Layout inferred from the draw state and the weight lists. */
typedef struct { f32 *weight; u32 count; struct { void *curve; } *child; u32 fieldC; } Target;
typedef struct { void *data; u32 count; void *child; u32 fieldC; } Node;
typedef struct { s32 index; f32 weight; } Weight;
typedef struct { Weight entries[8]; s32 count; } WeightList;
typedef struct { s32 field0; WeightList lists[5]; } Blend;
typedef struct {
    u8 pad[0xF0];
    Blend blend;
} State;
typedef struct { s32 animated; f32 times[5]; } Param;

u32 I3dModelNodePart_getBlendWeightCount(Node *);
Target *I3dModelNodePart_getBlendWeightsBegin(Node *);
Target *I3dModelNodePart_getBlendWeightsEnd(Node *);
f32 I3dAnimatedNumber_getValueAt(Target *, f32);

/* matching device: the inline store recomputes the list address for each entry. */
static inline void put(Blend *blend, u32 channel, s32 count, s32 index, f32 weight)
{
    blend->lists[channel].entries[count].weight = weight;
    blend->lists[channel].entries[count].index = index;
}

void i3d_findBlendWeights(Node *shape, Param *param, State *state)
{
    f32 times[5];
    Target *begin, *end;
    u32 mask;
    u32 channel;
    s32 count, index;
    if (I3dModelNodePart_getBlendWeightCount(shape) == 0)
        return;
    mask = 0;
    begin = I3dModelNodePart_getBlendWeightsBegin(shape);
    end = I3dModelNodePart_getBlendWeightsEnd(shape);
    if (param) {
        f32 a, b, c, d, e;
        e = param->times[4]; a = param->times[0]; b = param->times[1]; c = param->times[2]; d = param->times[3];
        times[0] = a; times[1] = b; times[2] = c; times[3] = d; times[4] = e;
        mask = param->animated;
    }
    for (channel = 0; channel < 5; channel++) {
        count = 0;
        index = 0;
        if (mask & (1 << channel)) {
            f32 time = times[channel];
            Target *it = begin;
            do {
                f32 weight = I3dAnimatedNumber_getValueAt(it, time);
                if (weight != 0.0f) {
                    put(&state->blend, channel, count, index, weight);
                    count++;
                }
                index++;
            } while (++it != end);
        } else {
            Target *it = begin;
            do {
                f32 weight = *it->weight;
                if (weight != 0.0f) {
                    put(&state->blend, channel, count, index, weight);
                    count++;
                }
                index++;
            } while (++it != end);
        }
        state->blend.lists[channel].count = count;
    }
}
