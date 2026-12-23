/* matching device: enable VU0 operations with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
/* The timer, entry offsets and endpoint calculations suggest these layouts. */
struct Actor { u8 pad[0x10]; s128 direction; f32 speed; };
struct Target { Actor *(**vt)(Target *, s128); };
struct Entry {
    u8 pad[0xA0];
    Vec position;
    u8 gap[0x60];
    Vec base;
};
struct Owner {
    u8 pad[0x16C];
    f32 depth;
    u8 pad170[0x10];
    Vec start;
    u8 pad190[0x60];
    Vec end;
    u8 pad200[0x60];
    Entry **begin, **finish;
    u8 pad268[0x10];
    f32 spacing;
    u8 pad27C[0x25C];
    s32 index;
    u32 size() const { return finish - begin; }
    Entry **at(u32);
};
struct VBindingState {
    u8 pad[0x14];
    Owner *owner;
    u8 pad18[0x28];
    u32 index;
    u8 pad44[0x2C];
    f32 distance;
    u8 pad74[4];
    s32 count;
    u8 pad7C[8];
    f32 time;
    u8 pad88[8];
    u8 started, heavy;
};
struct Child {
    void *vt;
    u8 pad[0x3C];
    f32 distance, timer;
    u8 active;
};
struct Other {
    void *vt;
    u8 pad[0x3C];
    f32 timer;
    u8 active;
};

extern "C" {
extern s32 D_0064991C;
extern void *D_00699A00;
extern Name D_0071C460, D_0071C480, D_0071C4A0, D_0071C4C0;
extern s128 D_0071C360;
extern char D_0071C218[], D_0071C4E0[], D_0071C4F8[], D_0071C508[], D_0071C518[], D_0071C230[];
extern u8 VReleaseJumping_vtable[], VWaitingForTouchState_006B6B10_vtable[];
void Timer_advance(f32 *, f32);
s32 func_00382718();
s32 func_00362178(const Name &);
s32 func_0037052C(s32);
void *func_003704E8(s32);
s32 func_00384444(void *, const char *);
void func_0035C44C(void *, s32);
s32 func_0020C0F8(f32, f32, f32, f32);
s32 func_0028FA34(s32, const Name &, f32, f32);
Target *getPlayer();
void _ZSt20__throw_out_of_rangePKc(const char *);
s32 func_0038270C(Actor *);
void *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(void *, const Name &);
void Timer_set(f32 *, f32);
void func_003781D0(VBindingState *, void *);
f32 func_004748AC(s128, s128);
s128 func_0044BE04(s128);
s32 func_00381848(Actor *);
void func_0037C384(Owner *);
s32 func_0037BA5C(const char *, s32);
}

inline Entry **Owner::at(u32 index)
{
    if (index >= size())
        _ZSt20__throw_out_of_rangePKc(D_0071C218);
    return begin + index;
}

static inline void setOffset(Entry **slot, f32 y)
{
    /* matching device: assemble the vertical displacement from packed words. */
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    Vec offset = (Vec)m2c_ee_ppacw(zw, xy);
    Vec scaled = __builtin_mips5900_vmulf(15, offset, 0.2f, offset);
    Entry *entry = *slot;
    entry->position = __builtin_mips5900_vadd(15, entry->base, scaled, scaled);
}

static inline s128 horizontal(Vec v, s32 bits)
{
    s128 lo;
    /* matching device: clear the Y lane without disturbing the high pair. */
    __asm__("pextlw %0,%1,%2" : "=&r"(lo) : "r"(bits), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline void apply(Name &name, const Name &key, s32 adjustment)
{
    name = key;
    s32 handle = func_00362178(name);
    if ((u8)func_0037052C(handle)) {
        void *obj = func_003704E8(handle);
        func_0035C44C(obj, func_00384444(D_00699A00, D_0071C4E0) + adjustment);
    }
}

extern "C" void VBindingState_onUpdate(VBindingState *self)
{
    Name name;
    ++self->count;
    Timer_advance(&self->time, 1.0f);
    if (self->count == 3) {
        if (!self->started) {
            if (D_0064991C == 3 && func_00382718())
                apply(name, D_0071C460, 0);
            self->started = 1;
        }
        func_0020C0F8(2.3f, 0.1f, 2.16f, 0.0f);
        name = D_0071C480;
        func_0028FA34(0, name, 1.0f, 0.3f);
    }

    Actor *actor = 0;
    Target *target = getPlayer();
    if (target)
        actor = target->vt[2](target, D_0071C360);
    if (!actor)
        return;

    Owner *owner = self->owner;
    u32 index = (u32)(self->distance / owner->spacing);
    u32 count = owner->size();
    if (index > count - 1)
        index = count - 1;
    self->index = index;
    s32 left = index;
    s32 right = count - index;
    if (!left)
        left = 1;
    if (!right)
        right = 1;
    f32 depth = owner->depth * 3.5f;
    if (self->heavy)
        depth += depth;
    if (index && index < count - 3) {
        setOffset(owner->at(index), -depth);
        /* matching device: keep the first division in f0 before moving the step into the loop. */
        register f32 q asm("$f0") = depth / left;
        f32 step = q;
        f32 d = depth - step;
        for (u32 i = index - 1; d > 0.0f; --i, d -= step) {
            if (i)
                setOffset(self->owner->at(i), -d);
        }
        step = depth / right;
        d = depth + step;
        for (u32 i = index + 1; d > 0.0f; ++i, d -= step) {
            Owner *p = self->owner;
            if (i < p->size())
                setOffset(p->begin + i, -d);
        }
    } else {
        u32 i = 0;
        Owner *p;
        goto test;
    reset:
        setOffset(p->begin + i, 0.0f);
        ++i;
    test:
        p = self->owner;
        if (i < p->size())
            goto reset;
    }

    if (func_0038270C(actor)) {
        if (D_0064991C == 3 && func_00382718())
            apply(name, D_0071C4A0, 0);
        Child *child = (Child *)_Znwj(0x50);
        f32 distance = self->distance;
        Octaword_fromText(&name, D_0071C4F8);
        EntityState_construct_base(child, name);
        child->vt = VReleaseJumping_vtable;
        child->distance = distance;
        Timer_set(&child->timer, 0.0f);
        child->active = 0;
        func_003781D0(self, child);
    } else {
        Owner *p = self->owner;
        f32 speed = actor->speed;
        f32 distance = self->distance;
        distance += speed;
        /* matching device: clamp the distance before passing the two vector arguments. */
        __asm__("max.s %0,%0,%1" : "+f"(distance) : "f"(0.0f));
        Vec delta = __builtin_mips5900_vsub(15, p->start, p->end, p->start);
        f32 lenSq = func_004748AC((s128)delta, (s128)delta);
        p = self->owner;
        /* matching device: load the owner before the square root. */
        __asm__("" : "+f"(lenSq) : "r"(p));
        f32 length = __builtin_sqrtf(lenSq);
        /* matching device: use t3 for the zero Y lane. */
        register s32 bits asm("t3");
        /* matching device: transfer zero after the length calculation. */
        __asm__("mfc1 %0,%1" : "=r"(bits) : "f"(0.0f), "f"(length));
        /* matching device: order the lane transfer before the direction loads. */
        __asm__("" : "+f"(length), "+r"(p) : "r"(bits));
        Vec b = p->end;
        Vec a = p->start;
        /* matching device: apply the upper bound between the two loads and the subtraction. */
        __asm__("min.s %0,%0,%1" : "+f"(distance) : "f"(length));
        self->distance = distance;
        Vec dir = __builtin_mips5900_vsub(15, b, a, b);
        actor->direction = func_0044BE04(horizontal(dir, bits));
        if (actor && !func_00381848(actor)) {
            if (D_0064991C == 3 && func_00382718()) {
                s32 n = self->owner->size();
                func_0037C384(self->owner);
                if (self->owner->index > func_0037BA5C(D_0071C508, 3) &&
                    self->owner->index < n - func_0037BA5C(D_0071C518, 3))
                    apply(name, D_0071C4C0, -1000);
            }
            Other *child = (Other *)_Znwj(0x50);
            Octaword_fromText(&name, D_0071C230);
            EntityState_construct_base(child, name);
            child->vt = VWaitingForTouchState_006B6B10_vtable;
            Timer_set(&child->timer, 0.0f);
            child->active = 0;
            func_003781D0(self, child);
        }
    }
}
