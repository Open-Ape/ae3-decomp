#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* Vector loads and stores identify the two fields in each table entry. */
struct Item {
    u8 pad[0xA0];
    Vec dest;
    u8 gap[0x60];
    Vec origin;
};
struct Owner {
    u8 pad[0x260];
    Item **begin;
    Item **end;
};
extern "C" {
extern void *D_006999F0;
void func_0060DFF0(void *, u32) throw();
s128 func_0044BD3C(f32, f32, f32, f32) throw();
void func_00378190(void *) throw();
}

struct VBindingState {
    u8 pad[0x10];
    Owner *owner;
    virtual void key();
    virtual ~VBindingState() throw();
};

VBindingState::~VBindingState() throw()
{
    if (D_006999F0 == owner)
        D_006999F0 = 0;
    u32 i = 0;
    Owner *p;
    goto test;
visit:
    {
        func_0060DFF0(&p->begin, i);
        Item **base = p->begin;
        u32 off = i * sizeof(*base);
        Item *item = *(Item **)((u8 *)base + off);
        ++i;
        Vec offset = (Vec)func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
        offset = __builtin_mips5900_vmulf(15, offset, 0.2f, offset);
        Vec pos = item->origin;
        item->dest = __builtin_mips5900_vadd(15, pos, offset, pos);
    }
test:
    p = owner;
    if (i < (u32)(p->end - p->begin))
        goto visit;
    func_00378190(this);
}
