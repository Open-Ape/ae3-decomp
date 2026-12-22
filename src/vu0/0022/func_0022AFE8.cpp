#include "common.h"

/* matching device: enable VU0 operations with -mvu0-use-vf1-vf31. */
typedef float Vec __attribute__((vector_size(16)));

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 provides the W component for the basis vectors. */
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
struct Track { void *model; f32 end, time; s32 speed; };
struct Pair2 { Track first; u8 pad10[8]; void *model; f32 end, time; bool shown; };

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
extern s32 D_00647C50, D_0064943C, D_006496FC;
extern Track *D_00647C6C, *D_00647C70, *D_00647C74;
extern Pair2 *D_00647C78;
extern void *D_006981A8;
extern u8 D_00698E48[];
extern Name D_006E5E10, D_006E5E30, D_006E5E50, D_006E5E70, D_006E5E90, D_006E5EB0, D_006E5ED0, D_006E5EF0;
extern Name D_006E5F10, D_006E5F30;
extern char D_006E5D30[], D_006E5D38[], D_006E5D58[], D_006E5F50[], D_006E5F60[], D_006E5F70[];
extern s32 D_0073B660, D_0073B668, D_0073B798;
extern f32 D_0073B664, D_0073B7C0;
extern Point D_0073B670, D_0073B680, D_0073B690, D_0073B6A0, D_0073B7A0, D_0073B7B0;
extern Actor *D_0073B770;
extern s8 D_0073B778, D_0073B780, D_0073B788, D_0073B790;
extern Words D_0073B7D0, D_0073B7E0;
extern bool D_0073B7F0;
f32 func_002299CC(f32, f32, f32, f32);
void func_0022AEDC(void);
void func_0022AFE8(void);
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
void func_00362178(Name *);
f32 func_00367BF0(void *, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s32 func_0036F508(void *, s32, s32);
void func_00389540(s32, Actor *, s32);
void func_0038BE60(State *, void (*)(void));
void func_0038D9CC(void *, s32);
void func_0038EFC8(void *, f32);
void func_0038F560(void *, f32);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Words func_0044BD3C(f32, f32, f32, f32);
f32 func_0044BD5C(u128, s32);
f32 func_0044C39C(Words);
f32 func_0044C3A8(Words);
f32 func_0044C3B8(Words);
Words func_0044C3C8(Words, f32);
Words func_0044C3DC(Words, Words);
void func_004EDA54(Pair2 *);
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
    Pair zero = (Pair)(u128)0;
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

static inline Words axisAngle(Words axis, f32 angle)
{
    f32 half = angle * 0.5f;
    f32 sn = func_0036DA14(half);
    Vec v = (Vec)axis;
    Vec out = __builtin_mips5900_vmulf(15, v, sn, __builtin_mips5900_vpromotef(sn));
    return func_0044C3C8((Words)out, func_0036DBF4(half));
}

static inline Words euler(Words angles)
{
    Words axis = func_0044BD3C(1, 0, 0, 0);
    Words x = axisAngle(axis, func_0044C39C(angles));
    axis = func_0044BD3C(0, 1, 0, 0);
    Words y = axisAngle(axis, func_0044C3A8(angles));
    axis = func_0044BD3C(0, 0, 1, 0);
    Words z = axisAngle(axis, func_0044C3B8(angles));
    return func_0044C3DC(func_0044C3DC(z, y), x);
}

static inline void start(Name &name, Name &src)
{
    __builtin_memcpy(&name, &src, sizeof(Name));
    Actor *actor = D_0073B770;
    if (func_00276B68(actor, &name, 0, 0, 0.0f))
        func_002767F4(actor);
    D_0073B664 = func_002773D4(actor, 0, 0);
}

static inline void play(Track *track)
{
    func_0038D9CC(track->model, 8);
    func_0038EFC8(track->model, track->time);
}

static inline Vec axisX()
{
    Vec right;
    right = __builtin_mips5900_vsub(14, unit, unit, right);
    return __builtin_mips5900_vaddbc(1, unit, unit, 8, right);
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

static inline void finish()
{
    func_0035E638(D_0073B668, 1);
    func_0035E474(D_0073B668);
    func_0038BE60(&D_00647C40, func_0022AEDC);
}

void func_0022AFE8(void)
{
    Name first, second;
    if (!D_0073B778)
        D_0073B778 = 1;
    if (!D_0073B780)
        D_0073B780 = 1;
    if (!D_0073B788) {
        D_0073B7D0 = pack(-47, 0, 22.629f, 1);
        D_0073B788 = 1;
    }
    if (!D_0073B790) {
        D_0073B7E0 = pack(-10, 0, -70, 1);
        D_0073B790 = 1;
    }
    if (!D_00647C40.active) {
        if (D_00647C50 == 3) {
            Actor *actor = new Actor;
            Words direction = (Words)axisX();
            first = D_006E5E10;
            func_0035AB88(&second, D_006E5D30);
            func_00275460(actor, 0, D_0073B7D0, direction, first, second);
            D_0073B770 = actor;
        } else {
            Actor *actor = new Actor;
            Words direction = (Words)axisX();
            second = D_006E5E30;
            func_0035AB88(&first, D_006E5D30);
            func_00275460(actor, 0, D_0073B7E0, direction, second, first);
            D_0073B770 = actor;
        }
        func_00276538(D_0073B770, pack(0, 0, 1, 0));
        D_0073B770->flagAC = false;
        D_0073B7C0 = 1.0f;
        D_0073B798 = 0;
        D_0073B7F0 = true;
        if (D_00647C50 >= 2 && D_00647C50 <= 4)
            func_0026CF50(0.2f);
        D_00647C40.active = true;
    }

    if (D_0073B798 == 0) {
        if (D_0073B660) {
            start(second, D_006E5E50);
            D_0073B668 = func_0035E404(D_006E5D38);
        } else if (D_00647C50 == 2) {
            if (!func_0036F508(D_00698E48, 0, 2)) {
                start(second, D_006E5E70);
                D_0073B668 = func_0035E404(D_006E5D38);
            } else {
                start(second, D_006E5E90);
                D_0073B668 = func_0035E404(D_006E5D58);
            }
        } else if (D_00647C50 == 1) {
            start(second, D_006E5EB0);
            D_0073B668 = func_0035E404(D_006E5F50);
        } else if (!func_0036F508(D_00698E48, 0, 2)) {
            start(second, D_006E5ED0);
            D_0073B668 = func_0035E404(D_006E5F60);
        } else {
            start(second, D_006E5EF0);
            D_0073B668 = func_0035E404(D_006E5F70);
        }
        func_0035E678(D_0073B668, (s32)(func_00367BF0(D_006981A8, 1.0f) * 100.0f));
        D_0073B770->flagF0 = false;
    }
    if (D_0073B798 == 80)
        func_0035E4AC(D_0073B668);

    if (D_00647C50 == 3) {
        D_0073B7B0 = D_0073B670;
        D_0073B7A0 = D_0073B680;
        D_0073B7B0[1] = D_0073B670[1] + D_0073B7C0 * 2.0f;
    } else {
        D_0073B7B0 = D_0073B6A0;
        D_0073B7A0 = D_0073B690;
        D_0073B7B0[1] = D_0073B6A0[1] + D_0073B7C0 * 2.0f;
    }
    s32 camera = D_0064943C;
    Vec up, down;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    down = __builtin_mips5900_vsub(15, unit, unit, down);
    down = __builtin_mips5900_vsub(15, down, up, down);
    func_002540E4(camera, D_0073B7B0.q, D_0073B7A0.q, (u128)down, 0.0f);
    func_00254094(camera, 60.0f);
    f32 offset = D_0073B7C0 * 0.98f;
    /* matching device: retain zero as the first operand of max.s. */
    asm("max.s %0,%1,%0" : "+f"(offset) : "f"(0.0f));
    D_0073B7C0 = offset;

    Matrix base;
    func_00441F40(&base);
    /* The original sets Z, X and Y individually. Euler ignores W. */
    Point rotation, position;
    position = D_0073B770->position;
    Lane x = rotation[0];
    Lane z = rotation[2];
    z = 0.0f;
    x = func_0044BD5C(z.p->q, z.index);
    rotation[1] = func_002299CC(D_0073B7B0[0], D_0073B7B0[2], position[0], position[2]);
    func_00278014(D_0073B770);

    (Rows &)base = translate((Words)position.q);
    base = base * rotate(euler((Words)rotation.q));
    func_00275F78(D_0073B770, &base);
    func_002782D0(D_0073B770);
    func_002782E0(D_0073B770);
    func_00389540(0, D_0073B770, 3);

    play(D_00647C6C);
    if (D_00647C6C->end <= D_00647C6C->time)
        D_00647C6C->time = 0.0f;
    else
        D_00647C6C->time += 1.0f;
    if (D_0073B798 >= 46) {
        play(D_00647C70);
        if (D_00647C70->end <= D_00647C70->time)
            D_00647C70->time = D_00647C70->end;
        else
            D_00647C70->time += 1.0f;
        Track *track = D_00647C74;
        play(track);
        func_0038F560(track->model, track->speed);
        if (D_00647C74->end <= D_00647C74->time)
            D_00647C74->time = 0.0f;
        else
            D_00647C74->time += 1.0f;
        Pair2 *pair = D_00647C78;
        if (pair->shown) {
            func_0038D9CC(pair->model, 8);
            func_0038EFC8(pair->model, pair->time);
            func_0038F560(pair->model, 1.0f);
        }
        if (D_00647C78->end <= D_00647C78->time)
            D_00647C78->time = 0.0f;
        else
            D_00647C78->time += 1.0f;
    }
    if (D_0073B798 >= 96) {
        if (D_0073B7F0) {
            __builtin_memcpy(&second, &D_006E5F10, sizeof(Name));
            func_00362178(&second);
            D_0073B7F0 = false;
        }
        func_004EDA54(D_00647C78);
        if (D_00647C78->first.end <= D_00647C78->first.time)
            D_00647C78->first.time = D_00647C78->first.end;
        else
            D_00647C78->first.time += 1.0f;
    }
    if (D_0073B798 >= 360)
        finish();
    if (D_006496FC & 2) {
        __builtin_memcpy(&second, &D_006E5F30, sizeof(Name));
        func_00362178(&second);
        finish();
    }
    ++D_0073B798;
}
