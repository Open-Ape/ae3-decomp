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
} Owner;
typedef struct { s128 v[7]; } Sample;

extern const char D_0071CAB8[];
/* The iterator and empty functor each occupy one argument register. */
s32 func_005DFC38(void **, void **, s32);
s32 func_005252B0(void **, void **, s32);
u128 func_0037E7F4(void **);
void func_00379864(void *);
s128 *func_00613718(s128 *, Owner *, f32);
void func_00379150(s128, s128, s128);
void func_0037A598(s128, const char *, ...);

void func_00613084(Owner *self)
{
    Sample start, end, tmp;
    void **last = self->end;
    u8 value = self->initial;
    self->current = value;
    void **first = self->begin;
    self->flag = 0;
    func_005DFC38(first, last, 0);
    func_005252B0(self->first, self->last, 0);
    self->position = func_0037E7F4(self->node);
    func_00379864(&start);
    func_00379864(&end);
    func_00613718(tmp.v, self, 0.0f);
    Path *path = *self->path;
    start = tmp;
    func_00613718(tmp.v, self, path->vt[6](path));
    /* matching device: pack the debug color from two pairs of words. */
    s128 color = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    end = tmp;
    func_00379150(start.v[0], end.v[0], color);
    func_0037A598(start.v[0], D_0071CAB8, 0.0);
    Path *again = *self->path;
    func_0037A598(end.v[0], D_0071CAB8, again->vt[6](again));
    self->active = 0;
}
