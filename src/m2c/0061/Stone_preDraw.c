#include "m2c_ee_packed.h"

/* Inferred from the iterator ranges and the duration and sample callbacks. */
typedef struct Path Path;
struct Path {
    f32 (**vt)(Path *);
};
typedef struct {
    u8 pad[0x30];
    u128 position;
    u8 pad40[0x110];
    void **begin, **end, **cap;
    void **first, **last, **limit;
    u8 pad168[4];
    u8 current;
    u8 pad16D[0xF];
    u8 initial;
    Path **path;
    void **node;
    u8 pad188[0x38];
    u8 active;
    u8 pad1C1[0x1BF];
    u8 flag;
} Stone;
typedef struct { s128 v[7]; } Sample;

extern const char D_0071CAB8[];
/* The iterator and empty functor each occupy one argument register. */
s32 EntityModels_preDraw(void **, void **, s32);
s32 TrackList_preDraw(void **, void **, s32);
u128 EntityModel_getPosition(void **);
void EntityTransform_construct(void *);
s128 *Stone_samplePath(s128 *, Stone *, f32);
void drawDebugLine(s128, s128, s128);
void drawDebugTextAt(s128, const char *, ...);

void Stone_preDraw(Stone *self)
{
    Sample start, end, tmp;
    void **last = self->end;
    u8 value = self->initial;
    self->current = value;
    void **first = self->begin;
    self->flag = 0;
    EntityModels_preDraw(first, last, 0);
    TrackList_preDraw(self->first, self->last, 0);
    self->position = EntityModel_getPosition(self->node);
    EntityTransform_construct(&start);
    EntityTransform_construct(&end);
    Stone_samplePath(tmp.v, self, 0.0f);
    Path *path = *self->path;
    start = tmp;
    Stone_samplePath(tmp.v, self, path->vt[6](path));
    /* matching device: pack the debug color from two pairs of words. */
    s128 color = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    end = tmp;
    drawDebugLine(start.v[0], end.v[0], color);
    drawDebugTextAt(start.v[0], D_0071CAB8, 0.0);
    Path *again = *self->path;
    drawDebugTextAt(end.v[0], D_0071CAB8, again->vt[6](again));
    self->active = 0;
}
