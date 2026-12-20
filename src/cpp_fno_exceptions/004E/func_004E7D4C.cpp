#include "common.h"

/* Layouts inferred from the array constructor and the two Y components. */
struct Name { s128 lo, hi; };
struct Part;
extern "C" void func_00441F40(Part *);
struct Part {
    u8 data[0x80];
    Part() { func_00441F40(this); }
};
struct Config {
    u32 pad, count;
    s32 unused;
    f32 scale;
    u8 pad10[16];
    s128 axis;
    u8 pad30[16];
    s128 pos;
};
struct Object {
    void *vtable;
    u8 pad[0x54];
    u32 count;
    Part *parts;
    s32 id;
    f32 height;
    u8 pad68[8];
    s128 pos;
};
typedef int v4si __attribute__((vector_size(16)));

/* matching device: rotate Y into the low lane and copy its bits to the FPU. */
static inline f32 y(s128 v)
{
    s128 rot = (s128)__builtin_mips5900_prot3w((v4si)v);
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(rot));
    return result;
}

extern "C" {
extern char D_006E4850[], D_006E4858[], D_006AE3D8[];
extern const Name D_006E4830;
Name func_0035AB88(const char *);
s32 func_0020AE70(Object *, const char *, s32, Name *, s32);
void *func_00281870();
s32 func_0028197C(void *, Name *);
void func_004E7EB0(Object *, Config *, s128, s128);

void func_004E7D4C(Object *self, Config *cfg, s128 x, s128 z)
{
    {
        Name name = func_0035AB88(D_006E4850);
        func_0020AE70(self, D_006E4858, 0x80, &name, 1);
    }
    Part **p = &self->parts;
    u32 count = cfg->count;
    self->vtable = D_006AE3D8;
    self->count = count;
    /* matching device: -fno-exceptions omits the array construction cleanup path. */
    *p = new Part[count];
    Name name = D_006E4830;
    s32 id = func_0028197C(func_00281870(), &name);
    s128 pos = cfg->pos;
    self->id = id;
    self->pos = pos;
    f32 py = y(pos);
    f32 dy = y(cfg->axis);
    self->height = py + dy * cfg->scale * 0.3f;
    func_004E7EB0(self, cfg, x, z);
}
}
