#include "common.h"

/* matching device: -fno-optimize-sibling-calls keeps the first calls and the early return in retail order. */
typedef int v4si __attribute__((vector_size(16)));

/* Layouts follow the sibling course menu in func_0052CE28.cpp; field names are inferred. */
struct Header { u8 pad[8]; f32 end; };
struct Model { Header *head; };
struct Item {
    u8 pad[0x2C];
    f32 start, end;
    u8 pad34[8];
    bool flag3C;
    u8 pad3D[0x4B];
    Model *model;
    void reset() {
        f32 last = model->head->end - 1.0f;
        start = 1.0f;
        end = last;
    }
};
struct Curve {
    void *data;
    inline void range(f32 first, f32 last);
    inline void point(s32 index, f32 x, f32 y);
};
struct Page { u8 pad[4]; Curve curve; };
struct Menu;
struct Vtable { void (*update)(Menu *); };
struct Menu {
    Vtable *vt;
    u8 pad04[0xAC];
    s32 arg;
    u8 padB4[0x3C];
    s128 cursor;
    u8 pad100[0x10];
    bool closing, decided, open;
    u8 pad113;
    Page *page;
    u8 pad118[0x2C];
    s32 busy;
    u8 pad148[0x28];
    u8 sound[0x44];
    void *task;
    bool initialized;
    u8 pad1B9[3];
    s32 pages;
};

extern "C" {
extern void *D_0064943C;
extern const char D_006F0A70[], D_006F0A88[], D_006F11C0[];
void func_0029B0C8(Menu *);
void func_0029B0F4(Menu *);
s32 func_00388858(void **);
void func_00388780(void **);
void func_00362178(void *);
Item *func_002A8FFC(Page *, const char *);
void func_002A8930(Item *, s32);
void func_002A8264(void *);
void func_0029B83C(s32);
void func_002A824C(void *, f32, f32);
s128 func_002544B4(void *, s128);
void func_002A8238(void *, s32, f32, f32);
void func_00297710(void *, s32, s32, Menu *);
void func_0029ACDC(Menu *, void *);
}

inline void Curve::range(f32 first, f32 last) { func_002A824C(data, first, last); }
inline void Curve::point(s32 index, f32 x, f32 y) { func_002A8238(data, index, x, y); }

/* matching device: the 32-bit shift moves the low lane out of the 128-bit register. */
static inline f32 GetX(s128 v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }
static inline f32 GetY(s128 v) { return GetX((s128)__builtin_mips5900_prot3w((v4si)v)); }

/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern "C" s32 D_006354CC;
static inline bool isDemo() { return D_006354CC == 1; }
#else
extern "C" u8 D_00647930;
static inline bool isDemo() { return D_00647930; }
#endif

extern "C" void func_0052BE30(Menu *self)
{
    Item *p;
    func_0029B0C8(self);
    func_0029B0F4(self);
    if (func_00388858(&self->task)) {
        func_00388780(&self->task);
        return;
    }
    if (!self->initialized) {
        if (isDemo()) {
            self->closing = true;
            return;
        }
        if (self->pages == 0) {
            func_00362178(self->sound);
            self->closing = true;
            return;
        }
        p = func_002A8FFC(self->page, D_006F11C0);
        if (p) {
            func_002A8930(p, 1);
            p->reset();
        }
        if (self->pages > 1) {
            p = func_002A8FFC(self->page, D_006F0A88);
            if (p) {
                func_002A8930(p, 1);
                p->reset();
                p->flag3C = 1;
            }
        }
        p = func_002A8FFC(self->page, D_006F0A70);
        if (p) {
            func_002A8930(p, 1);
            p->reset();
        }
        func_002A8264(self->page->curve.data);
        self->initialized = true;
    }
    self->vt->update(self);
    func_0029B83C(self->arg);
    self->page->curve.range(self->busy ? 0.0f : 1.0f, 0.5f);
    s128 at = func_002544B4(D_0064943C, self->cursor);
    self->page->curve.point(0, GetX(at) * 0.5f + 0.5f, GetY(at) * 0.5f + 0.5f);
    if (self->open) {
        void *child = ::operator new(0x150);
        func_00297710(child, 0, self->arg, self);
        func_0029ACDC(self, child);
        p = func_002A8FFC(self->page, D_006F0A70);
        if (p) {
            p->end = 0.0f;
            p->start = 1.0f;
        }
        self->open = false;
    }
}
