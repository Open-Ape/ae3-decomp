#include "game/entity/PieceEntity.h"

/* Layouts inferred from the array constructor and the two Y components. */
typedef simd::Octaword Name;
extern "C" void func_00441F40(PiecePart *);
inline PiecePart::PiecePart() { func_00441F40(this); }
struct Config {
    u32 pad, count;
    s32 unused;
    f32 scale;
    u8 pad10[16];
    s128 axis;
    u8 pad30[16];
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
extern char D_006E4850[], D_006E4858[], PieceEntity_vtable[];
extern const Name D_006E4830;
Name Octaword_fromText(const char *);
s32 Entity_construct_base(PieceEntity *, const char *, s32, Name *, s32);
void *func_00281870();
s32 func_0028197C(void *, Name *);
void func_004E7EB0(PieceEntity *, Config *, s128, s128);

void PieceEntity_construct(PieceEntity *self, Config *cfg, s128 x, s128 z)
{
    {
        Name name = Octaword_fromText(D_006E4850);
        Entity_construct_base(self, D_006E4858, sizeof(PieceEntity), &name, 1);
    }
    PiecePart **p = &self->parts;
    u32 count = cfg->count;
    *(void **)self = PieceEntity_vtable;
    self->count = count;
    /* matching device: -fno-exceptions omits the array construction cleanup path. */
    *p = new PiecePart[count];
    Name name = D_006E4830;
    s32 id = func_0028197C(func_00281870(), &name);
    s128 pos = cfg->pos;
    self->group = id;
    *(s128 *)&self->start = pos;
    f32 py = y(pos);
    f32 dy = y(cfg->axis);
    self->height = py + dy * cfg->scale * 0.3f;
    func_004E7EB0(self, cfg, x, z);
}
}
