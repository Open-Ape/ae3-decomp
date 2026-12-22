/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector arithmetic. */
#include "m2c_ee_packed.h"

/* matching device: the helpers are inlined past the size limit of -Os. */
#define INLINE static inline __attribute__((always_inline))

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W unit vector. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

INLINE int Equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    int result;
    /* matching device: reduce the packed mask in a general purpose register. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

INLINE bool same(const Name &a, const Name &b)
{
    return Equal(a.lo, b.lo) && Equal(a.hi, b.hi);
}

struct Listener;
struct Model { u8 pad[0x30]; u8 active; };
struct Source { virtual void slot0(); virtual void slot1(); virtual s32 get(u128); };
struct Owner { u8 pad[0x4C8]; bool visible; };
struct Segment {
    u8 pad[0x2C];
    Owner *owner;
    u128 pos;
    u8 pad40[0xE0];
    Segment *next;
    s32 index;
};
struct Point { u8 pad[0x10]; u128 pos; };

extern "C" {
extern const char D_0071C218[], D_0071C220[], D_0071C248[];
extern Name D_0071C300, D_0071C320, D_0071C340, D_0071C370;
extern u128 D_0071C360;
void _ZSt20__throw_out_of_rangePKc(const char *);
}

struct Self {
    u8 pad0[0x10];
    Name name;
    u8 pad30[0x110];
    Name sound;
    u8 pad160[0x20];
    Entry start, end;
    Segment **segmentBegin, **segmentEnd, **segmentLimit;
    Point **pointBegin, **pointEnd, **pointLimit;
    u8 pad278[8];
    Listener *manager;
    u8 pad284[4];
    bool active;
    u8 pad289[0xF];
    bool wanted, locked;
    u8 pad29A[0x46];
    bool started;
    u8 pad2E1[7];
    bool playing;
    u8 pad2E9[0x17];
    Entry last, pending;
    u8 data[0xD0];
    u8 sub[0x18];
    bool visible, extra;
    Model *model;
    bool d0;
    u8 hideModel;

    Segment *&segmentAt(u32 i)
    {
        if (i >= (u32)(segmentEnd - segmentBegin))
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        return segmentBegin[i];
    }
    Point *&pointAt(u32 i)
    {
        if (i >= (u32)(pointEnd - pointBegin))
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        return pointBegin[i];
    }
    bool silent(u128 lo) { return Equal(lo, 0) && Equal(sound.hi, 0); }
};

/* matching device: these prototypes use the local types; some differ from the matched definitions: 0037AC30 (unused
   result), 00384CB4 (pointer second argument), 00359E74 and 00468E24 (128-bit integer instead of vector types). */
extern "C" {
void *func_00384D90();
void func_00384CB4(void *, Self *);
u128 func_0060625C(void *, const Name &);
s32 func_0037DFD8(void *, const Name &);
Source *func_00221644();
void func_003819E8(s32, Self *);
void func_0037AC30(Name *, Name *, Name *);
void func_003785C8(Listener *);
f32 func_004748AC(u128, u128);
void func_00285774(s32, u128, Self *, s32, f32);
void func_00441F40(Matrix *);
void func_00378974(Name *, Listener *);
void func_0035AB88(Name *, const char *);
void func_0060C088(Matrix *, Owner *);
u128 func_00468E24(Matrix *, u128);
u128 func_0044C3C8(u128, f32);
Matrix *func_00359E74(Matrix *, u128);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00267F8C(Model *, Matrix *);
void func_00379EF8(Entry *, u128, s32);
u128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0060D260(Segment *);
u128 func_0044BE04(u128);
void func_0028572C(s32, u128, const Matrix &, u128, Owner *, s32);
}

INLINE u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = m2c_ee_ppacw_bits(y, x);
    u128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

INLINE u128 point(u128 v)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

INLINE Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

/* The quaternion that turns one unit direction into another, given their dot product. */
INLINE u128 arc(Vec a, Vec b, f32 dot)
{
    f32 s = dot + 1.0f;
    s = __builtin_sqrtf(s + s);
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / s, axis);
    return func_0044C3C8((u128)axis, s * 0.5f);
}

INLINE void rotation(Matrix &out, Matrix &m, u128 q)
{
    func_00441F40(&m);
    out = *func_00359E74(&m, q);
}

INLINE void translation(Matrix &out, Matrix &copy, Matrix &m, u128 p)
{
    func_00441F40(&m);
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)unit));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    Vec t;
    t = __builtin_mips5900_vmove(7, (Vec)p, t);
    t = __builtin_mips5900_vmove(8, unit, t);
    m.y = y;
    *(Vec *)&m.w = t;
    m.x = x;
    m.z = z;
    copy.x = x;
    copy.y = y;
    copy.z = z;
    *(Vec *)&copy.w = t;
    out.x = x;
    out.y = y;
    out.z = z;
    *(Vec *)&out.w = t;
}

INLINE void scaling(Matrix &out, Matrix &m, u128 s)
{
    func_00441F40(&m);
    Vec v = (Vec)s;
    Vec x = __builtin_mips5900_vsub(14, v, v, v);
    Vec y = __builtin_mips5900_vsub(13, v, v, v);
    Vec z = __builtin_mips5900_vsub(11, v, v, v);
    *(Vec *)&out.w = unit;
    *(Vec *)&m.w = unit;
    *(Vec *)&m.x = x;
    *(Vec *)&m.z = z;
    *(Vec *)&out.x = x;
    *(Vec *)&out.z = z;
    *(Vec *)&m.y = y;
    *(Vec *)&out.y = y;
}

INLINE u128 world(Matrix &m, Segment *segment)
{
    func_0060C088(&m, segment->owner);
    return func_00468E24(&m, func_0044C3C8(segment->pos, 1.0f));
}

extern "C" void func_0060B6C0(Self *self)
{
    Name names[4];
    Matrix placed, base, final, turn, scaled, temp;
    func_00384CB4(func_00384D90(), self);
    if (!self->locked)
        self->active = self->wanted;
    self->last = self->pending;
    names[0].lo = D_0071C300.lo;
    names[0].hi = D_0071C300.hi;
    self->start.pos = func_0060625C(self->data, names[0]);
    names[0] = D_0071C320;
    self->end.pos = func_0060625C(self->data, names[0]);
    if (!self->playing) {
        names[0] = D_0071C340;
        if (func_0037DFD8(self->sub, names[0]))
            self->playing = true;
    }
    if (!self->started) {
        Source *source = func_00221644();
        s32 handle = 0;
        if (source)
            handle = source->get(D_0071C360);
        func_003819E8(handle, self);
        u128 sound = self->sound.lo;
        if (!self->silent(sound)) {
            u128 nameLo = self->name.lo;
            u128 lo = D_0071C370.lo;
            u128 hi = D_0071C370.hi;
            u128 nameHi = self->name.hi;
            u128 soundHi = self->sound.hi;
            names[0].lo = nameLo;
            names[0].hi = nameHi;
            names[1].lo = lo;
            names[1].hi = hi;
            names[3].lo = sound;
            names[3].hi = soundHi;
            func_0037AC30(&names[3], &names[1], &names[0]);
        }
        self->started = true;
    }
    /* matching device: keep separate copies of the object pointer for the loop and for the last part. */
    Self *owner;
    asm("" : "=r"(owner) : "0"(self));
    /* matching device: fixed registers for the index (here), the segment and its owner (at the loop body). */
    register u32 i asm("$22") = 0;
next:
    if (i < (u32)(owner->segmentEnd - owner->segmentBegin) - 1)
        goto body;
    {
        func_003785C8(owner->manager);
        asm("" : "=r"(self) : "0"(owner));
        owner->visible = false;
        Vec a = (Vec)owner->start.pos;
        Vec b = (Vec)owner->end.pos;
        u128 total = point((u128)__builtin_mips5900_vadd(15, a, b, a));
        u128 middle = (u128)__builtin_mips5900_vmulf(15, (Vec)total, 0.5f, (Vec)total);
        Vec d = __builtin_mips5900_vsub(15, a, b, a);
        f32 half = __builtin_sqrtf(func_004748AC((u128)d, (u128)d)) * 0.5f;
        func_00285774(1, middle, owner, 0x78, half * 1.1f);
        owner->extra = false;
        func_00285774(1, middle, owner, 0x8C, half * 5.0f);
        if (owner->model) {
            owner->model->active = !owner->hideModel;
            u128 scale = pack(0.8f, 0.8f, 0.8f, 0.0f);
            u32 count = owner->pointEnd - owner->pointBegin;
            func_00441F40(&base);
            Listener *state = owner->manager;
            s32 free = 0;
            if ((func_00378974(&names[3], state), func_0035AB88(&names[2], D_0071C248), same(names[3], names[2])) ||
                (func_00378974(&names[1], state), func_0035AB88(&names[0], D_0071C220), same(names[1], names[0])))
                /* matching device: hide the value so that the test of the low bit stays. */
                asm("" : "=r"(free) : "0"(1));
            u128 to, from;
            s32 bit = free;
            bit &= 1;
            if (bit) {
                to = point(self->pointAt(count - 1)->pos);
                from = point(self->pointAt(count - 2)->pos);
                translation(base, placed, final, from);
            } else {
                to = self->end.pos;
                Segment *segment = self->segmentAt(count - 2);
                func_0060C088(&final, segment->owner);
                from = func_00468E24(&final, point(segment->pos));
                translation(base, final, placed, self->end.pos);
            }
            Vec direction = __builtin_mips5900_vsub(15, (Vec)to, (Vec)from, (Vec)to);
            u128 up = pack(0.0f, 0.0f, 1.0f, 0.0f);
            Vec ahead = normalized(direction);
            u128 heading = (u128)ahead;
            f32 dot = func_004748AC(up, heading);
            rotation(turn, scaled, arc((Vec)up, (Vec)heading, dot));
            func_00441F40(&placed);
            func_00441F70(&placed, &base, &turn);
            scaling(scaled, temp, scale);
            func_00441F40(&final);
            func_00441F70(&final, &placed, &scaled);
            func_00267F8C(self->model, &final);
        }
        func_00379EF8(&self->start, pack(1.0f, 0.0f, 0.0f, 1.0f), 0);
        func_00379EF8(&self->end, func_0044BD3C(0, 0, 1.0f, 1.0f), 0);
        return;
    }
body:
    if (i >= (u32)(owner->segmentEnd - owner->segmentBegin))
        _ZSt20__throw_out_of_rangePKc(D_0071C218);
    /* matching device: a pointer that is moved in place fixes the operand order of the address sum. */
    Segment **slot = owner->segmentBegin;
    slot += i;
    register Segment *segment asm("$21") = *slot;
    register Owner *shown asm("$23") = segment->owner;
    {
        /* matching device: an empty statement that asks for a floating point scratch register; it only moves on the
           choice of scratch registers for the constants below. */
        register f32 unused asm("$15");
        asm volatile("" : "=f"(unused));
    }
    if (shown->visible) {
        u128 size = func_0044BD3C(3.0f, 3.0f, func_0060D260(segment), 0);
        /* Written out for this segment: the helper would keep a second copy of the fixed register. */
        u128 b = world(base, segment->next);
        func_0060C088(&base, segment->owner);
        u128 a = func_00468E24(&base, func_0044C3C8(segment->pos, 1.0f));
        Vec d = __builtin_mips5900_vsub(15, (Vec)b, (Vec)a, (Vec)b);
        u128 up = func_0044BD3C(0, 0, 1.0f, 0);
        u128 heading = func_0044BE04((u128)d);
        f32 dot = func_004748AC(up, heading);
        rotation(placed, base, arc((Vec)up, (Vec)heading, dot));
        func_0060C088(&base, segment->owner);
        u128 p = func_00468E24(&base, func_0044C3C8(segment->pos, 1.0f));
        u128 q = world(base, segment->next);
        Vec sum = __builtin_mips5900_vadd(15, (Vec)p, (Vec)q, (Vec)p);
        func_0028572C(1, (u128)__builtin_mips5900_vmulf(15, sum, 0.5f, sum), placed, size, shown, segment->index + 100);
    }
    ++i;
    goto next;
}
