#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the masked translation writes. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the identity matrix's unit lane. */
register Vec unit asm("vf0");

/* Inferred from the matrix copies, the item lists and the view updates. */
struct RenderMatrix { s128 x, y, z, w; };
struct RenderCamera { s32 pad; void *model; s32 pad8[2]; };
struct RenderSize { s32 x, y; };
struct RenderSource {
    virtual bool Ready();
    virtual void unused();
    virtual bool Get(RenderCamera *);
    virtual bool GetSize(RenderSize *);
};
struct RenderView {
    RenderSource *source;
    bool done, ready;
    RenderMatrix world, local;
};
struct RenderViews { RenderView *begin, *end, *limit; };
struct RenderItem {
    u8 pad[0x20];
    u64 mask;
    u8 pad28[8];
    bool active;
    u8 pad31;
    bool cull, setup, blend, visible;
    u8 pad36[0x1A];
    RenderMatrix matrix;
    u8 pad90[0x30];
    s128 bounds;
    u8 padD0[0x2C];
    void *node;
};
struct RenderList {
    RenderItem **begin, **end, **limit;
    u32 size() const { return end - begin; }
    /* matching device: add each list base before the byte offset. */
    static RenderItem *get(RenderItem **base, u32 i) { return *(RenderItem **)((u32)base + (i << 2)); }
    RenderItem *get(u32 i) const { return get(begin, i); }
};
struct RenderItems {
    RenderList first, second;
    RenderItem *at(u32 i) const {
        u32 n = first.size();
        return i < n ? first.get(i) : second.get(i - n);
    }
};
struct RenderOwner {
    u8 pad[0x24];
    RenderItems *items;
    void *state, *test;
    u8 pad30[4];
    RenderViews *views;
    s32 mode, count;
    u64 frame;
    u8 pad48[4];
    s32 resource;
    u8 pad50[8];
    u64 mask;
    u8 r, g, b, a, opaque;
};
struct RenderContext;
struct RenderOutput { s128 data[4]; };
struct RenderState { s128 data[0x33]; RenderOutput output; }; /* func_0027C4E0 fills both */

extern "C" {
extern void *D_0064942C;
extern RenderContext **D_00649434;
void func_0024B820(const char *, u32);
void func_0024B828(const char *);
const s128 *func_002540CC(RenderCamera *);
s32 func_00267F8C(RenderItem *, const RenderMatrix &);
void func_0026831C(RenderItem *, RenderContext *, bool, f32);
void func_0026C9A0(void *, void *, s128);
s32 func_0026C9B8(void *, const RenderMatrix *, const s128 *);
void func_0027C4E0(void *, RenderState *);
void func_00280364(RenderOwner *, RenderContext *);
void func_002803B4(RenderOwner *, RenderContext *, RenderItem *);
void func_00280544(RenderOwner *, RenderContext *);
u64 *func_00283FC8(u64 *);
void *func_003AE900(void *, s32);
void *func_003AF8F0(void *, RenderOutput *);
u64 *func_003AFD98(u64 *, s32, s32, s64, u32, s64);
s32 func_003B76E8(RenderContext *, void *);
s32 func_003B76F8(RenderContext *, void *);
void *func_003B7738(RenderContext *);
u64 *func_003B7890(RenderContext *);
s32 func_003B78B0(RenderContext *, u64 *);
void func_00441F40(RenderMatrix *);
void func_0051C9B0(RenderState *);
}

static inline void translate(RenderItem *item, s128 offset, RenderMatrix &copy, RenderMatrix &m)
{
    /* matching device: reserve vf1 for the two masked writes. They replace every lane. */
    register Vec initial asm("vf1");
    asm("" : "=j"(initial));
    func_00441F40(&m);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    Vec w = __builtin_mips5900_vmove(7, (Vec)offset, initial);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    copy = m;
    func_00267F8C(item, copy);
}

extern "C" {
extern const char D_006EDC50[], D_006EDC60[];
extern const f32 D_006EDC70;
void func_00253E1C(RenderCamera *);
void func_00253F20(RenderCamera *);
void *func_00281870();
s32 func_002819EC(void *);
void func_00284570(s32, s32, s32);
u32 func_002845B0(u64 *, RenderSource *);
s32 func_003B7708(RenderContext *, void *);
void func_0051CDAC(RenderView *);
extern RenderCamera *D_0064943C;
extern const char D_006EDC20[], D_006EDC30[], D_006EDC40[];
extern const f32 D_006EDC4C;
s32 func_0023CEF8(void *, s32);
f32 func_002542DC(RenderCamera *);
s32 func_0026B3D0(RenderItem *);
s32 func_0026B550(RenderItem *);
s32 func_0026B57C(RenderItem *);
void func_002802D4(RenderOwner *, RenderContext *);
void func_002804F4(RenderOwner *, RenderContext *, RenderItem *);
u64 *func_00283F54(u64 *);
u64 *func_0028403C(u64 *);
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003B7820(RenderContext *);
s32 func_003B7840(RenderContext *, u64 *);
RenderMatrix *func_003BAF78(void *);
}

/* matching device: materialize the address before the scalar load. */
static inline f32 drawScale(const f32 *p)
{
    asm("" : "+r"(p));
    return *p;
}

extern "C" void func_002805B8(RenderOwner *self)
{
    RenderMatrix copy, m;
    RenderState state;
    func_0024B820(D_006EDC20, 0x8000FF00);
    u32 n = self->items->first.size();
    RenderContext *ctx = D_00649434[9];
    u64 *packet = func_0028403C(func_00283F54(func_003B7820(ctx)));
    /* matching device: set up the context before moving the packet in the delay slot. */
    register RenderContext *dest asm("a0") = ctx;
    asm("" : "+r"(packet) : "r"(dest));
    func_003B7840(dest, packet);
    func_003B76F8(ctx, 0);
    func_00280544(self, ctx);
    func_002802D4(self, ctx);
    s128 offset = func_003BAF78(func_003B7738(ctx))->w;
    /* The final pass runs once, after all entries in the second list. */
    for (u32 index = 0; ; ++index) {
        if (index >= self->items->second.size()) {
            func_003B78B0(ctx, func_00283FC8(func_003B7890(ctx)));
            s128 point = *func_002540CC(D_0064943C);
            func_0026C9A0(self->test, func_003B7738(ctx), point);

            ctx = D_00649434[10];
            func_00280364(self, ctx);
            func_002802D4(self, ctx);
            void *resource = 0;
            if (self->resource)
                resource = func_003AE900(D_0064942C, self->resource);
            func_003B76F8(ctx, resource);
            func_0024B820(D_006EDC30, 0x80C00000);
            for (u32 i = 0; i < n; ++i) {
                RenderItem *item = self->items->at(i);
                if (item->visible && item->node)
                    func_0023CEF8(item->node, 0);
            }
            func_0024B828(D_006EDC30);
            func_0024B820(D_006EDC40, 0x80C0C000);
            func_0051C9B0(&state);
            func_0027C4E0(self->state, &state);
            void *data = func_003AF8F0(D_0064942C, &state.output);
            f32 scale = func_002542DC(D_0064943C);
            for (u32 i = 0; i < n; ++i) {
                RenderItem *item = self->items->at(i);
                if (!(item->mask & self->mask) || !item->active || !item->visible)
                    continue;
                if (item->cull) {
                    RenderMatrix *matrix = &item->matrix;
                    s128 *bounds = &item->bounds;
                    /* matching device: form the bounds address in the branch delay slot. */
                    asm("" : "+r"(bounds));
                    if (!func_0026C9B8(self->test, matrix, bounds))
                        continue;
                }
                RenderContext *draw = ctx;
                if (func_0026B550(item)) {
                    draw = D_00649434[func_0026B57C(item)];
                    func_002802D4(self, draw);
                    func_003B76F8(draw, resource);
                }
                if (item->setup)
                    func_002803B4(self, draw, item);
                else
                    func_003B76E8(draw, data);
                if (func_0026B3D0(item))
                    func_002804F4(self, draw, item);
                if (!item->blend)
                    func_003B76F8(draw, 0);
                func_0026831C(item, draw, true, scale);
                if (func_0026B3D0(item) || !item->blend)
                    func_003B76F8(draw, resource);
            }

            ctx = D_00649434[10];
            u64 *p = func_003B7890(ctx);
            u64 blend = 1;
            if (!self->opaque)
                blend = 0x81;
            p = func_003AFE58(p, 0x42, blend);
            p = func_003AFE58(p, 0x47, 0x31001);
            p = func_003AFD98(p, 3, 0x10, 0, 0, 0x50000003);
            p[0] = (0x11ULL << 58) | 0x8001;
            p[1] = 0x5510;
            p[2] = 0x46;
            p[3] = ((u32)self->a << 24) | (self->r | (((u32)self->g << 8) | ((u32)self->b << 16)));
            p[4] = 0x70007000;
            p[5] = (s32)0x90009000;
            /* matching device: keep the packet increment separate from the argument move. */
            p += 6;
            asm("" : "+r"(p));
            func_003B78B0(ctx, p);
            func_0024B828(D_006EDC40);
            func_0024B828(D_006EDC20);
            return;
        }
        RenderItem *item = self->items->second.get(index);
        if (item->active && item->visible && (item->mask & self->mask)) {
            translate(item, offset, copy, m);
            func_0026831C(item, ctx, true, drawScale(&D_006EDC4C));
        }
    }
}

extern "C" void func_00280B7C(RenderOwner *self)
{
    RenderSize size;
    RenderCamera camera;
    RenderMatrix copy, m;
    RenderState state;
    u64 index = 0;
    ++self->frame;
    RenderView *end = self->views->end;
    s32 count = self->count < 1 ? 1 : self->count;
    RenderView *it = self->views->begin;
    /* matching device: compare a separate iterator copy in s0. */
    register RenderView *view asm("s0") = it;
    for (;;) {
        if (view == end)
            break;
        if (!view->done)
            func_0051CDAC(view);
        bool ready = view->ready;
        it->done = false;
        if (ready)
            goto process;
    advance:
        end = self->views->end;
        ++it;
        view = it;
        continue;

    process:
        /* matching device: form the mode constant before the load. */
        s32 one = 1;
        asm("" :: "r"(one));
        if (self->mode == one && index != self->frame % count) {
            ++index;
            goto advance;
        }
        ++index;
        func_0024B820(D_006EDC50, 0x8000FF00);
        s32 slot = func_002819EC(func_00281870());
        it->source->GetSize(&size);
        func_00284570(slot, size.x, size.y);
        u32 n = self->items->first.size();
        func_00253E1C(&camera);
        it->source->Get(&camera);

        RenderContext *ctx = D_00649434[slot++];
        func_00280544(self, ctx);
        func_003B7708(ctx, camera.model);
        /* Finish this view once the second list has been drawn. */
        for (u32 itemIndex = 0; ; ++itemIndex) {
            if (itemIndex >= self->items->second.size()) {
                func_003B78B0(ctx, func_00283FC8(func_003B7890(ctx)));

                ctx = D_00649434[slot];
                func_00280364(self, ctx);
                func_003B7708(ctx, camera.model);
                func_00280364(self, ctx);
                func_0024B820(D_006EDC60, 0x80C0C000);
                void *model = func_003B7738(ctx);
                func_0026C9A0(self->test, model, *func_002540CC(&camera));
                func_0051C9B0(&state);
                func_0027C4E0(self->state, &state);
                void *data = func_003AF8F0(D_0064942C, &state.output);
                void *resource = 0;
                if (self->resource)
                    resource = func_003AE900(D_0064942C, self->resource);
                func_003B76F8(ctx, resource);

                /* matching device: test the saved list size in t6 before reloading the loop bound. */
                register u32 active asm("t6") = n;
                if (active) {
                    u32 i = 0;
                    /* matching device: initialize the index before copying the draw data. */
                    asm("" : "+r"(i));
                    do {
                        RenderItem *item = self->items->at(i);
                        if (item->active && item->visible &&
                            func_0026C9B8(self->test, &item->matrix, &item->bounds)) {
                            if (item->setup)
                                func_002803B4(self, ctx, item);
                            else
                                func_003B76E8(ctx, data);
                            func_0026831C(item, ctx, false, drawScale(&D_006EDC70));
                        }
                    } while (++i < n);
                }

                u64 *p = func_003B7890(ctx);
                u32 tag = func_002845B0(p + 6, it->source);
                if (tag) {
                    p = func_003AFD98(p, 0, 0x10, 0, tag | 0x07000000, (s32)0x91000000);
                    p = func_003AFD98(p, 0, 0x10, 0, 0, 0);
                    p = func_003AFD98(p, 0, 0x70, 0, 0, 0);
                    p = func_003AFD98(p, 0, 0x10, 0, 0, 0);
                    p = func_003AFD98(p, 0, 0x10, 0, 0, 0);
                    p = func_003AFD98(p, 0, 0x10, 0, 0, 0);
                }
                func_003B78B0(ctx, p);
                func_00253F20(&camera);
                goto advance;
            }
            RenderItem *item = self->items->second.get(itemIndex);
            s128 offset = *func_002540CC(&camera);
            translate(item, offset, copy, m);
            RenderItem **base = self->items->second.begin;
            /* matching device: reserve t5 for the scale while computing the item address. */
            register const f32 *p asm("t5") = &D_006EDC70;
            asm("" : "+r"(p));
            f32 scale = *p;
            /* matching device: finish the scalar load before reloading the item. */
            asm("" : "+f"(scale) :: "memory");
            func_0026831C(RenderList::get(base, itemIndex), ctx, true, scale);
        }
    }
    /* matching device: form the label in a0 before narrowing the count. */
    register const char *label asm("a0") = D_006EDC60;
    /* matching device: keep the 64-bit result in t4 for the narrowing shift. */
    register u64 result asm("t4") = index;
    /* matching device: keep the narrowed value in t7 through the delay slot. */
    register s32 total asm("t7") = (s32)result;
    asm("" :: "r"(total));
    self->count = total;
    func_0024B828(label);
    func_0024B828(D_006EDC50);
}
