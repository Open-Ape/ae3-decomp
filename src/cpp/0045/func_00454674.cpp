#include "common.h"
#include "m2c_ee_packed.h"

/* Fields inferred from the three track constructors and the model calls. */
struct Name { s128 a, b; };
struct Track { u8 storage[0x80]; };
struct Entry { void *ops; f32 x, y, z, w; };
struct Actor_00454674 {
    void *ops;
    u8 pad04[0x68];
    f32 value;
    u8 pad70[9];
    bool active, visible;
    u8 pad7B[0x1D];
    s32 count;
    Entry *entries[17];
    void *model;
    u8 padE4[12];
    s128 position, direction, scale;
    u8 pad120[4];
    u8 control[0x40];
    f32 speed, rate;
    u8 pad16C[4];
    Track tracks[3];
    Entry entry;
};
extern "C" {
void *_Znwj(u32);
void func_0035AB88(Name *, const char *);
void func_00103AB0(void *, Name *, s128, s32);
void func_0010A7A4(void *);
void func_0010D530(Track *);
void func_0010D6D4(Track *, void *, const char *, s32);
void func_0010E4CC(void *, void *, const Name *, void *, s32);
void func_00275DD8(void *, Name *);
void func_00275E64(void *, Name *);
void *func_0010F894(void *);
void func_0010A7FC(void *, void *, const char *, void *, s32);
void func_001043E8(void *, s32, s32);
extern char D_006BAE00[], D_006BAE08[], D_006BAE18[], D_006BAE28[], D_006BAE40[];
extern char D_006A3F20[], D_006A3390[], D_00630398[], D_006BAD40[], D_006A3ED0[];
}

extern "C" void func_00454674(Actor_00454674 *self, s128 position, f32 value)
{
    Name name;
    f32 zero = 0.0f;
    Track *second = &self->tracks[1];
    s128 pair = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: keep the zero pair live across the name call. */
    asm("" : "+r"(pair));
    void *control = self->control;
    func_0035AB88(&name, D_006BAE00);
    /* matching device: reuse s1 for the first track after passing the origin. */
    register s128 origin asm("s1") = m2c_ee_ppacw_bits(pair, pair);
    /* matching device: finish forming the packed origin in s1. */
    asm("" : "+r"(origin));
    Track *first = &self->tracks[0];
    func_00103AB0(self, &name, origin, 6);
    Track *third = &self->tracks[2];
    self->ops = D_006A3F20;
    func_0010A7A4(control);
    func_0010D530(first);
    func_0010D530(second);
    func_0010D530(third);
    s32 n = self->count;
    /* matching device: add the scaled index before the entries offset. */
    u8 *slot = (u8 *)self + n * sizeof(Entry *);
    *(Entry **)(slot + 0x9C) = &self->entry;
    self->count = n + 1;
    self->entry.x = zero;
    self->entry.y = zero;
    self->entry.z = zero;
    self->entry.w = zero;
    self->entry.ops = D_006A3390;
    self->speed = 6.0f;
    self->rate = 0.05f;
    func_0010D6D4(first, self, D_006BAE08, 0);
    func_0010D6D4(second, self, D_006BAE28, 0);
    func_0010D6D4(third, self, D_006BAE40, 0);
    void *model = _Znwj(0x1F0);
    func_0035AB88(&name, D_006BAE18);
    func_0010E4CC(model, self, &name, D_00630398, 5);
    self->model = model;
    func_0035AB88(&name, D_006BAE18);
    func_00275DD8(self->model, &name);
    func_0035AB88(&name, D_006BAE18);
    func_00275E64(self->model, &name);
    self->position = position;
    self->direction = m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, 1.0f), pair);
    self->active = true;
    self->visible = true;
    func_0010A7FC(control, func_0010F894(self->model), D_006BAD40, D_006A3ED0, 4);
    func_001043E8(self, 1, 1);
    self->entry.y = zero;
    self->value = value;
    self->entry.x = -10.0f;
}
