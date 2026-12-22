#include "common.h"

extern "C" u128 func_0044BD80(u128, s32, f32);
struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* The entry header counts the vertices used for the outline and fill. */

struct Header {
    u8 pad[0x16];
    u16 count;
    s32 size() const { return count; }
};
struct Entry {
    u8 pad[0x30];
    Header *header;
    s32 size() const { return header->size(); }
    static s32 wrap(s32 i, u16 count) { if (i >= count) i = 0; return i; }
};

extern "C" {
u128 func_0021B458(Entry *, s32);
void func_0024832C(DbgDraw *);
void func_00248280(DbgDraw *, u128);
void func_0024814C(DbgDraw *, u128, u128);
void func_00248628(DbgDraw *);
void func_00247B8C(DbgDraw *, u128, u128, u128, u128, u128, u128, s32);

void func_0021DB64(Entry *entry, u128 color, s32 outline)
{
    DbgDraw &d = GetD_0072C6E0();
    s32 count;
    /* matching device: this branch is never taken and is removed; it only makes count look
       unset on entry, so the loop tests stay signed (as in func_0021C0E0). */
    s32 never = outline & 1;
    never >>= 1;
    if (never) entry->header = (Header *)count;

    Vec4 a, b, c;
    DbgDraw *ctx = &d;
    if (outline) {
        func_0024832C(&d);
        func_00248280(&d, color);
        for (s32 i = 0; i < (count = entry->size()); ++i) {
            s32 next = Entry::wrap(i + 1, count);
            a.q = func_0021B458(entry, i);
            b.q = func_0021B458(entry, next);
            a[1] = a[1] + 1.0f + 0.25f;
            b[1] = b[1] + 1.0f + 0.25f;
            func_0024814C(ctx, a.q, b.q);
        }
        func_00248628(ctx);
    } else {
        a.q = func_0021B458(entry, 0);
        b.q = func_0021B458(entry, 1);
        c.q = func_0021B458(entry, 2);
        a[1] = a[1] + 1.0f;
        b[1] = b[1] + 1.0f;
        c[1] = c[1] + 1.0f;
        u128 pc = c.q;
        u128 pb = b.q;
        u128 pa = a.q;
        func_00247B8C(&d, pa, color, pb, color, pc, color, 1);
        if (entry->header->count == 4) {
            a.q = func_0021B458(entry, 0);
            b.q = func_0021B458(entry, 3);
            c.q = func_0021B458(entry, 2);
            a[1] = a[1] + 1.0f;
            b[1] = b[1] + 1.0f;
            c[1] = c[1] + 1.0f;
            u128 pc = c.q;
            u128 pb = b.q;
            u128 pa = a.q;
            func_00247B8C(&d, pa, color, pb, color, pc, color, 1);
        }
    }
}
}
