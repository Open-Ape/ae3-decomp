#include "m2c_ee_packed.h"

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

/* matching device: VU0 operations and unchecked remainder by the constant three. */
typedef float Vec __attribute__((vector_size(16)));

struct Entry;

/* Query result, inferred from the point and the success byte. */
struct Hit {
    Vec point;
    Vec normal;
    u8 pad20[0xC];
    u8 hit;
};

extern "C" {
s128 func_0021B458(Entry *, s32);
void func_0028FFB0(Hit *, Vec, Vec, s32, f32, s32, s32);
f32 func_004748AC(Vec, Vec);
void func_00247A9C(DbgDraw *, Vec, s128, Vec, s128);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 t)
{
    return __builtin_mips5900_vmulf(15, a, t, a);
}

/* The vector (0, y, 0, 0) as a 128-bit integer. */
static inline s128 upq(f32 y)
{
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec up(f32 y)
{
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 f;
    /* matching device: read the low word of the squared length. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(d));
    return __builtin_sqrtf(f);
}

/* matching device: load a after b; no instruction is emitted. */
static inline Vec after(Vec a, Vec b)
{
    Vec r;
    asm("" : "=r"(r) : "0"(a), "j"(b));
    return r;
}

static inline Vec subafter(Vec a, Vec b)
{
    return sub(after(a, b), b);
}

static inline Vec lerpq(u128 a, u128 b, f32 t)
{
    Vec v = (Vec)a;
    Vec w = (Vec)b;
    return add(v, scale(sub(w, v), t));
}

/*
 * Checks three segments per corner of a triangle: side, midpoint to midpoint and corner to the opposite midpoint.
 * Each segment is walked in steps of about two units with a vertical probe of 30 up and down. The empty asm
 * statements below emit nothing; they only fix register choice and instruction order.
 */
/* matching device: the second argument is read straight from its register, without a parameter copy. */
extern "C" bool func_0021DFAC(Entry *entry, bool, s128 color)
{
    register u8 flag asm("$5");
    u32 draw = flag;
    bool valid = true;
    DbgDraw &d = GetD_0072C6E0();
    Hit hit;
    s32 i, next;
    for (i = 0; i < 3; i = next) {
        Vec a;
        {
            a = (Vec)func_0021B458(entry, i);
            /* matching device: a second name for the start point. */
            u128 from;
            asm("" : "=r"(from) : "0"(a), "r"(a));
            next = i + 1;
            Vec to = (Vec)func_0021B458(entry, next % 3);
            s32 count = (s32)(length(subafter(a, to)) * 0.5f) + 3;
            f32 step = 1.0f / (count - 1);
            f32 t = 0.0f;
            for (s32 j = 0; j < count; ++j) {
                Vec p;
                if (j == 0)
                    p = (Vec)from;
                else if (j == count - 1)
                    p = to;
                else
                    p = lerpq(from, (u128)to, t);
                t += step;
                s128 raised = upq(30.0f);
                Vec offset = (Vec)raised;
                Vec bottom = sub(p, offset);
                Vec top = add(p, offset);
                /* matching device: register priority for the copy of p and the loop values. */
                Vec base;
                asm("" : "=r"(base) : "0"(p), "r"(p), "r"(p), "r"(p), "r"(p), "r"(count), "r"(from), "r"(raised));
                asm("" : "+r"(base) : "r"(base), "r"(base));
                func_0028FFB0(&hit, top, bottom, 0, 0.0f, 0, 0);
                if (hit.hit) {
                    Vec delta = sub(p, hit.point);
                    if (!(__builtin_sqrtf(func_004748AC(delta, delta)) > 10.0f))
                        continue;
                }
                if (!draw)
                    return false;
                valid = false;
                func_00247A9C(&d, p, color, add(base, up(240.0f)), color);
            }
        }
        {
            a = (Vec)func_0021B458(entry, i);
            s128 raw = func_0021B458(entry, next % 3);
            s32 last = i + 2;
            /* matching device: the first use of the second point gets its own VU0 register. */
            Vec near;
            asm("" : "=j"(near), "=r"(a) : "0"(raw), "1"(a));
            u128 b = (u128)raw;
            Vec sum = add(a, near);
            Vec half = scale(sum, 0.5f);
            /* matching device: keep the sum alive so the midpoint uses another register. */
            asm("" : "+r"(half) : "j"(sum));
            u128 from;
            asm("" : "=r"(from) : "0"(half));
            Vec c = (Vec)func_0021B458(entry, last % 3);
            Vec to = scale(add((Vec)b, c), 0.5f);
            s32 count = (s32)(length(sub((Vec)from, to)) * 0.5f) + 3;
            f32 step = 1.0f / (count - 1);
            f32 t = 0.0f;
            for (s32 j = 0; j < count; ++j) {
                Vec p;
                if (j == 0)
                    p = (Vec)from;
                else if (j == count - 1)
                    p = to;
                else
                    p = lerpq(from, (u128)to, t);
                t += step;
                s128 raised = upq(30.0f);
                Vec offset = (Vec)raised;
                Vec bottom = sub(p, offset);
                Vec top = add(p, offset);
                /* matching device: register priority, as above. */
                Vec base;
                asm("" : "=r"(base) : "0"(p), "r"(p), "r"(p), "r"(p), "r"(p), "r"(count), "r"(to), "r"(raised));
                asm("" : "+r"(base) : "r"(base), "r"(base));
                func_0028FFB0(&hit, top, bottom, 0, 0.0f, 0, 0);
                if (hit.hit) {
                    Vec delta = sub(p, hit.point);
                    if (!(__builtin_sqrtf(func_004748AC(delta, delta)) > 10.0f))
                        continue;
                }
                if (!draw)
                    return false;
                valid = false;
                func_00247A9C(&d, p, color, add(base, up(240.0f)), color);
            }
        }
        {
            Vec corner = (Vec)func_0021B458(entry, i);
            Vec b = (Vec)func_0021B458(entry, next % 3);
            s32 last = i + 2;
            Vec c = (Vec)func_0021B458(entry, last % 3);
            Vec middle = scale(add(b, c), 0.5f);
            /* matching device: keep the start point as a 128-bit integer copy. */
            u128 from = (u128)corner;
            asm("" : "+r"(from));
            /* matching device: b stays alive past the sum, and the midpoint gets a second, integer copy. */
            Vec far = middle;
            asm("" : "+j"(far) : "j"(b), "j"(b));
            u128 to;
            asm("" : "=r"(to) : "0"(far));
            s32 count = (s32)(length(sub((Vec)from, far)) * 0.5f) + 3;
            f32 step = 1.0f / (count - 1);
            f32 t = 0.0f;
            for (s32 j = 0; j < count; ++j) {
                Vec p;
                if (j == 0)
                    p = (Vec)from;
                else if (j == count - 1)
                    p = (Vec)to;
                else
                    p = lerpq(from, to, t);
                t += step;
                s128 raised = upq(30.0f);
                Vec offset = (Vec)raised;
                Vec bottom = sub(p, offset);
                Vec top = add(p, offset);
                /* matching device: register priority, as above. */
                Vec base;
                asm("" : "=r"(base) : "0"(p), "r"(p), "r"(p), "r"(p), "r"(p), "r"(from), "r"(raised));
                asm("" : "+r"(base) : "r"(base), "r"(base));
                func_0028FFB0(&hit, top, bottom, 0, 0.0f, 0, 0);
                if (hit.hit) {
                    Vec delta = sub(p, hit.point);
                    if (!(__builtin_sqrtf(func_004748AC(delta, delta)) > 10.0f))
                        continue;
                }
                if (!draw)
                    return false;
                valid = false;
                func_00247A9C(&d, p, color, add(base, up(240.0f)), color);
            }
        }
    }
    return valid;
}
