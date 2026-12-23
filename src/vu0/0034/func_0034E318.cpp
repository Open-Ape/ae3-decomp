#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Attachment {
    s32 duration, frame;
    s128 *position;
};
struct Group {
    u8 pad[4];
    void **items;
    u8 pad8[0x10];
    s32 type, index;
};
struct Body {
    u8 pad[0x40C];
    Group *group;
    u8 pad410[0x7C];
    s32 flags;
    u8 pad490[0x3B0];
    s32 mode;
    u8 pad844[0x74];
    s32 state;
};
struct State { void *handler, *arg; };
struct Action {
    void (**vtable)(Action *);
    u8 pad4[0x1C];
    Body *body;
    u8 pad24[12];
    s128 position;
    u8 pad40[0x74];
    f32 start, end;
    s32 frame;
    const char *effect;
    u8 padC4[0x1C];
    f32 current, limit;
    u8 padE8[0x58];
    State state;
    u8 pad148[4];
    void *param;
    u8 pad150[0x30];
    s32 result;
};
struct Flag { u8 pad[0x34]; void *value; };
struct Item { u8 pad[0x148]; Flag *flag; };
struct Owner { u8 pad[8]; Item *item; };
struct Effect { u8 pad[4]; s32 delay; };

}

extern "C" {
extern u32 D_00698E48;
extern const Name D_00712D60, D_00712D80, D_00712DA0;
extern const State D_00712D08;
extern const char D_00712800[];
void *func_00165494(void *, s128 *, s128, s128, s128);
void *func_001652F0(u16 *);
void *func_00165518(void *, s128 *, s128, s128);
void *func_0016533C(u16 *);
void func_0034CF90(Action *);
void func_0034CF08(Action *, u8);
void func_0034C02C(Group *, s32, void *);
void func_0034DD10(Action *);
void func_0034D9D4(Action *);
s32 func_00352868(void *);
s32 getPlayer();
Owner *func_00344D90(Body *);
f32 func_0036F548(void *, f32, f32);
s32 func_0034ABE0();
void Octaword_fromText(Name *, const char *);
void func_00362178(Name *);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00351218(Action *);

static inline void attach(Handle &handle, s128 *position)
{
    ((u8 *)func_001652F0(&handle.id))[1] = 1;
    Attachment *a = (Attachment *)func_0016533C(&handle.id);
    a->duration = -1;
    a->frame = 0;
    ((Attachment *)func_0016533C(&handle.id))->position = position;
}

s32 func_0034E318(Action *self)
{
    /* matching device: vf0 supplies zero and the unit W lane. */
    register Vec unit asm("vf0");
    Handle handle;
    Name first, name;
    Body *body = self->body;
    func_0034CF90(self);
    Group *group = body->group;
    body->mode = 31;
    if (group->type == 19)
        func_0034CF08(self, 1);
    body->flags = 0xD3F8;
    func_0034C02C(group, 0, self->param);
    func_0034DD10(self);
    func_0034D9D4(self);
    s32 id = func_00352868(group->items[group->index]);
    if (id != getPlayer()) {
        func_00344D90(body)->item->flag->value = 0;
        body->state = 1;
        f32 limit = func_0036F548(&D_00698E48, 0.2f, 0.5f);
        self->limit = limit;
        /* matching device: min.s as asm. Its link from the load costs 0 cycles, so it issues ahead of the
           limit store, which otherwise fills the load delay slot (the minsf3 pattern waits 2 cycles). */
        f32 current;
        asm("min.s %0,%1,%2" : "=f"(current) : "f"(self->current), "f"(limit));
        self->current = current;
    }
    self->vtable[9](self);
    if (func_0034ABE0()) {
        self->frame = 0;
        self->end = self->start = 1.2f;
    }
    if (self->effect) {
        f32 scale = func_0036F548(&D_00698E48, 1.5f, 2.2f);
        /* matching device: retain the zero lane across the name and height calls. */
        f32 zero = 0.0f;
        asm("" : "+r"(zero));
        Vec up;
        up = __builtin_mips5900_vsub(13, unit, unit, up);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        s128 dir = (s128)up;
        Octaword_fromText(&first, self->effect);
        s128 pos = self->position;
        f32 height = func_0036F548(&D_00698E48, -10.0f, 2.0f);
        s128 xy = m2c_ee_ppacw_bits(height, zero);
        s128 zw = m2c_ee_ppacw_bits(zero, zero);
        Vec offset = (Vec)m2c_ee_ppacw(zw, xy);
        Vec point = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
        s128 low = m2c_ee_ppacw_bits(scale, scale);
        s128 high = m2c_ee_ppacw_bits(zero, scale);
        s128 size = m2c_ee_ppacw(high, low);
        func_00165494(&handle, &first.lo, (s128)point, size, dir);
        attach(handle, &self->position);
    }
    s32 result = self->result;
    if (result == 2) {
        name = D_00712D60;
        func_00362178(&name);
        name = D_00712D80;
        func_00362178(&name);
        name = D_00712DA0;
        func_00362178(&name);
        func_0020C0F8(-0.4f, 4.0f, 2.0f, 0.0f);
        Octaword_fromText(&name, D_00712800);
        s128 size = m2c_ee_vec4_bits(1.5f, 1.5f, 1.5f, 0);
        func_00165518(&handle, &name.lo, self->position, size);
        attach(handle, &self->position);
        ((Effect *)func_001652F0(&handle.id))->delay = result;
    }
    __builtin_memcpy(&self->state, &D_00712D08, sizeof(State));
    return func_00351218(self);
}
}
