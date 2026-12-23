// Draws a debug menu window: title bar, frame, highlighted cursor row, scroll bar and the
// item list (each item's name on the left, its value right-aligned).
// The text offsets are const local arrays: GCC still copies their initializers to the stack
// (D_006CD310/318/320) but reads the elements as constants at RTL expansion, which keeps
// "y + ofs[1]" apart from "+ i * 20" (a literal 4 would be reassociated by fold).
#include "common.h"

typedef unsigned long u_long;

struct Item;
struct ItemVt {
    u8 pad[0x14];
    char *(*name)(Item *);
    char *(*value)(Item *, void *);
    s32 (*enabled)(Item *);
};
struct Item {
    ItemVt *vt;
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    Item *&operator*() const { return *_M_current; }
};
typedef __normal_iterator<Item **> iterator;

struct Vec {
    Item **_M_start;
    Item **_M_finish;
    Item **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    u32 size() const { return u32(_M_finish - _M_start); }
    Item *&operator[](u32 n) { return *(begin() + n); }
};

struct Inner {
    Vec items;
    s32 count;
    s32 off;
    s32 cur;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    u8 pad28[0x31 - 0x28];
    char title[1];
};

struct Obj {
    u8 pad[0x40];
    u8 hidden;
    u8 disabled;
    u8 pad42[2];
    s32 h;
    Inner *in;
};

extern "C" {
void func_003AFC08(void *);
s32 func_003B7A00(s32, void *);
s32 func_003B76D0(s32, s32);
u32 func_003B7740(s32, f32);
u64 *func_003AFE58(u64 *, u64, u64);
void func_003B7798(s32, s32);
u_long func_003B11D0(s32 r, s32 g, s32 b, s32 a, f32 q);
u64 *func_0015C224(u64 *, s32, s32, s32, s32, u_long, u_long);
u64 *func_0015C3F4(u64 *, s32, s32, s32, s32, u_long);
void *func_0015DA88(void);
s32 func_0015DAD0(void *, s32);
s32 func_0015DAD8(void *, s32, s32);
s32 func_0015DAE0(void *, s32);
void func_0015DAE8(void *, const char *, ...);
s32 func_0015DB20(const char *);
extern u8 D_00771CD0;
}

extern "C" void func_0015C7AC(Obj *self, s32 ctx) {
    u8 buf[0x18];
    s32 cur;
    u64 *r;
    s32 len;
    s32 x, y, w, h;
    s32 sel;

    if (self->in == 0 || self->disabled != 0) {
        return;
    }
    cur = self->in->cur;
    func_003AFC08(buf);
    func_003B76D0(ctx, func_003B7A00(ctx, buf));
    r = func_003AFE58((u64 *)func_003B7740(ctx, 0.0f), 0x47, 0x5000D);
    r = func_003AFE58(r, 0x42, 0x44);
    len = func_0015DB20(self->in->title);
    if (len != 0) {
        const s32 ofs[2] = { 2, 4 };
        w = len + 4;
        x = self->in->x;
        y = self->in->y - 0x14;
        r = func_0015C224(r, x, y, w, 0x14, func_003B11D0(0xF9, 0xF8, 0xF7, 0x70, 1.0f),
                          func_003B11D0(0, 0, 0, 0x70, 1.0f));
        func_0015DAE0(func_0015DA88(), -0xE);
        func_0015DAD0(func_0015DA88(), 0x80000000);
        func_0015DAD8(func_0015DA88(), x + ofs[0], y + ofs[1]);
        func_0015DAE8(func_0015DA88(), "%s", self->in->title);
    }
    x = self->in->x;
    y = self->in->y;
    w = self->in->w;
    h = self->in->h;
    self->h = h;
    if (self->hidden == 0) {
        Item *it;
        sel = cur * 20;
        r = func_0015C224(r, x, y, w, h, func_003B11D0(0xF9, 0xF8, 0xF7, 0x70, 1.0f),
                          func_003B11D0(0, 0, 0, 0x70, 1.0f));
        it = self->in->items[cur + self->in->off];
        if ((u8)it->vt->enabled(it)) {
            r = func_0015C224(r, x + 1, y + sel + 1, w - 2, 0x14, func_003B11D0(0xB6, 0xBD, 0xD2, 0x70, 1.0f),
                              func_003B11D0(0xA, 0x24, 0x6A, 0x70, 1.0f));
        } else {
            r = func_0015C3F4(r, x + 1, y + sel + 1, w - 2, 0x14, func_003B11D0(5, 0x12, 0x35, 0x70, 1.0f));
        }
        if (self->in->count != self->in->items.size()) {
            s32 bx = x + w;
            s32 by, bh;
            r = func_0015C224(r, bx, y, 0x14, self->in->h, func_003B11D0(0xB6, 0xBD, 0xD2, 0x70, 1.0f),
                              func_003B11D0(0xA, 0x24, 0x6A, 0x70, 1.0f));
            by = y + (s32)((f32)self->in->h * (f32)self->in->off / (f32)self->in->items.size()) + 2;
            bh = (s32)((f32)self->in->h * (f32)self->in->count / (f32)self->in->items.size()) - 4;
            r = func_0015C224(r, bx + 2, by, 0x10, bh, func_003B11D0(0xD4, 0xC8, 0xC8, 0x80, 1.0f),
                              func_003B11D0(0x3C, 0x3C, 0x3C, 0x80, 1.0f));
        }
        func_0015DAE0(func_0015DA88(), -0xE);
        {
            s32 i;
            for (i = 0; i < self->in->count; i++) {
                s32 idx = i + self->in->off;
                const s32 ofs[2] = { 2, 4 };
                Item *item;
                const char *name;
                char *s;
                func_0015DAD0(func_0015DA88(), 0x80000000);
                item = self->in->items[idx];
                func_0015DAD8(func_0015DA88(), x + ofs[0], y + ofs[1] + i * 20);
                name = item->vt->name(item);
                func_0015DAE8(func_0015DA88(), "%s", name);
                s = item->vt->value(item, &D_00771CD0);
                if (s != 0) {
                    s32 n = func_0015DB20(s);
                    if (n != 0) {
                        const s32 ofs2[2] = { -2, 4 };
                        func_0015DAD8(func_0015DA88(), x + w - n + ofs2[0], y + ofs2[1] + i * 20);
                        func_0015DAE8(func_0015DA88(), "%s", s);
                    }
                }
            }
        }
    }
    func_003B7798(ctx, (s32)r);
}
