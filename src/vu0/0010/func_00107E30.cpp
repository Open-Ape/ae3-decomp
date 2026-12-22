/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline v4sf F(u128 a) { return (v4sf)a; }
static inline u128 Q(v4sf a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the two float bit patterns as EE words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the two float bit patterns as EE words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

struct Matrix {
    u128 r[4];
};

/* One lane of a vector: the vector's address and the lane number. */
struct Lane {
    const u128 *const v;
    const s32 i;
    Lane(const u128 *v_, s32 i_) : v(v_), i(i_) {}
    operator f32() const;
};

/* matching device: move the low word of a quadword to a float register. */
static inline f32 GetX(u128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(*v));
    return GetX(t);
}

static inline Lane At(const u128 &v, s32 i) { return Lane(&v, i); }

/* A playing motion: its name, whether it has ended and its time. */
struct Item {
    u8 name[0x20];
    bool done;
    f32 time;
};

/* Laid out by the constructor func_00107C28. */
struct MotionCamera {
    void *table;
    u8 pad4[0x5C];
    Item item;            /* 0x60 */
    Matrix world;         /* 0x90 */
    void *handle;         /* 0xD0 */
    bool ended;           /* 0xD4 */
    bool advanced;        /* 0xD5 */
    bool zoom;            /* 0xD6 */
    const char **motions; /* 0xD8 */
    s32 count;            /* 0xDC */
    s32 index;            /* 0xE0 */
};

extern "C" {
Matrix *func_00441F40(Matrix *) throw();
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *) throw();
Matrix func_0010771C(Item *, void *) throw();
u128 func_001076F8(Item *, void *) throw();
f32 func_00107440(Item *) throw();
void func_00107374(Item *, const char *) throw();
void func_0010F89C(u128) throw(); /* camera position */
void func_0010F8AC(u128) throw(); /* camera target */
void func_0010F8BC(f32) throw();  /* camera zoom */
void func_00107E30(MotionCamera *p);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline v4sf Apply(const Matrix &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0]), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1]), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2]), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3]), p, 8, t);
}

/* Moves the camera along its motion and starts the next motion when one ends. */
void func_00107E30(MotionCamera *p)
{
    f32 zoom = 0.0f;
    s32 lane = 0;
    p->ended = false;
    p->advanced = false;
    Matrix view = p->world * func_0010771C(&p->item, p->handle);
    u128 pos = view.r[3];
    u128 target = Q(Apply(view, F(MakeVec4(0.0f, 0.0f, -20.0f, 1.0f))));
    if (p->zoom) {
        u128 value = func_001076F8(&p->item, p->handle);
        zoom = At(value, lane);
    }
    func_00107440(&p->item);
    func_0010F89C(pos);
    func_0010F8AC(target);
    if (p->zoom) {
        func_0010F8BC(zoom);
    }
    p->ended = p->item.done;
    if (p->ended == true && p->motions != 0 && p->index < p->count - 1) {
        p->index++;
        func_00107374(&p->item, p->motions[p->index]);
        p->advanced = true;
        p->ended = false;
    }
}
