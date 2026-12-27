#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf unit asm("vf0");

/* Inferred from the blend between the previous and the current camera. */
struct Camera {
    virtual void unk08();
    virtual void enter();
    virtual void leave();
    virtual void unk14();
    virtual void unk18();
    virtual void step();
    u8 pad4[0x2C];
    v4sf position, target;
    s128 up;
    v4sf positionOffset, targetOffset;
    f32 angle;
    s32 unk84;
    f32 advance;
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator++(int) { return __normal_iterator(_M_current++); }
    _Ref operator*() const { return *_M_current; }
};
template <typename _L, typename _R>
inline bool operator!=(const __normal_iterator<_L, _R> &a, const __normal_iterator<_L, _R> &b) { return a.base() != b.base(); }
typedef __normal_iterator<Camera **, Camera *&> iterator;

struct CameraList {
    Camera **_M_start, **_M_finish, **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

/* The view vectors are records, so a camera field can alias them. */
struct Vector { v4sf v; };

/* The offsets are added to the camera target and position while the timer runs. */
struct Shake {
    v4sf target, position;
    f32 duration, time;
    f32 offset, amplitude, frequency;
    bool active() const { return time > 0.0f; }
};

extern "C" {
extern f32 game_pictureTime;
extern CameraList D_00647A78;
extern Camera *D_00647A84;
extern f32 D_00647AB0, D_00647AB4, D_00647AE0, D_00647B20;
extern v4sf D_00647AC0, D_00647AD0;
extern Vector D_00647AF0, D_00647B00;
extern s128 D_00647B10;
extern Shake D_00647B30;
extern v4sf D_00647B40;
void profiler_beginSection(const char *, u32);
void profiler_endSection(const char *);
void CameraShake_update(Shake *);
void cameras_step();
extern u8 D_00635548;
f32 fastSin(f32);
Camera *cameras_getCurrent();
}

static inline v4sf withW(v4sf v, f32 w)
{
    v4si t;
    /* matching device: set W while preserving the first three lanes. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (v4sf)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(t), (v2di)v);
}

static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    /* matching device: max.s as an instruction helper, so the subtraction feeding it is scheduled later. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 larger(f32 a, f32 b) { return a >? b; }
static inline v4sf add(v4sf a, v4sf b)
{
    v4sf r;
    return __builtin_mips5900_vadd(15, a, b, r);
}

static inline v4sf scale(v4sf v, f32 k)
{
    v4sf r;
    return __builtin_mips5900_vmulf(15, v, k, r);
}

static inline v4sf normalize(v4sf v)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Moves all cameras on and calculates the view from the current one, the running blend and the shake. */
void cameras_step()
{
    profiler_beginSection("camera step", 0x8030C0F0);
    for (iterator it = D_00647A78.begin(); it != D_00647A78.end(); it++)
        (*it)->step();

    f32 now, before;
    if (D_00647AB0 == 0.0f) {
        now = 1.0f;
        before = 0.0f;
    } else {
        D_00647AB0 = maximum(D_00647AB0 - game_pictureTime, 0.0f);
        before = D_00647AB4 * D_00647AB0 * D_00647AB0 * 0.5f;
        now = 1.0f - before;
    }

    Camera *camera = D_00647A84;
    v4sf position = withW(add(withW(camera->position, 1.0f), withW(camera->positionOffset, 0.0f)), 1.0f);
    v4sf target = withW(add(withW(camera->target, 1.0f), withW(camera->targetOffset, 0.0f)), 1.0f);
    f32 angle = camera->angle;
    v4sf delta;
    delta = __builtin_mips5900_vsub(15, target, position, delta);
    v4sf direction = normalize(delta);
    D_00647AF0.v = add(scale(add(position, scale(direction, camera->advance)), now), scale(D_00647AC0, before));
    D_00647B00.v = add(scale(target, now), scale(D_00647AD0, before));
    D_00647B20 = angle * now + D_00647AE0 * before;
    D_00647B10 = camera->up;

    CameraShake_update(&D_00647B30);
    if (D_00647B30.active()) {
        D_00647AF0.v = add(D_00647AF0.v, D_00647B40);
        D_00647B00.v = add(D_00647B00.v, D_00647B30.target);
    }
    profiler_endSection("camera step");
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    /* matching device: min.s as an instruction helper. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 truncate(f32 x)
{
    f32 r;
    /* matching device: truncate entirely in floating point registers. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 remainder(f32 x, f32 y) { return x - truncate(x / y) * y; }

static inline f32 wrapAngle(f32 a)
{
    if (a < 0.0f)
        return remainder(a - 3.1415927f, 6.2831855f) + 3.1415927f;
    return remainder(a + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline v4sf makeVec(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pair the float words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf horizontal(v4sf v)
{
    v2di xy;
    /* matching device: replace the Y lane while keeping X, Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    v2di zw = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(zw, xy);
}

static inline f32 length(v4sf v)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 square;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(d));
    return __builtin_sqrtf(square);
}

/* Advances a camera shake: a decaying sine, weaker when the camera is close to its target. */
void CameraShake_update(Shake *self)
{
    if (self->duration == 0.0f || self->time == 0.0f || D_00635548)
        return;
    f32 progress = (1.0f - minimum(self->time / self->duration, 1.0f));
    f32 cycle = 6.2831855f;
    progress *= 0.5f;
    f32 envelope = (progress - progress * progress) * 4.0f;
    f32 wave = fastSin(wrapAngle(self->frequency * envelope * cycle));
    f32 offset = wave * (self->amplitude * maximum(1.0f - envelope, 0.5f));
    Camera *camera = cameras_getCurrent();
    v4sf to = withW(camera->target, 1.0f);
    v4sf from = withW(camera->position, 1.0f);
    v4sf delta;
    delta = __builtin_mips5900_vsub(15, to, from, delta);
    self->offset = offset;
    self->time = larger(0.0f, self->time - game_pictureTime);
    f32 height = offset * (minimum(length(horizontal(delta)), 55.0f) * 0.018181818f);
    self->position = makeVec(0.0f, height, 0.0f, 0.0f);
    self->target = makeVec(0.0f, height + height, 0.0f, 0.0f);
}
