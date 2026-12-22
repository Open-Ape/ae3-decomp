#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 allows VU0 vector operations.
   -fno-optimize-sibling-calls preserves the final depth call and return. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: the initial offset is the VU0 constant vector. */
register Vec origin asm("vf0");

/* Field roles inferred from the setters and the vector operations. */
struct Iter {
    Vec *cur;
    explicit Iter(Vec *const &p) : cur(p) {}
    Vec *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }

struct Pair { f32 x, y; };
struct Child { Vec scale, offset; f32 pad, alpha; };
struct Target {
    s32 value;
    u8 pad04[12];
    Pair position, size;
#ifdef VERSION_SCPS_15096
    u8 pad20[0x1A];
#else
    u8 pad20[0x12];
#endif
    bool flags;
};
#ifdef VERSION_SCPS_15096
/* The older glyph holds the name of its font and a 64-bit color. */
struct Item {
    u8 pad00[0x18];
    u16 id;
    u8 pad1A[6];
    char font[0x20];
    u8 pad40[4];
    Pair position, size, scale;
    u32 pad5C;
    u64 color;
    u8 pad68[12];
    s16 depth;
    Pair stretch;
    u8 pad80[0x29];
    u8 visible;
    s32 mode, value;
    u8 padB4[12];
    s32 start;
    u8 padC4[12];
    f32 intensity;
    Vec *begin, *end, *capacity;
    bool flags;
    u8 padE1[0x37];
    void *child;
    u8 active;
    Pair offset;
    s32 opacity;
    u8 pad12C[0x14];
    u128 bounds;
    s32 frame;
};

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
#else
struct Item {
    u8 pad00[0x18];
    u16 id;
    u8 pad1A[0x26];
    Pair position, size, scale;
    u32 pad58, color;
    u8 pad60[12];
    s16 depth;
    Pair stretch;
    u8 pad78[0x15];
    u8 visible;
    s32 mode, value;
    u8 pad98[12];
    s32 start;
    u8 padA8[8];
    f32 intensity;
    Vec *begin, *end, *capacity;
    bool flags;
    u8 padC1[0x37];
    void *child;
    u8 active;
    Pair offset;
    s32 opacity;
    u8 pad10C[0x14];
    Vec bounds;
    s32 frame;
};
#endif

/* None of them throws: the older version holds a string across these calls and has no cleanup code for it. */
extern "C" {
Child *func_001ECD78(void *) throw();
f32 func_001E85C0() throw();
void func_001E2658(Target *, f32, f32) throw();
void func_001E26AC(Target *, f32, f32) throw();
void func_001E26B8(Target *, f32, f32) throw();
void func_001E26CC(Target *, s32) throw();
#ifdef VERSION_SCPS_15096
Target *func_001E96BC(s32, const String &) throw();
void func_001E26A4(Target *, u64) throw();
void func_00627128(String *, const char *, const Alloc *) throw();
void func_00626D48(Rep *, Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
#else
Target *func_001E96BC(s32);
void func_001E26A4(Target *, u32);
#endif
}

#ifdef VERSION_SCPS_15096
struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));
#endif

static inline Vec pack(f32 x, f32 y, f32 z = 0.0f, f32 w = 0.0f)
{
    Words low, high;
    /* matching device: pack the floating-point pairs in general registers. */
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(high, low);
}

static inline Vec pair(f32 x, f32 y, Words zeros)
{
    Words low;
    /* matching device: reuse the packed zeros for the upper pair. */
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(y), "r"(x));
    return (Vec)__builtin_mips5900_ppacw(zeros, low);
}

static inline f32 x(Vec v)
{
    f32 value;
    /* matching device: extract the low word of a vector. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline f32 y(Vec v) { return x((Vec)__builtin_mips5900_prot3w((Words)v)); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }

static inline f32 centeredX(Vec v)
{
    f32 value;
    /* matching device: transfer the low word through t6 in the centered case. */
    register s32 word asm("t6");
    asm("sll %0,%1,0" : "=r"(word) : "r"(v));
    asm("mtc1 %1,%0" : "=f"(value) : "r"(word));
    return value;
}

static inline f32 centeredY(Vec v)
{
    Vec rotated = (Vec)__builtin_mips5900_prot3w((Words)v);
    /* matching device: keep the rotated word in t7 until the float transfer. */
    register f32 word asm("t7");
    asm("sll %0,%1,0" : "=r"(word) : "r"(rotated));
    return word;
}

#ifdef VERSION_SCPS_15096
/* Places a glyph that slides from an anchor, the middle or the right end of the line, to its own position. The two cases that
   use it share the code from the load of the X position onward. */
static inline void setCenteredPosition(Item *p, Target *target, Vec delta, f32 ratio, f32 anchor)
{
    /* matching device: take the Y lane to f1 in each case, before the shared part. */
    register f32 dy asm("$f1") = y(delta);
    f32 py = p->position.y;
    /* matching device: the inverse ratio is made in f3 in each case. */
    register f32 inverse asm("$f3") = 1.0f - ratio;
    f32 px = p->position.x;
    /* matching device: the first argument is set after the load of the Y position. */
    asm("" : "+r"(target) : "f"(py));
    f32 posY = py + dy;

    /* matching device: finish the Y addition before the subtraction. */
    asm("" : "+f"(anchor) : "f"(posY) : "memory");
    f32 distance = anchor - px;
    f32 ox = p->offset.x;
    f32 dx;
    /* matching device: the X lane passes through t6, between the loads of the two offsets. */
    asm volatile("sll %0,%1,0" : "=r"(dx) : "r"(delta) : "t7");
    f32 oy = p->offset.y;
    /* matching device: multiply after the load of the Y offset. */
    asm("" : "+f"(distance) : "f"(oy));
    func_001E2658(target, px + distance * inverse + dx + ox, posY + oy);
}

/* Places a glyph whose X position grows with the ratio. */
static inline void setScaledPosition(Item *p, Target *target, Vec delta, f32 ratio)
{
    f32 lowWord;
    /* matching device: the X lane passes through t6. */
    asm("sll %0,%1,0" : "=r"(lowWord) : "r"(delta) : "t4", "t5");
    f32 dx = lowWord;
    f32 oy = p->offset.y;
    /* matching device: hold the X offset in f1. */
    register f32 ox asm("$f1") = p->offset.x;
    /* matching device: two empty statements keep the transfer of the X lane in front of the load of the Y offset. */
    asm("" : "+f"(oy) : "f"(dx));
    asm("" : "+f"(dx) : "f"(oy));
    func_001E2658(target, p->position.x * ratio + dx + ox, p->position.y + y(delta) + oy);
}

/* The older version finds the packet by the glyph's font, does not test the answer, and adds up plain floats. */
extern "C" void func_001E35AC(Item *p)
{
    if (p->intensity == 0.0f)
        return;

    Vec delta = origin;
    Iter it(p->begin);
    Iter last(p->end);
    Vec *cur = it.cur;
    s32 id = p->id;
    if (it != last) {
        /* matching device: materialize the iterator before entering the loop. */
        asm("" : : "m"(it));
        delta = origin;
        /* matching device: hold the advanced iterator in t5 across the loop edge. */
        register Vec *next asm("t5");
        do {
            delta = add(delta, *cur);
            next = cur + 1;
            cur = next;
        } while (next != last.cur);
        /* matching device: take the final value from the induction register. */
        asm("" : "+r"(next));
        it.cur = next;
    }
    /* matching device: preserve the iterator store on loop exit. */
    asm("" : : "m"(it));
    if (!p->visible || p->frame < p->start || !(p->intensity > 0.0f) || p->depth <= 0 || !p->active)
        return;

    void *ptr = p->child;
    Vec scale = pack(1.0f, 1.0f);
    Vec offset = origin;
    s32 alpha = 255;
    if (ptr) {
        Child *child = func_001ECD78(ptr);
        scale = child->scale;
        offset = child->offset;
        alpha = (s32)(child->alpha * 255.0f);
        alpha &= 255;
    }
    alpha = alpha * p->opacity >> 8;
    alpha &= 255;
    u64 color = p->color & ~(0xFFul << 24);
    if (alpha <= 0)
        return;

    String font(p->font);
    Target *target = func_001E96BC(id, font);
    target->value = p->value;
    target->flags = p->flags;
    f32 ratio = func_001E85C0();
    switch (p->mode) {
    case 0:
        func_001E2658(target, p->position.x + x(delta) + x(offset) + p->offset.x,
                      p->position.y + y(delta) + y(offset) + p->offset.y);
        func_001E26AC(target, p->size.x * p->scale.x * p->stretch.x, p->size.y * p->scale.y * p->stretch.y);
        func_001E26B8(target, x(scale), y(scale));
        break;
    case 1:
        setCenteredPosition(p, target, delta, ratio, 256.0f);
        func_001E26AC(target, p->size.x * p->stretch.x * (ratio * p->scale.x),
                      p->size.y * p->scale.y * p->stretch.y);
        break;
    case 2:
        setScaledPosition(p, target, delta, ratio);
        func_001E26AC(target, p->size.x * p->stretch.x * (ratio * p->scale.x),
                      p->size.y * p->scale.y * p->stretch.y);
        break;
    case 3:
        setCenteredPosition(p, target, delta, ratio, 512.0f);
        func_001E26AC(target, p->size.x * p->stretch.x * (ratio * p->scale.x),
                      p->size.y * p->scale.y * p->stretch.y);
        break;
    }
    Vec bounds = pack(target->position.x, target->position.y, target->size.x, target->size.y);
    p->bounds = (u128)bounds;
    func_001E26A4(target, color | (alpha << 24));
    func_001E26CC(target, p->depth);
}
#else
extern "C" void func_001E35AC(Item *p)
{
    if (p->intensity == 0.0f)
        return;

    Vec delta = origin;
    Iter it(p->begin);
    Iter last(p->end);
    Vec *cur = it.cur;
    if (it != last) {
        /* matching device: materialize the iterator before entering the loop. */
        asm("" : : "m"(it));
        delta = origin;
        /* matching device: hold the advanced iterator in t5 across the loop edge. */
        register Vec *next asm("t5");
        do {
            delta = add(delta, *cur);
            next = cur + 1;
            cur = next;
        } while (next != last.cur);
        /* matching device: take the final value from the induction register. */
        asm("" : "+r"(next));
        it.cur = next;
    }
    /* matching device: preserve the iterator store on loop exit. */
    asm("" : : "m"(it));
    if (!p->visible || p->frame < p->start || !(p->intensity > 0.0f) || p->depth <= 0 || !p->active)
        return;

    void *ptr = p->child;
    /* matching device: form the reusable zero pair in t7. */
    register Words tmp asm("t7");
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(0.0f), "r"(0.0f));
    Words zeros = tmp;
    Vec scale = pair(1.0f, 1.0f, zeros);
    Vec offset = origin;
    s32 alpha = 255;
    if (ptr) {
        Child *child = func_001ECD78(ptr);
        scale = child->scale;
        offset = child->offset;
        alpha = (s32)(child->alpha * 255.0f);
        alpha &= 255;
    }
    alpha = alpha * p->opacity >> 8;
    alpha &= 255;
    if (alpha <= 0)
        return;

    u32 color = p->color & 0xFFFFFF;
    Target *target = func_001E96BC(p->id);
    if (!target)
        return;
    target->value = p->value;
    target->flags = p->flags;
    f32 ratio = func_001E85C0();
    switch (p->mode) {
    case 0: {
        Vec pos = add(add(add(pair(p->position.x, p->position.y, zeros), delta), offset),
                      pair(p->offset.x, p->offset.y, zeros));
        func_001E2658(target, x(pos), y(pos));
        Vec size = mul(mul(pair(p->size.x, p->size.y, zeros), pair(p->scale.x, p->scale.y, zeros)),
                       pair(p->stretch.x, p->stretch.y, zeros));
        func_001E26AC(target, x(size), y(size));
        func_001E26B8(target, x(scale), y(scale));
        break;
    }
    case 1: {
        /* matching device: keep the inverse ratio in f3 while extracting X. */
        register f32 inv asm("$f3") = 1.0f - ratio;

        f32 posX = p->position.x + (256.0f - p->position.x) * inv + centeredX(delta);
        func_001E2658(target, posX + p->offset.x, p->position.y + centeredY(delta) + p->offset.y);
        func_001E26AC(target, p->size.x * p->stretch.x * (ratio * p->scale.x),
                      p->size.y * p->scale.y * p->stretch.y);
        break;
    }
    case 2:
        func_001E2658(target, p->position.x * ratio + x(delta) + p->offset.x, p->position.y + y(delta) + p->offset.y);
        func_001E26AC(target, p->size.x * p->stretch.x * (ratio * p->scale.x),
                      p->size.y * p->scale.y * p->stretch.y);
        break;
    case 3: {
        /* matching device: retain the Y component in f4 through the position load. */
        register f32 dy asm("$f4") = y(delta);
        f32 posY = p->position.y + dy;
        f32 dx = x(delta);

        func_001E2658(target, p->position.x + (512.0f - p->position.x) * (1.0f - ratio) + dx + p->offset.x,
                      posY + p->offset.y);
        func_001E26AC(target, p->size.x * p->stretch.x * (ratio * p->scale.x),
                      p->size.y * p->scale.y * p->stretch.y);
        break;
    }
    }
    p->bounds = pack(target->position.x, target->position.y, target->size.x, target->size.y);
    func_001E26A4(target, color | ((u32)alpha << 24));
    func_001E26CC(target, p->depth);
}
#endif
