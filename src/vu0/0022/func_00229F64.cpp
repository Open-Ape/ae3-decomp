#include "common.h"

/* matching device: enable VU0 operations with -mvu0-use-vf1-vf31. */
typedef float Vec __attribute__((vector_size(16)));

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 provides the W component for the two basis vectors. */
register Vec unit asm("vf0");

struct Point;
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
    void operator=(f32) const;
};
struct Point {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

extern "C" u128 func_0044BD80(u128, s32, f32);

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, index, f);
}

struct Matrix {
    union { Words x; Vec vx; };
    union { Words y; Vec vy; };
    union { Words z; Vec vz; };
    union { Words w; Vec vw; };
};
struct Name { u128 part[2]; };
struct State { s32 unk0; bool active; };
struct Track { void *model; f32 end, time; s32 kind; };
struct Single { void *model; };

/* Inferred from the allocation and the actor update. */
struct Actor {
    u8 pad[0x40];
    Point position;
    u8 pad50[0x5C];
    bool flagAC;
    u8 padAD[0x43];
    bool flagF0;
    u8 padF1[0x8F];
};

extern "C" {
extern State D_00647C40;
extern s32 D_00647C5C, D_0064943C;
extern Track *D_00647C6C, *D_00647C7C, *D_00647C84, *D_00647C88;
extern Single *D_00647C80;
extern void *D_006981A8;
extern Name D_006E5C90, D_006E5CB0, D_006E5CD0, D_006E5CF0, D_006E5D10;
extern char D_006E5D30[], D_006E5D38[], D_006E5D48[], D_006E5D58[], D_006E5D68[];
extern f32 D_0073B664, D_0073B724;
extern s32 D_0073B668, D_0073B728;
extern bool D_0073B66C;
extern s8 D_0073B6B8, D_0073B6C0, D_0073B6C8, D_0073B6D0;
extern Point D_0073B690, D_0073B6A0, D_0073B700, D_0073B710;
extern Actor *D_0073B720;
extern Words D_0073B6E0, D_0073B6F0;
f32 func_002299CC(f32, f32, f32, f32);
void func_00229D00(void);
void func_00229F64(void);
void func_00254094(s32, f32);
void func_002540E4(s32, u128, u128, u128, f32);
void func_0026CF50(f32);
void func_00275460(Actor *, void *, Words, Words, const Name &, const Name &);
void func_00275F78(Actor *, Matrix *);
void func_00276538(Actor *, Words);
void func_002767F4(Actor *);
s32 func_00276B68(Actor *, Name *, s32, s32, f32);
f32 func_002773D4(Actor *, s32, s32);
void func_00278014(Actor *);
void func_002782D0(Actor *);
void func_002782E0(Actor *);
Matrix *func_00359E74(Matrix *, Words);
void func_0035AB88(Name *, const char *);
s32 func_0035E404(const char *);
void func_0035E474(s32);
void func_0035E4AC(s32);
void func_0035E638(s32, s32);
void func_0035E678(s32, s32);
f32 func_00367BF0(void *, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00389540(s32, Actor *, s32);
void func_0038BE60(State *, void (*)(void));
void func_0038D9CC(void *, s32);
void func_0038EFC8(void *, f32);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Words func_0044BD3C(f32, f32, f32, f32);
f32 func_0044BD5C(u128, s32);
Words func_0044C3C8(Words, f32);
Words func_0044C3DC(Words, Words);
void func_004EDD58(Track *);
}

static inline Words pair(f32 high, f32 low)
{
    Words p;
    /* matching device: pack two floating-point lanes in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(p) : "r"(high), "r"(low));
    return p;
}

static inline Words pack(f32 x, f32 y, f32 z, f32 w)
{
    return __builtin_mips5900_ppacw(pair(w, z), pair(y, x));
}

static inline Words withW(Words v, f32 w)
{
    Words tmp;
    /* matching device: insert W using the packed high pair. */
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (Words)__builtin_mips5900_pcpyld((Pair)tmp, (Pair)v);
}

static inline Pair high(Pair v)
{
    Pair result;
    /* matching device: move the high doubleword with the zero register. */
    asm("pcpyud %0,%1,$0" : "=r"(result) : "r"(v));
    return result;
}

struct Rows {
    u128 x;
    Pair y;
    u128 z;
    Vec w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Rows &operator=(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};

static inline Rows translate(Words t)
{
    Rows m;
    func_00441F40((Matrix *)&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    u128 z = (u128)unit;
    /* matching device: name the zero register so the lane setter keeps its own zero. */
    register Pair zero asm("$0");
    Pair upper = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)z));
    Pair y = __builtin_mips5900_pcpyud(upper, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Rows(m);
}

static inline void setY(const Lane &lane, f32 value)
{
    u128 old = lane.p->q;
    Pair mask, word;
    s32 shift = 16 - lane.index * 4;
    /* matching device: build a mask with only its low word set. */
    asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    /* matching device: clear all but the low word before the lane shift. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the value and mask by the same lane count. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    lane.p->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)old, mask), word);
}

static inline f32 low(Words v)
{
    f32 out;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(out) : "r"(v));
    return out;
}

/* matching device: expand all three axis rotations at the call site. */
static inline __attribute__((always_inline)) Words axisAngle(Words axis, f32 angle, bool first)
{
    f32 half = angle * 0.5f;
    f32 sn = func_0036DA14(half);
    Vec v = (Vec)axis;
    Vec out = __builtin_mips5900_vmulf(15, v, sn, __builtin_mips5900_vpromotef(sn));
    Words xyz = (Words)out;
    f32 w = func_0036DBF4(half);
    if (first)
        return withW(xyz, w);
    return func_0044C3C8(xyz, w);
}

static inline Words euler(Words angles)
{
    Words axis = func_0044BD3C(1, 0, 0, 0);
    Words x = axisAngle(axis, low(angles), true);
    axis = func_0044BD3C(0, 1, 0, 0);
    Words y = axisAngle(axis, low(__builtin_mips5900_prot3w(angles)), false);
    axis = func_0044BD3C(0, 0, 1, 0);
    Words z = axisAngle(axis, low((Words)high((Pair)angles)), false);
    return func_0044C3DC(func_0044C3DC(z, y), x);
}

static inline void start(Name &name, Name &src)
{
    __builtin_memcpy(&name, &src, sizeof(Name));
    Actor *actor = D_0073B720;
    if (func_00276B68(actor, &name, 0, 0, 0.0f))
        func_002767F4(actor);
    D_0073B664 = func_002773D4(actor, 0, 0);
}

static inline void play(Track *track)
{
    func_0038D9CC(track->model, 8);
    func_0038EFC8(track->model, track->time);
}

static inline void updateIndicator()
{
    Track *track = D_00647C88;
    bool enabled = D_0073B66C;
    if (track->kind >= 3 || enabled)
        play(track);
    if (D_00647C88->end <= D_00647C88->time)
        D_00647C88->time = D_00647C88->end;
    else
        D_00647C88->time += 1.0f;
}

static inline Matrix rotate(Words q)
{
    Matrix temp;
    func_00441F40(&temp);
    return *func_00359E74(&temp, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix product;
    func_00441F40(&product);
    func_00441F70(&product, &a, &b);
    return product;
}

void func_00229F64(void)
{
    Name name, scratch;
    if (!D_0073B6B8) {
        D_0073B6E0 = pack(-6.717f, 20.703f, -62.938f, 0);
        D_0073B6B8 = 1;
    }
    if (!D_0073B6C0) {
        D_0073B6F0 = pack(-7.516f, 21, -52.97f, 0);
        D_0073B6C0 = 1;
    }
    if (!D_0073B6C8)
        D_0073B6C8 = 1;
    if (!D_0073B6D0)
        D_0073B6D0 = 1;
    if (!D_00647C40.active) {
        Actor *actor = new Actor;
        Words pos = pack(-11.5f, 0, -70, 1);
        Vec right;
        right = __builtin_mips5900_vsub(14, unit, unit, right);
        right = __builtin_mips5900_vaddbc(1, unit, unit, 8, right);
        Words direction = (Words)right;
        name = D_006E5C90;
        func_0035AB88(&scratch, D_006E5D30);
        func_00275460(actor, 0, pos, direction, name, scratch);
        D_0073B720 = actor;
        func_00276538(actor, pack(0, 0, 1, 0));
        D_0073B720->flagAC = false;
        D_0073B720->flagF0 = true;
        D_0073B724 = 1.0f;
        D_0073B728 = 0;
        func_0026CF50(0.2f);
        D_00647C40.active = true;
    }

    if (D_0073B728 == 0) {
        if (D_00647C5C == 0) {
            start(scratch, D_006E5CB0);
            D_0073B668 = func_0035E404(D_006E5D38);
        } else if (D_00647C5C == 1) {
            start(scratch, D_006E5CD0);
            D_0073B668 = func_0035E404(D_006E5D48);
        } else if (D_00647C5C == 2) {
            start(scratch, D_006E5CF0);
            D_0073B668 = func_0035E404(D_006E5D58);
        } else {
            start(scratch, D_006E5D10);
            D_0073B668 = func_0035E404(D_006E5D68);
        }
        func_0035E678(D_0073B668, (s32)(func_00367BF0(D_006981A8, 1.0f) * 100.0f));
        D_0073B720->flagF0 = false;
    }
    if (D_0073B728 == 80)
        func_0035E4AC(D_0073B668);

    D_0073B710 = D_0073B6A0;
    setY(D_0073B710[1], D_0073B6A0[1] + D_0073B724 * 2.0f);
    D_0073B700 = D_0073B690;
    s32 camera = D_0064943C;
    Vec up;
    Vec down;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    down = __builtin_mips5900_vsub(15, unit, unit, down);
    down = __builtin_mips5900_vsub(15, down, up, down);
    func_002540E4(camera, D_0073B710.q, D_0073B700.q, (u128)down, 0.0f);
    func_00254094(camera, 60.0f);
    f32 offset = D_0073B724 * 0.98f;
    /* matching device: retain zero as the first operand of max.s. */
    asm("max.s %0,%1,%0" : "+f"(offset) : "f"(0.0f));
    D_0073B724 = offset;

    Matrix base;
    func_00441F40(&base);
    /* The original sets Z, X and Y individually. Euler ignores W. */
    Point rotation, position;
    position = D_0073B720->position;
    Lane x = rotation[0];
    Lane z = rotation[2];
    z = 0.0f;
    x = func_0044BD5C(z.p->q, z.index);
    rotation[1] = func_002299CC(D_0073B710[0], D_0073B710[2], position[0], position[2]);
    func_00278014(D_0073B720);

    (Rows &)base = translate((Words)position.q);
    base = base * rotate(euler((Words)rotation.q));
    func_00275F78(D_0073B720, &base);
    func_002782D0(D_0073B720);
    func_002782E0(D_0073B720);
    func_00389540(0, D_0073B720, 3);

    play(D_00647C6C);
    if (D_00647C6C->end <= D_00647C6C->time)
        D_00647C6C->time = 0.0f;
    else
        D_00647C6C->time += 1.0f;
    if (D_0073B728 >= 48) {
        play(D_00647C7C);
        if (D_00647C7C->end <= D_00647C7C->time)
            D_00647C7C->time = 0.0f;
        else
            D_00647C7C->time += 1.0f;
    }
    if (D_0073B728 >= 96) {
        func_004EDD58(D_00647C84);
        if (D_00647C84->end <= D_00647C84->time)
            D_00647C84->time = 0.0f;
        else
            D_00647C84->time += 1.0f;
    }
    if (D_0073B728 >= 144) {
        if (D_00647C5C < 3)
            func_0038D9CC(D_00647C80->model, 8);
        else
            updateIndicator();
    }
    if (D_0073B728 >= 192 && D_00647C5C < 3)
        updateIndicator();
    if (D_0073B728 >= 432) {
        func_0035E638(D_0073B668, 1);
        func_0035E474(D_0073B668);
        func_0038BE60(&D_00647C40, func_00229D00);
    }
    ++D_0073B728;
}
