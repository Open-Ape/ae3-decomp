#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Point {
    v4si v;
    Point(const Point &o) : v(o.v) {}
};

struct Model {
    u8 pad[0x40];
    Point p40;
    Point p50;
    u8 pad60[0x20];
    Point p80;
};

struct Self {
    u8 pad[4];
    s32 id;
    u8 pad8[0x18];
    Model *model;
    u8 pad24[0x70 - 0x24];
    void *items[2];
    void *item;
    u8 pad7C[0x6D8 - 0x7C];
    s32 index;
    u8 pad6DC[0x6F0 - 0x6DC];
    s32 count;
    u8 pad6F4[0x8E0 - 0x6F4];
    u8 path[1];
};

extern "C" {
s32 Puppet_getShapeCount(Model *);
s32 enemy_MonkeyRider_initialize(void *, s32, s32, s32, Point, Point, Point, s32);
int zak_pow_Machine_dispatch(void *, s32);
}

/* Puts a monkey into the power loader if nobody sits in it and tells the state machine. */
extern "C" void PowerLoader_board(Self *self, void *task, s32 a, s32 b)
{
    /* matching device: keep the path address in s3 through the count test. */
    register u8 *path asm("s3") = self->path;
    s32 n = self->count;
    if (n > 0)
        return;
    __asm__("" : "+r"(path));
    Model *m = self->model;
    enemy_MonkeyRider_initialize(path, self->id, a, b, m->p40, m->p50, m->p80, Puppet_getShapeCount(m));
    self->index = 1;
    self->count++;
    zak_pow_Machine_dispatch(task, 11);
    self->item = self->items[self->index];
}
